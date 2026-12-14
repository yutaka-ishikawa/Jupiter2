[English](../en/jupiter2-ram-boot-guide.md) | **日本語**

# Milk-V Jupiter2：RAMへ転送してLinuxを起動する手順

[実機用ビルド手順書](jupiter2-build-install-test.md#ram-boot-images)で
`FSBL.bin` と統合FITを生成した後、このガイドで実機の起動を確認します。
同じビルドから生成した2ファイルを対で使います。
過去に販売元OpenSBIの構成で、USBからの手動転送とUFS上のLinux起動を実機で確認しました。

<a id="ram-boot-start"></a>
## 起動手順の開始位置

[READMEの第4.1節](../../README-ja.md#41-同梱fitでbianbuをusb-ram起動する)から来た場合は、
UARTとUSB DRD Type-Cを接続したPCで、設定済みの `REL` を引き継ぎます。
別PC構成では照合・展開済みの `release/`、ビルド用PCから直接転送する場合は `$OUT_RAM_BOOT/release/` です。
別のシェルで続ける場合は、`REL` に該当する `release/` の絶対パスを設定します。
USB転送用PCでは、同梱の補助スクリプトや手動コマンドを使えます。

```bash
FIT=ram-boot-keystone.itb
```

販売元OpenSBIで試験する場合は `FIT=ram-boot-vendor.itb` を指定します。
リポジトリ内のスクリプトを使う任意手順では、`JUPITER2_ROOT` にリポジトリルートの絶対パスを設定します。
まず下の第1節でファイルを確認し、第2〜3節でFSBLとFITをUSB転送します。
UARTでU-Bootプロンプトが表示されたら、第4〜5節でLinuxを起動します。

PC操作用の端末とUART端末を分けます。生成した `boot-linux.cmd` はUARTのU-Bootに入力します。
ファームウェアをRAMに読み込み、Linuxのkernel・initrd・DTBはUFSから読みます。
この手順では `fastboot flash`、`fastboot erase`、`saveenv` を使いません。

## 1. UART・USB接続と生成物の確認

[UART接続手順](milkv-jupiter2-uart.md)に従い、PC側は115200 baud、8N1、フロー制御なし。
UARTの全ログを保存する。USB fastbootはJupiter2のDRD Type-CをデータケーブルでPCへ接続する。

PCで生成物を確認する。

```bash
cd "$REL"
sha256sum -c records/FSBL.bin.sha256
sha256sum -c "records/$FIT.sha256"
sha256sum -c records/host-tools.sha256
```

イメージと実機の対応はmanifest、固定ソース差分、今回の検査記録で確認する。
一般の別ボード用FSBLや別版ESOSとの組合せへそのまま適用しない。

## 2. FSBLをRAMへ転送する（PC）

以下は**開発PCのターミナル**で直接入力する。UART端末では実行しない。
作業ディレクトリは冒頭で指定した `$REL` です。
Jupiter2を完全電源断し、FDLボタンを押して起動してから離す。
DRD Type-CをデータケーブルでPCへ接続し、ROMのダウンロード待機にする。

```bash
cd "$REL"
sha256sum -c records/FSBL.bin.sha256
sudo fastboot devices
```

checksumがOKで、ROMのfastboot機器が一台だけ表示されることを確認する。
ROMのダウンロード待機中は、シリアル番号欄が `????????????` と表示されることがある。

```text
????????????	fastboot
```

このような表示が出ない場合は、FDL操作、DRDポート、データケーブル、PCのUSB認識を確認する。

FSBLを転送する。

```bash
sudo fastboot stage images/FSBL.bin
```

stageが成功したら、FSBLを実行する。

```bash
sudo fastboot continue
```

UARTでDDR training完了とmemory verify passを確認する。
ROMのUSB機器がいったん消え、SPLとして再認識されるまで待ってから第3節へ進む。
stageまたはDDR初期化に失敗した場合は、後続の転送を行わずログを保存する。

## 3. 統合FITをRAMへ転送する（PC）

引き続き**開発PCのターミナル**で実行する。
今回のSPL serialはHW4MPK3321280144。他の実機ではdevicesの実測値を指定する。

```bash
cd "$REL"
sudo fastboot devices
sudo fastboot -s HW4MPK3321280144 getvar max-download-size
stat -c '%s bytes' "images/$FIT"
sha256sum -c "records/$FIT.sha256"
```

今回の転送上限の報告値は0x20000000（536870912 bytes、512 MiB）。
**実際に報告された上限がstatのFITサイズ以上で、checksumがOKであることを確認してから転送する。**
上限を取得できない、serialが表示されない、FITが収まらない場合は次へ進まない。

```bash
sudo fastboot -s HW4MPK3321280144 stage "images/$FIT"
```

stageが成功したら、統合FITを実行する。

```bash
sudo fastboot -s HW4MPK3321280144 continue
```

USBが消えた後はUARTを見る。新しい対ではU-Bootへの追加continueを前提としない。
UARTで次を確認する。

1. 両coreのhandshake acknowledged。
2. OpenSBIへの引渡しを経てU-Bootの=>へ到達。
3. U-Bootの入出力がserialであること。

Keystone SM入りFITでLinuxを起動した後のアプリ試験は[Keystoneアプリ試験手順](jupiter2-keystone-app-test.md)を参照する。

この操作はflash/eraseを送らない。ファームウェア内部の自動保存までUSBコマンドだけで
保証するものではなく、ビルダーはDDR情報保存・FSBL更新等を無効化している。
UARTに書込み表示があれば、その操作も記録する。
手動操作のPCログはターミナルのログ保存機能等で残す。UARTログも別途保存する。
自動でPCログを残す操作補助スクリプトは第6節で紹介する。

<a id="coexistence-linux-boot"></a>
## 4. UFSと起動ファイルを確認する（UART）

第2〜3節のUSB転送が完了し、UARTにU-Bootの `=>` が表示されたら進みます。
標準のKeystone＋OP-TEE構成では、実機導入ガイドに従って配置したLinux Image、fTPM・IMA用initrd、同梱FITに対応するLinux用DTBを確認します。
[実機導入ガイド](jupiter2-hardware-install.md#4-initramfsの設定と起動ファイルの配置)

以下は**UART端末のU-Bootプロンプト（=>）**へ直接入力する。
開発PCのBashでは実行しない。

```text
scsi scan
scsi info
```

デバイス名と容量を取得でき、descriptor失敗やUTP timeoutが出ないことを確認する。
失敗した場合はscanを繰り返さずログを保存する。
成功したら、パーティションと起動ファイルを確認する。

```text
part list scsi 0
ls scsi 0:2 /
ls scsi 0:2 /spacemit/6.18.3-generic/
```

今回の実機はYMTC YMUS8B5TH1A1C1、119.1 GBで、0:1=ESP、0:2=bootfs、0:3=rootfs。
標準構成の例では、bootfs上の `/Image-6.18.3-keystone`、`/initrd.img-6.18.3-ftpm-ima`、
`/spacemit/6.18.3-generic/k3-pico-itx-keystone-optee.dtb` を確認します。
Partition Type: EFIはGPT形式の表示で、GRUBの起動指定ではない。
別実機ではpart listとファイル一覧に合わせる。
Keystone・OP-TEE同梱FITの場合は、同じディレクトリに `k3-pico-itx-keystone-optee.dtb` があることを
確認する。Keystoneのみの場合は `k3-pico-itx-keystone.dtb` を使う。
このU-Bootのlsにはディレクトリを指定する。ファイル単体の読込みは第5節のload成功で確認する。
Image・initrd・DTBがそろっていれば第5節へ進む。足りない場合はLinux上で配置を済ませ、
同じFSBLとFITでUSB RAM起動し直す。
[Linux・initrd・DTBの配置手順](milkv-jupiter2-stack-install.md#6-新linuxとアプリを追加配置する)

## 5. Linuxを一時起動する（UARTでコマンドを直接入力）

以下は**UART端末のU-Bootプロンプト（=>）**へ直接入力する、今回の実機の例。
PCでコマンド生成スクリプトを実行する必要はない。
起動したFITの構成に合わせて、**5.1と5.2のどちらか一方だけ**を実行し、その後で5.3へ進む。
READMEの4.1節から進んでいる場合は、標準構成の5.1を使う。

### 5.1 Keystone＋OP-TEE＋fTPM＋IMA（標準構成）

早期fTPM登録対応のImageと、fTPM TA・`tee-supplicant` を組み込んだinitrdを配置する。
同じFITに対応する `microsoft,ftpm` 入りのLinux用DTBを指定する。
[早期登録用initrdの生成](jupiter2-ftpm-ima-bianbu.md#2-bianbuのinitramfsに早期起動処理を追加する) ·
[同梱用Linux DTBの生成](jupiter2-build-install-test.md#optee-fit-build)

```text
setenv fdtfile k3-pico-itx-keystone-optee.dtb
setenv ramdisk_name initrd.img-6.18.3-ftpm-ima
setenv ima_args ima_ftpm=1 ima_hash=sha256
```

### 5.2 Keystoneのみ

KeystoneのみのFITで起動した場合は、通常のinitrdとKeystone用のDTBを使う。
[Keystone用Linux DTBの準備](milkv-jupiter2-stack-install.md#linux用dtbを配置する)

```text
setenv fdtfile k3-pico-itx-keystone.dtb
setenv ramdisk_name initrd.img-6.18.3
setenv ima_args
```

### 5.3 共通のLinux起動手順

以下の起動例で実機に合わせる値は、3つの `load scsi 0:2 ...` にある **`scsi 0:2`** と、
`setenv bootargs` にある **`root=PARTUUID=73708e51-d3a9-4b6f-ab55-894cd1d8b4a0`** です。

| 設定 | 取得方法と保存先 |
| --- | --- |
| `load scsi 0:2 ...` の `scsi 0:2` | U-Bootで指定するbootfsです。`0:2` はSCSIデバイス0の第2パーティションを表します。この例は第4節で `scsi scan`、`part list scsi 0`、`ls scsi 0:2 /` を実行し、Imageとinitrdがある区画を確認した結果です。確認結果はUSB転送用PCで保存するUARTログに残します。実機Linuxで採取した `boot-mount.txt` には `/boot` のマウント元が記録されます。 |
| `root=PARTUUID=...` | Linuxが `/` としてマウントするrootfsパーティションを指定します。実機Linuxで `findmnt -no SOURCE /` から得たデバイス（例 `/dev/sda3`）に対応する行を `lsblk` の出力から探します。採取結果は `root-mount.txt` と `partitions.txt` に保存されます。既存の起動引数に `root=PARTUUID=...` があれば `cmdline.txt` でも確認できます。この例のrootfsは `scsi 0:3` なので、U-Bootでは `scsi scan` 後に `part uuid scsi 0:3` でも確認できます。 |

例えば、`findmnt -no SOURCE /` が `/dev/sda3` を返した場合は、
`lsblk -o PATH,PARTUUID,PARTLABEL,MOUNTPOINTS` の出力で同じ `PATH` の行を探し、`PARTUUID` 列の値を使います。

```text
PATH           PARTUUID                             PARTLABEL MOUNTPOINTS
/dev/sda3      73708e51-d3a9-4b6f-ab55-894cd1d8b4a0 rootfs    /
```

READMEの2.2節で採取し、2.4節まで完了していれば、`boot-mount.txt`、`root-mount.txt`、
`partitions.txt`、`cmdline.txt` はすでに開発PCの `hardware/jupiter2/captures/<採取ID>/` にあります。
この段階では、そこに保存済みのファイルを参照します。
[READMEの実機情報採取（2.2節）](../../README-ja.md#22-導入前の実機情報を採取)

実機の構成が例と異なる場合は、3つの `load` すべてのbootfs指定と、`bootargs` のrootfsのPARTUUIDを更新します。
**各loadの成功を確認してから次へ進み、失敗した場合はbootiを実行しない。**

```text
scsi scan
scsi info

setenv kernel_addr_r 0x140000000
setenv ramdisk_addr 0x130000000
setenv fdt_addr_r 0x138000000

setenv knl_name Image-6.18.3-keystone
setenv dtb_dir spacemit/6.18.3-generic

load scsi 0:2 ${kernel_addr_r} /${knl_name}

load scsi 0:2 ${ramdisk_addr} /${ramdisk_name}
setenv initrd_size ${filesize}

load scsi 0:2 ${fdt_addr_r} /${dtb_dir}/${fdtfile}

printenv kernel_addr_r ramdisk_addr initrd_size fdt_addr_r
printenv knl_name ramdisk_name dtb_dir fdtfile

setenv bootargs console=ttyS0,115200 earlycon=sbi root=PARTUUID=73708e51-d3a9-4b6f-ab55-894cd1d8b4a0 rootwait rw loglevel=8 ${ima_args}
```

Keystone・OP-TEE同梱FITの場合は、DTBのloadが成功した後に次を実行する。
`/firmware/optee` の `compatible = "linaro,optee-tz"` と `mboxes`、
`/tpm` の `compatible = "microsoft,ftpm"` を確認する。

```text
fdt addr ${fdt_addr_r}
fdt print /firmware/optee
fdt print /tpm
printenv bootargs
```

Keystoneのみの構成でも `printenv bootargs` を実行する。Linuxを起動する前に、次を確認する。

- Image、initrd、DTBの各 `load` が成功し、`printenv` のファイル名が選択した構成と一致する。`initrd_size` はinitrdの読み込み直後の `filesize` である。
- `bootargs` の `root=PARTUUID=...` が、上で確認したrootfsパーティションの値と一致する。
- 標準構成（Keystone＋OP-TEE＋fTPM＋IMA）では、`bootargs` に `ima_ftpm=1` と `ima_hash=sha256` の両方がある。DTBの `/firmware/optee` と `/tpm` も上記の内容を確認する。

確認が取れたら `booti` でLinuxを起動する。

```text
booti ${kernel_addr_r} ${ramdisk_addr}:${initrd_size} ${fdt_addr_r}
```

initrdのload直後にfilesizeをinitrd_sizeへ保存する。filesizeはDTBのloadでも更新されるためである。
fdtfileを明示設定するので、未定義のままディレクトリだけをloadする誤りを避けられる。
今回の値はsetenvで直接指定するため、env_k3.txtのload/importは不要。
**カーネル読込み後に0x140000000へenv_k3.txtをloadすると、カーネル先頭を上書きする。**
env_k3.txtの編集やsaveenvは行わない。

使用するロード先はkernel=0x140000000、initrd=0x130000000、DTB=0x138000000。
固定参照ソースのU-Bootは先頭32 MiBを除外したRAM baseとImageのtext_offsetからカーネル移動先を決める。
今回の通常2 MiB offsetなら0x102200000で、ESOSの先頭実行領域を上書きする配置ではない。

ログイン画面まで進んだらLinuxで実行する。

```bash
uname -r
cat /proc/cmdline
cat /sys/devices/system/cpu/online
```

同梱構成では `0-15` がオンラインであることと、OP-TEEドライバの初期化および
`/dev/tee*` の生成を確認する。その後、同じ起動中にKeystoneとOP-TEEを試験する。
[実機LinuxでのKeystone・OP-TEEの試験](milkv-jupiter2-stack-install.md#実機linux上でkeystoneとop-teeをテストする)

販売元OpenSBIでのLinux起動は先行試験で確認した。
Image名が-keystoneでも、kernel releaseはビルド設定で決まる（今回の導入例は6.18.3）。
販売元OpenSBIでの起動と、SM/Enclaveの成功は分ける。
SM版でLinuxが起動した後のdriverとhello試験は[Keystoneアプリ試験手順](jupiter2-keystone-app-test.md#6-ドライバーとhello二種を試験する実機linux)を参照する。

## 6. 操作補助スクリプトの紹介（任意）

第2〜4節は上記のコマンドを直接入力して実施できる。
同じFSBL/FIT転送を補助するtools/ram-boot.pyも同梱している。
補助スクリプトは画像checksum、ROM機器の台数、SPL serial、転送上限を検査し、PCログをlogs/へ保存する。
UARTでの到達確認と第4節のUFS確認は利用者が行う。

新しく作ったrelease内で使う場合：

```bash
python3 tools/ram-boot.py --phase fsbl --dry-run
python3 tools/ram-boot.py --phase fsbl --sudo
```

UARTでDDR完了とSPLのUSB再認識を確認してから：

```bash
python3 tools/ram-boot.py --phase fit --serial HW4MPK3321280144 --dry-run
python3 tools/ram-boot.py --phase fit --serial HW4MPK3321280144 --sudo
```

--dry-runは画像を検査して予定コマンドを表示するだけで、USB操作は実行しない。

### UART用Linux起動コマンドの生成（任意）

第5節のコマンドは直接入力できる。必要なら開発PCのrelease内で次を実行し、
同等のload失敗時の停止分岐付きテキストを生成できる。このPC操作だけではLinuxは起動しない。

```bash
python3 tools/ram-boot.py --phase linux \
  --kernel /Image-6.18.3-keystone \
  --initrd /initrd.img-6.18.3-ftpm-ima \
  --dtb /spacemit/6.18.3-generic/k3-pico-itx-keystone-optee.dtb \
  --root-partuuid 73708e51-d3a9-4b6f-ab55-894cd1d8b4a0 \
  --boot-partition 2 --output tools/boot-linux.cmd
cat tools/boot-linux.cmd
```

標準のOP-TEE用DTB名を指定すると、生成した `bootargs` に `ima_ftpm=1 ima_hash=sha256` が入る。
Keystoneのみの構成では、上の例のinitrdとDTBを第5節のKeystone用の組み合わせに変更する。
生成した全文を確認し、UARTのU-Bootへ貼り付ける。PCのBashで実行しない。

### 既存releaseをそのまま使う場合

以前作ったreleaseにはtools/がない。再ビルドしなくても、更新したJupiter2の操作スクリプトを使える。
RELを既存のreleaseの絶対パスへ設定し、開発PCで実行する。

```bash
python3 "$JUPITER2_ROOT/scripts/run-jupiter2-ram-boot.py" \
  --release "$REL" --phase fsbl --sudo
python3 "$JUPITER2_ROOT/scripts/run-jupiter2-ram-boot.py" \
  --release "$REL" --phase fit --serial HW4MPK3321280144 --sudo
```

二つを一括貼付けせず、間に第2節のDDR完了とSPL再認識を確認する。
Linux用テキストも同じスクリプトの--phase linuxで生成できる。
既存releaseはreference builder由来で、records/manifest.jsonと画像checksumが必要。

## 7. 失敗時と記録

PC側の失敗時は後続stage/continueを実行しない。logs/とrecords/を保存する。
UART側の失敗では、最後の表示だけでなく起動先頭からのログを保存する。
通常は電源断してFDLを押さず起動すれば元の起動経路へ戻るが、
これはRAM試験の破棄であり、変更した永続データを復元する操作ではない。

| 停止位置 | 記録・対応 |
| --- | --- |
| USB未認識 | FDL/DRD/ケーブル、devicesの結果を確認 |
| DDR失敗 | 別ボード設定で進めず、入力FSBLとログを確認 |
| RCPU timeout | ELF entryとrecords/rcpu-elf.json、SPL DTの整合を確認 |
| OpenSBI無出力 | records/rpmi-contract.jsonと実FITを保存 |
| UFSエラー | scanを反復せずログ保存 |
| ファイル読込み失敗 | bootfs番号、ファイル名、DTB指定を確認。生成テキストはbootiへ進まない |
| kernel panic/root mount失敗 | bootiからの全ログ、root PARTUUID、kernel/modules/initrdの対応を確認 |

## 8. ホスト試験と調査記録

ホスト回帰試験は専用ディレクトリに集約した。テストが作る形式試験用イメージは実機へ転送しない。

```bash
cd "$JUPITER2_ROOT"
# 完全なホスト試験には、通常依存に加えRISC-V対応LLVMが必要。
sudo apt-get install clang lld
bash scripts/tests/jupiter2-ram-boot/run-host-tests.sh
```

実ツールでのFIT/ELF/DT生成・整合検査と、操作スクリプトのdry-run・構文を確認する。
USB操作やCPU/SBI/PMPの模擬はしない。新しい操作補助ツールによる実機転送は未検証。

詳しい調査履歴は[開発・解析文書](jupiter2-reference-ram-boot-development.md)、
[段階別の実機記録とテスト手順](jupiter2-reference-ram-boot-tests.md)、
[障害台帳](keystone-bug-report.md)を参照する。

## 9. 起動後にKeystoneとOP-TEEを試験する

Keystone・OP-TEE同梱FITで起動した場合は、実機Linuxにログインして `tools/run-hello.sh` と
OP-TEE TAを試験する。Pico-ITXでは `hello` と `hello-native` の合格と、OP-TEEドライバの初期化を
確認した。[実機Linux上でのKeystoneとOP-TEEの試験](milkv-jupiter2-stack-install.md#実機linux上でkeystoneとop-teeをテストする)

### 販売元OpenSBIから始めるKeystone単独試験

販売元OpenSBIでLinuxが起動したことと、SM/Enclaveが動くことは別の段階。
提供Linux用DTBには、SMのM-only mailboxページ内の直接controllerが有効な不整合があった。
[Linux用DTBの配置手順](milkv-jupiter2-stack-install.md#linux用dtbを配置する)で別名DTBを準備し、
販売元版でDT変更を確認してから、SM入りOpenSBIへ差し替えて同じLinuxを起動する。
その後にdriver、hello.ke、hello-native.keを順番に検証する。
元DTBやenv_k3.txtを置換せず、PMP保護を緩和して進めない。

