# Milk-V Jupiter2 / SpacemiT K3 実機ビルド・導入ガイド

Jupiter2実機向けの標準構成は **Keystone＋OP-TEE＋fTPM＋Linux IMA** です。
Keystone SMとOP-TEE Coreを統合FITに含め、BianbuのinitramfsでIMA初期化前にfTPMを登録します。

この手順でいう **「早期fTPM登録」** は、毎回のLinux起動で **IMAの初期化より前に**
fTPMを登録することです。initrdから `tee-supplicant` を起動し、LinuxのfTPMドライバーを
読み込むと、OP-TEE CoreがfTPM TAをロードします。この処理を含むinitrdを
標準構成の起動に継続して使います。

## 目次

1. [目的と全体の作業順序](#overview)
2. [フェーズ1：実機情報の取得とバックアップ](#phase-info)
3. [フェーズ2：開発PCでのビルド](#phase-build)
4. [フェーズ3：実機への配置と起動確認](#phase-deploy)
5. [個別修正後の再ビルド・再配置](#rebuild)
6. [既知の制約・不具合・検証状況](#status)
7. [詳細ドキュメント一覧](#documents)

<a id="overview"></a>
## 1. 目的と全体の作業順序

| フェーズ | 作業場所 | 完了時にそろうもの |
| --- | --- | --- |
| 1. 実機情報の取得 | 実機Linux・UART、保存先は開発PC | CPU/OS/DTB/起動設定/区画情報、元の起動環境のバックアップ |
| 2. ビルドと試験 | 開発PC、QEMUのLinux guest | 同梱FIT・Linux用DTB・通常bundle・fTPM TAとsupplicant |
| 3. deployと確認 | 開発PC、UARTのU-Boot、実機Linux | 同梱FITでのBianbu起動、Keystone・fTPM・IMA PCR 10の確認 |

実機への導入順は **採取・バックアップ → 開発PCでビルド → Linux側のファイルを配置しinitrdを生成
→ 同梱FITをUSB RAM起動 → KeystoneとIMA＋fTPMを確認** です。
この経路ではSPI NORの書き込みは不要です。

同じ「install」でも、対象が異なります。

| 操作 | 対象・役割 |
| --- | --- |
| 開発PCの`make install` | ビルド済み成果物を`install/keystone/`へ配置し、QEMU用rootfsを作成・更新 |
| 実機の`sudo bash tools/install-linux.sh` | bundleから実機のLinux Image・modules・driver・hello二種を追加配置 |
| UARTでの一時起動 | RAM上の設定で起動確認。起動設定ファイルやNORの更新とは別工程 |
| 実機でのNOR書き込み | 確認済みの最終ITBをOpenSBI区画へ書き込む工程 |

ソースは`qemu/`、`opensbi/`、`keystone/`、`linux-k3/`、アプリは`samples/`にあります。
`patches/`には取込み・移植用パッチを保持しています。

<a id="phase-info"></a>
## 2. フェーズ1：実機情報の取得とバックアップ

### 2.1 UART接続と開発PC側の準備

配線、電圧、PCのシリアル端末、通信設定、U-Bootへの入力方法は
[UART接続手順](doc/milkv-jupiter2-uart.md)を参照してください。
PCの操作ターミナルとUART端末を分け、電源投入からのUARTログを保存します。

### 2.2 導入前の実機情報を採取

比較・導入の対象となるLinuxを実機で起動し、変更を加える前に実行します。
同じ端末で2.3まで進め、同じ `INFO_DIR` を使います。
Linux側の情報は下のコマンドで一括採取します。NOR区画容量の取得には、
2.3節の既存スクリプトを使います。

```bash
set -e
CAPTURE_ID="$(date +%Y%m%d-%H%M%S)"
INFO_DIR="$HOME/jupiter2-linux-capture-$CAPTURE_ID"
mkdir -m 700 "$INFO_DIR"

date -Iseconds > "$INFO_DIR/captured-at.txt"
uname -a > "$INFO_DIR/uname.txt"
LC_ALL=C lscpu > "$INFO_DIR/lscpu.txt"
cat /proc/cpuinfo > "$INFO_DIR/cpuinfo.txt"
cat /sys/devices/system/cpu/online > "$INFO_DIR/cpu-online.txt"
cat /proc/meminfo > "$INFO_DIR/meminfo.txt"
sudo cat /proc/iomem > "$INFO_DIR/iomem.txt"
sudo dmesg > "$INFO_DIR/dmesg.txt"
if sudo test -s /sys/firmware/fdt; then
    sudo cat /sys/firmware/fdt > "$INFO_DIR/running.dtb"
    test -s "$INFO_DIR/running.dtb"
elif sudo test -d /sys/firmware/devicetree/base && command -v dtc >/dev/null; then
    sudo dtc -I fs -O dtb /sys/firmware/devicetree/base > "$INFO_DIR/running-reconstructed.dtb"
    printf '%s\n' 'Original FDT unavailable; reconstructed from sysfs' >> "$INFO_DIR/capture-notes.txt"
else
    printf '%s\n' 'Original FDT unavailable; no sysfs DTB collected' >> "$INFO_DIR/capture-notes.txt"
fi

lsblk -f > "$INFO_DIR/lsblk.txt"
lsblk -o PATH,PARTUUID,PARTLABEL,MOUNTPOINTS > "$INFO_DIR/partitions.txt"
findmnt > "$INFO_DIR/findmnt.txt"
findmnt --target / > "$INFO_DIR/root-mount.txt"
findmnt --target /boot > "$INFO_DIR/boot-mount.txt"
cat /proc/cmdline > "$INFO_DIR/cmdline.txt"
if test -r /proc/mtd; then
    cat /proc/mtd > "$INFO_DIR/proc-mtd.txt"
else
    printf '%s\n' '/proc/mtd is unavailable' >> "$INFO_DIR/capture-notes.txt"
fi
if sudo test -f /boot/env_k3.txt; then
    sudo cat /boot/env_k3.txt > "$INFO_DIR/env_k3.txt"
else
    printf '%s\n' '/boot/env_k3.txt is absent' >> "$INFO_DIR/capture-notes.txt"
fi
```

採取ファイルは以下の用途で使います。

| ファイル | 採取する情報 |
| --- | --- |
| `captured-at.txt`、`uname.txt` | 採取日時、実行中のLinuxの版 |
| `lscpu.txt`、`cpuinfo.txt`、`cpu-online.txt` | CPU構成、各CPUの情報、オンラインCPUの範囲 |
| `meminfo.txt`、`iomem.txt`、`dmesg.txt` | Linuxから見えるRAM容量、物理メモリ配置、カーネルログ |
| `running.dtb` | 実機Linuxに渡されたFDTの原本。原本がない場合は再構成版を `running-reconstructed.dtb` として保存 |
| `lsblk.txt`、`findmnt.txt`、`root-mount.txt`、`boot-mount.txt` | ストレージ、全マウント、`/` と `/boot` を含むファイルシステム |
| `partitions.txt` | Linuxのデバイスパス、PARTUUID、区画ラベル、マウント先 |
| `cmdline.txt`、`proc-mtd.txt`、`env_k3.txt` | Linux起動引数、MTD区画、使用中の起動設定（存在する場合） |
GRUBやextlinuxを使用している場合は、[導入手順の第5章](doc/milkv-jupiter2-stack-install.md#5-実機の現状記録とバックアップ)
に従って使用中の設定もこのディレクトリに保存します。起動媒体、
ボード型番、ファームウェアの版、選択したDTB名も `capture-notes.txt` に追記します。

Jupiter2はX100とA100の混成です。CPUの種類やLinuxのonline数だけでPMPの能力を推定せず、
ファームウェアのHart別ログも確認します。既知の構成は[実機調査](hardware/jupiter2/jupiter2-hardware-compatibility.md)、
PMPの16/32個混在は[対応計画と結果](doc/jupiter2-heterogeneous-pmp-plan.md)を参照してください。

<a id="capture-nor"></a>
### 2.3 NOR区画容量の確認とファームウェアのバックアップ

[OpenSBI区画のバックアップ](doc/milkv-jupiter2-opensbi-replacement.md#capture-opensbi-partition)と
[Linux起動設定のバックアップ](doc/milkv-jupiter2-stack-install.md#5-実機の現状記録とバックアップ)に従い、
同じ `INFO_DIR` の下に区画情報・元OpenSBI・起動設定を保存します。
バックアップのハッシュを記録し、対応する復旧方法と販売元FSBL/U-Bootの入手元も確認します。

NOR用FITを同梱するbundleを作る場合は、既存の [容量確認スクリプト](scripts/check-jupiter2-install-capacity.py)
を実機にコピーし、同じ端末で実行します。このスクリプトはsysfsから
`opensbi` 区画のデバイス名、NOR容量、消去単位を取得し、bundle作成で使う
`capacity_bytes` をJSONに出力します。

```bash
python3 scripts/check-jupiter2-install-capacity.py --json > "$INFO_DIR/jupiter2-nor-capacity.json"
```

今回の実測では`mtd5`の`opensbi`が`0x60000`＝393216 bytes（384 KiB）です。
番号や容量は実機の`/proc/mtd`で再確認してください。
詳しい読取り調査は[SPI NOR調査](doc/jupiter2-spi-nor-inspection.md)を参照してください。

<a id="capture-save"></a>
### 2.4 取得情報・バックアップを開発PCへ保存

**作成後は、記録・バックアップのディレクトリ全体を実機外の開発PCの `hardware/jupiter2/captures/<採取ID>/` にコピーしてください。**
実機の `INFO_DIR` の中身をそこに配置し、開発PCで記録した電源投入からのUARTログを
`uart.log` として同じ場所に保存します。SPLのUSB転送上限も採取する場合は、
対象機をSPL Fastboot段階にして、開発PCで次を実行します。複数台が接続されている
場合は `fastboot -s SERIAL` で対象機を指定します。

```bash
CAPTURE_ID=20261124-165032  # 実機で採取したIDに置き換える
CAPTURE_DIR="$PWD/hardware/jupiter2/captures/$CAPTURE_ID"
(
    set -o pipefail
    cd "$CAPTURE_DIR" || exit
    fastboot getvar max-download-size 2>&1 | tee spl-fastboot.log
)
```

販売元から入手した同一リリースの `FSBL.bin`、`esos.itb`、`fw_dynamic.itb`、
`u-boot.itb` は `hardware/jupiter2/vendor/` に置きます。入手元・リリース・
SHA-256を記録し、現在の実機に対応することを照合してください。差し替えた場合は、
既存の `scripts/extract-jupiter2-vendor-dtbs.py` でU-Boot用DTBと
ESOSのRCPU用DTBを同じ `vendor/` に抽出します。
[保存先とDTB抽出手順](hardware/jupiter2/README.md)

開発PCのリポジトリルートで `CAPTURE_ID` を設定し、コピーとログ採取が済んだ後に
全ファイルのハッシュを記録します。

```bash
CAPTURE_ID=20261124-165032  # 実機で採取したIDに置き換える
(
    set -euo pipefail
    cd "hardware/jupiter2/captures/$CAPTURE_ID"
    find . -type f ! -path ./SHA256SUMS -print0 |
        sort -z | xargs -0 -r sha256sum > SHA256SUMS
    sha256sum -c SHA256SUMS
)
```

QEMUが生成したDTBやDTSは `.build-k3/dtb-compare/` に置きます。
実機の採取ディレクトリは実機が起動しなくなった場合にも取り出せる場所に保存します。

### 採取ファイルとビルドの対応

| 用途 | スクリプトが実際に使う入力 |
| --- | --- |
| Keystone版RAM起動イメージ | `scripts/build-jupiter2-ram-boot.sh` は `vendor/esos.itb` と `vendor-fit.json` のESOS構成を使い、OpenSBI・FSBL・U-Bootをビルドします。採取した上限は `FASTBOOT_LOG="$CAPTURE_DIR/spl-fastboot.log"` で渡す場合に使います。 |
| NOR導入用bundle | 実機で採取した `jupiter2-nor-capacity.json` の `capacity_bytes` を読み取り、`scripts/build-jupiter2-install-image.py` に `--capacity-bytes` で渡します。 |
| 販売元DTB抽出 | `scripts/extract-jupiter2-vendor-dtbs.py` は `vendor-fit.json`、`vendor/u-boot.itb`、`vendor/esos.itb` を読み、`vendor/` にDTBを出力します。 |
| LinuxビルドとQEMU起動 | Linuxビルドは `hardware/jupiter2/linux.config`、`run-k3.sh` は `hardware/jupiter2/qemu.conf` を読みます。 |

`running.dtb` とLinux・UARTの採取記録は構成の照合や復旧に使います。
通常のビルドは `captures/` を自動検索しません。実機LinuxのDTBを加工する場合は
`scripts/prepare-jupiter2-keystone-linux-dtb.py` の `--input` に対象DTBを明示します。
[実機用イメージのビルド手順](doc/jupiter2-build-install-test.md)

ここまでで元の起動構成と復旧に必要な情報をそろえてから、deployへ進みます。

<a id="phase-build"></a>
## 3. フェーズ2：開発PCでのビルド

### 3.1 cloneと依存ツールのインストール

以下はUbuntu 24.04等のAPT系開発PCで実行します。

```bash
git clone https://github.com/yutaka-ishikawa/Jupiter2.git
cd Jupiter2
sudo bash scripts/install-build-deps.sh

# FIT作成・ESOS展開・実機へのRAM転送に使う追加ツール
sudo apt-get install -y u-boot-tools lzop fastboot
```

コンパイルは通常ユーザーで実行します。依存ツールの導入後、開発PCのリポジトリルートで
`CROSS_COMPILE` を設定します。これはクロスコンパイラーのコマンド名の接頭辞で、末尾の
`-` を含めます。例えば `gcc` を付けると `riscv64-linux-gnu-gcc` になります。
`export` すると、同じシェルから実行したLinux・OpenSBI・OP-TEEのビルドに設定が引き継がれます。

```bash
export CROSS_COMPILE=riscv64-linux-gnu-
"${CROSS_COMPILE}gcc" -dumpmachine
```

`riscv64-linux-gnu` と表示されたら、同じシェルでビルドを続けます。新しい端末で再開するときは
再度設定してください。コンパイラーを独自の場所に配置した場合は、その場所を
`PATH` に追加するか、次のように絶対パス付きの接頭辞を指定します。

```bash
export CROSS_COMPILE=/opt/riscv/bin/riscv64-linux-gnu-
"${CROSS_COMPILE}gcc" -dumpmachine
```

`JOBS` はビルドの並列数です。例えば `make keystone JOBS=20` でその実行の並列数を20にします。
初回のQEMU・ゲストツール・rootfs等の準備には、外部ソースの取得が発生する場合があります。

#### 実機向け成果物の出力先

以下は、開発PCで各作成手順のコマンドを実行するときに設定するシェル変数です。
設定したパスは `printf '%s\n' "$OUT_RAM_BOOT"` のように確認できます。

| 変数 | 成果物と出力先の例 |
| --- | --- |
| `OUT_RAM_BOOT` | RAM起動用のFSBL、統合FIT、Linux用DTB。例 `work/jupiter2-ram-boot/keystone-optee-<日時>/` |
| `OUT_RAM_BUNDLE` | USB RAM転送用の `ram-boot-bundle.tar.gz`。例 `$OUT_RAM_BOOT/ram-boot-bundle/` |
| `OUT_NOR_BUNDLE` | Linux Image・モジュール・Keystoneアプリを含む通常bundle。例 `work/jupiter2-release-<日時>/` |
| `OUT_NOR_FIRMWARE` | OpenSBIのFITのみを含むNOR用bundle。例 `work/jupiter2-firmware-<日時>/` |

同梱FITは `$OUT_RAM_BOOT/release/images/ram-boot-keystone.itb`、
Linuxの配置に使う通常bundleは `$OUT_NOR_BUNDLE/bundle.tar.gz` にあります。
[実機向けビルド手順](doc/jupiter2-build-install-test.md)

### 3.2 開発用の全体ビルドと出力先（任意）

```bash
make build JOBS=20
```

QEMU、OpenSBI＋SM、Linuxとmodules、SDK/Eyrie、Keystone driver、sample群、
乱数・暗号の各profile、verificationプログラムと検証用modulesをビルドします。

**`make build` が正常に完了していれば、3.2〜3.5節のビルドは完了済みです。**
3.2節の `make build` の再実行と、3.3節の `make firmware`、3.4節の `make keystone`、
3.5節の `make samples` の個別実行は省略できます。
QEMUで試験する場合は3.6節へ、実機用のOP-TEE・fTPM・同梱FITと配布bundleを作る場合は3.7〜3.8節へ進みます。
**このコマンドではQEMU試験、実機への配置、RAM用統合FITの作成、NOR書き込みは行いません。**

| 成果物・用途 | 既定の場所 |
| --- | --- |
| QEMU/Linux/通常firmwareの作業領域 | `.build-k3/` |
| SDK/Eyrie/driverの作業領域 | `.build-keystone/` |
| 配置前の成果物 | `.build-keystone/stage/` |
| sampleのELF・runner・配布package | `samples/*/build/` |
| verificationの成果物 | `verifications/`内の各buildディレクトリ |
| 開発PCの`make install`による配置先 | `install/keystone/` |

`JOBS=20`は各ビルド工程内の並列数です。工程の順序はMakefileが管理します。
変数・個別ターゲット・出力の詳細は[make手順](doc/make-build-install.md)を参照してください。

### 3.3 OpenSBI＋Keystone SMのビルド

OpenSBI＋Keystone SMだけをビルドする場合は、次を実行します。
実機用だけを作る場合は3.2節を省き、ここでOpenSBIを用意してから3.4節へ進めます。
3.7節から参照する実機用ビルド手順の第1.4節でも`make opensbi`を実行するため、
そこでOpenSBIを用意する場合はこの節を省けます。

```bash
make firmware JOBS=20
```

通常の起動用BINは次です。SM単体の`sm-combined.o`では起動しません。

```text
.build-k3/firmware/build-opensbi-k3-keystone/platform/generic/firmware/fw_dynamic.bin
```

通常版のcrypto providerは`unavailable`です。QEMU開発鍵を使う`qemu-dev`は別profileで、
helloの動作からattestation/sealingの利用可否を判断しないでください。
SMの最適化・生成サイズは[サイズ調査](doc/jupiter2-firmware-size-reduction.md)を参照してください。

### 3.4 Linuxカーネル・モジュール・ドライバーのビルド

Linuxカーネル・モジュールとKeystoneドライバーをビルドするには、次を実行します。

```bash
export CROSS_COMPILE=riscv64-linux-gnu-
make keystone JOBS=20
```

`make keystone`は依存するSM・Linux・SDK/Eyrieを処理し、対応するドライバーとguest-overlayを作ります。
Linuxのビルドも含むので、`make linux`の個別実行は不要です。
OpenSBIへのSMのリンクは`make firmware`または`make opensbi`が行います。
標準のJupiter2 Linux設定でIMA（`ima-ng`、SHA-256、PCR 10）とfTPMドライバーを有効にします。
Imageは`.build-k3/linux/arch/riscv/boot/Image`、driverは`.build-keystone/driver/keystone-driver.ko`です。
実機へは同じkernel buildに対応するmodulesとdriverを配置します。

### 3.5 SDK・Eyrie・sampleのビルド

```bash
make samples JOBS=20
```

依存するSDKと二つのEyrie profileも準備します。

```text
samples/helloworld/build/hello.ke
samples/hello-native/build/hello-native.ke
samples/attestation/build/attestor.ke
samples/tests/build/tests.ke
```

`test-loop`等のEnclave用ELFはrunner経由で起動します。Linuxから直接実行するプログラムではありません。
構成と実行方法は[samples](samples/README.md)、既存examplesとの関係は[統合説明](doc/keystone-examples-integration.md)を参照してください。

### 3.6 QEMUでの動作確認（任意）

ビルド完了後、起動中のQEMUを停止し、開発PCの実行用ディレクトリへ配置します。

```bash
make install
bash scripts/run-k3.sh --image keystone --pmp-profile mixed
```

`make install`は再コンパイルせず、`install/keystone/`とQEMU用rootfsを作成・更新します。
実機には書き込みません。初回はBianbu baseアーカイブを取得する場合があります。

起動確認に加え、sampleのCREATE/RUN、OCALL、RESUME、正常終了、DESTROYまで試験します。
全Hartの起動だけでは、ホストへの共有メモリー復帰等の不具合は検出できません。
[QEMU運用手順](doc/jupiter2-qemu-operations.md)、[sample実行](samples/README.md)、
[verification](verifications/README.md)へ進んでください。
現在の`samples/run-qemu.py`による通常試験と、混在PMP用の専用試験の範囲は区別します。

### 3.7 OP-TEE Core、fTPM、同梱FITを用意する

開発PCで、構成に応じて実機用ビルド手順を選びます。
標準のKeystone＋OP-TEE＋fTPM＋Linux IMA構成では、Measured Bootが既定で有効です。
OP-TEEのみをビルドする場合は、手順1の前に `export JUPITER2_MEASURED_BOOT=0` を実行します。
[Measured Bootのビルド設定（3.10節）](#measured-boot)

第1.6節は実機への配置・起動確認の手順です。3.7節のビルド段階では実行せず、
標準構成では3.8節で通常bundleを作成してから、[READMEの第4章](#phase-deploy)で実機への配置と起動確認を行います。
別の開発PCからUSB転送する場合は、配置前に第1.7節でRAM起動用bundleを作ります。

1. [OP-TEE Coreのビルド（第1.2節）](doc/jupiter2-build-install-test.md#12-op-tee入り構成の共通準備)

   Jupiter2実機向けの評価用OP-TEE Core `tee.bin` と、fTPM TAのビルドに使うRV64 dev kitを作ります。

   - **OP-TEEのみ**：[1.2](doc/jupiter2-build-install-test.md#12-op-tee入り構成の共通準備) → [1.3](doc/jupiter2-build-install-test.md#13-op-teeのみ) → [1.5](doc/jupiter2-build-install-test.md#optee-fit-build)
   - **Keystone＋OP-TEE（標準構成）**：[1.2](doc/jupiter2-build-install-test.md#12-op-tee入り構成の共通準備) → [1.4](doc/jupiter2-build-install-test.md#14-keystoneとop-teeを同梱する) → [1.5](doc/jupiter2-build-install-test.md#optee-fit-build)

   第1.5節では、選んだ構成の同梱FIT、対応する `FSBL.bin`、`microsoft,ftpm` 入りのLinux用DTBを生成します。
   標準構成のFITは `ram-boot-keystone.itb`、Linux用DTBは `k3-pico-itx-keystone-optee.dtb` です。
   同じビルドのFSBLとFITを対で使います。

2. [fTPM TAとtee-supplicantのビルド](doc/jupiter2-build-install-test.md#hardware-ftpm-build)

   上記で作ったRV64 dev kitを使って署名済みfTPM TAをビルドします。静的リンク版 `tee-supplicant` も
   ビルドし、両方を `jupiter2-ftpm.tar` にまとめます。
   `jupiter2-ftpm.tar` は後で第4.1節で他のファイルと一括で実機にコピーするため、ここではリンク先の最初のビルド用スクリプトだけを実行してください。

3. [USB RAM起動用bundleの作成（第1.7節）](doc/jupiter2-build-install-test.md#ram-boot-bundle)

   別の開発PCからUSB転送する場合は、第1.5節で作ったFSBLとFITを `ram-boot-bundle.tar.gz` にまとめます。
   ここではリンク先の最初のbundle作成用スクリプトだけを実行してください。
   第4.1節の転送作業で、このtarとSHA-256ファイルをUSB転送用の開発PCにコピーします。
   実機には、第4.4節で展開済みのFSBLとFITをUSBで転送します。

### 3.8 USB RAM起動で使うLinux配布bundleを作る

USB RAM起動でMeasured Bootを実機確認する場合は、第3.7節で用意した
`FSBL.bin` と `ram-boot-keystone.itb` を使います。
実機のストレージに配置するLinux Image、カーネル設定、モジュール、
Keystoneドライバー、アプリは、以下の手順でLinux配布bundleにまとめます。
開発PCのリポジトリルートで実行します。

```bash
OUT_NOR_BUNDLE="$PWD/work/jupiter2-release-$(date +%Y%m%d-%H%M%S)"
python3 scripts/build-jupiter2-install-image.py --linux-only --output "$OUT_NOR_BUNDLE"
```

成果物は `$OUT_NOR_BUNDLE/bundle.tar.gz` と `$OUT_NOR_BUNDLE/bundle.tar.gz.sha256` です。
後続手順でも同じ変数名で出力先を参照します。`--linux-only` ではNOR区画容量の指定は不要です。
fTPM TA・`tee-supplicant`、Linux用DTBを含む転送物は第3.9節を確認し、
第4.1節から実機への配置、第4.4節でUSB RAM起動に進みます。

NORへ書き込んで起動する場合は、対象実機の区画容量を使う既存の手順を参照してください。
[実機用ビルド手順の第2章「NOR導入用のbundle」](doc/jupiter2-build-install-test.md#nor-bundle) ·
[実機スタック導入手順の第8章「ブートイメージの導入」](doc/milkv-jupiter2-stack-install.md#8-ブートイメージの導入)

### 3.9 実機用イメージのまとめ

標準構成（Keystone＋OP-TEE＋fTPM＋Linux IMA）では、開発PCで以下のファイルを用意します。
`.build-k3/` から始まるパスはリポジトリルートからの相対パスです。

| 生成先 | 生成箇所・用途・転送先 |
| --- | --- |
| `$OUT_NOR_BUNDLE/bundle.tar.gz` と `$OUT_NOR_BUNDLE/bundle.tar.gz.sha256` | 3.8節で作成。Linux Image、対応モジュール、Keystoneドライバー、アプリの配布用。4.1節でJupiter2実機へ転送し、4.2節で配置します。 |
| `.build-k3/optee-hardware/ftpm/jupiter2-ftpm.tar` | 3.7節の手順2で作成。fTPM TAと `tee-supplicant` を収録。4.1節でJupiter2実機のホームディレクトリへ転送し、4.3節でinitrdに組み込みます。 |
| `$OUT_RAM_BOOT/release/images/k3-pico-itx-keystone-optee.dtb` | 3.7節の手順1で生成。`microsoft,ftpm` 入りのLinux用DTB。4.1節でJupiter2実機へ転送し、4.3節で配置します。 |
| `$OUT_RAM_BOOT/release/images/FSBL.bin` と `$OUT_RAM_BOOT/release/images/ram-boot-keystone.itb` | 3.7節の手順1で生成。USB RAM起動用のFSBLと統合FIT。4.4節でUSB転送用の開発PCから同じビルドの2ファイルを対で実機へ転送します。 |
| `$OUT_RAM_BUNDLE/ram-boot-bundle.tar.gz` と `$OUT_RAM_BUNDLE/ram-boot-bundle.tar.gz.sha256` | 別の開発PCからUSB転送する場合に3.7節の手順3で作成。4.1節でUSB転送用の開発PCへコピーし、展開したFSBLとFITを4.4節で使います。 |

開発PCのリポジトリルートで、ビルド時に設定した出力先を使ってファイルの存在を確認します。
別の開発PCからUSB転送する場合は、`OUT_RAM_BUNDLE` に第3.7節の手順3で使った出力先も設定します。

```bash
(
    : "${OUT_NOR_BUNDLE:?通常bundleの出力先を設定してください}"
    : "${OUT_RAM_BOOT:?RAM起動用FITの出力先を設定してください}"
    files=(
        "$OUT_NOR_BUNDLE/bundle.tar.gz"
        "$OUT_NOR_BUNDLE/bundle.tar.gz.sha256"
        .build-k3/optee-hardware/ftpm/jupiter2-ftpm.tar
        "$OUT_RAM_BOOT/release/images/k3-pico-itx-keystone-optee.dtb"
        "$OUT_RAM_BOOT/release/images/FSBL.bin"
        "$OUT_RAM_BOOT/release/images/ram-boot-keystone.itb"
    )
    if [[ -n "${OUT_RAM_BUNDLE:-}" ]]; then
        files+=(
            "$OUT_RAM_BUNDLE/ram-boot-bundle.tar.gz"
            "$OUT_RAM_BUNDLE/ram-boot-bundle.tar.gz.sha256"
        )
    fi
    ls -ld -- "${files[@]}"
)
```

fTPM・IMA用の `initrd.img-<release>-ftpm-ima` は、上記のファイルを揃えた後、第4.3節でJupiter2実機上に生成します。

<a id="measured-boot"></a>
### 3.10 Measured Bootのビルド設定

標準のKeystone＋OP-TEE＋fTPM＋Linux IMA構成では、SPLとU-Boot本体のMeasured Bootを既定で有効にします。
3.7節の実機用ビルド手順では、`JUPITER2_MEASURED_BOOT` の未設定時に `1` を使用し、各コンポーネントに以下の設定を渡します。

| ビルド対象 | 既定で指定するオプション | 役割 |
| --- | --- | --- |
| FSBL（U-Boot SPL）・U-Boot本体・統合FIT | ビルダーの `--spl-measurement-log`。U-Boot側で `CONFIG_SPL_JUPITER2_MEASURED_BOOT=y` と `CONFIG_JUPITER2_LINUX_MEASURED_BOOT=y` を有効化 | SPLが起動時のイベントログを生成し、U-Boot本体がLinux起動直前のイベントをOpenSBI経由で追記します。 |
| OP-TEE Core | `CFG_CORE_TPM_EVENT_LOG=y`、`CFG_K3_FSBL_EVENT_LOG=y` | OpenSBIが確定したログを、保護領域からfTPM TAへ渡します。 |
| fTPM TA | `CFG_TA_MEASURED_BOOT=y`、`CFG_TA_EVENT_LOG_SIZE=8192` | 最大8 KiBのイベントログを再生し、SHA-256バンクのPCRに反映します。 |

実機起動時のLinux引数 `ima_ftpm=1 ima_hash=sha256` は、IMA初期化前にfTPMを準備し、IMAのハッシュをSHA-256に設定します。
対応するFSBL・FIT・fTPM TAを同じ構成で作り、第4章の手順で起動します。

測定対象、PCR割り当て、upstream U-Bootとの差分、QEMUでのPCR実測値は次の文書を参照してください。
[Jupiter2のブート測定対象とPCR割り当て](doc/jupiter2-linux-measured-boot.md)

<a id="phase-deploy"></a>
## 4. フェーズ3：実機への配置と起動確認

標準構成では、3.9節の成果物を使って、**転送・展開 → Linuxの配置 → initrdの生成とDTBの配置 → USB RAM起動**の順に進めます。
実機上で生成するのは、配置したLinuxに対応するfTPM・IMA用initrdです。

### 4.1 成果物を実機へ転送する

フェーズ1のバックアップを開発PCにも保存済みであることを確認します。
開発PCでリポジトリのルートに移動し、`OUT_NOR_BUNDLE` と `OUT_RAM_BOOT` に3.9節の出力先を指定します。
`JUPITER2_SSH` は実機へのSSH接続先に置き換えます。転送先の `$HOME` は実機側のログインユーザーのものです。

| 転送するもの | Jupiter2実機上のコピー先 |
| --- | --- |
| `bundle.tar.gz`、`bundle.tar.gz.sha256` | `$HOME/tmp/` |
| `k3-pico-itx-keystone-optee.dtb` | `$HOME/tmp/` |
| `jupiter2-ftpm.tar` | `$HOME/` |
| リポジトリの `scripts/jupiter2-ftpm-initramfs/` | `$HOME/tmp/jupiter2-ftpm-initramfs/` |

```bash
JUPITER2_SSH=user@jupiter2
ssh "$JUPITER2_SSH" 'mkdir -p "$HOME/tmp"' &&
scp "${OUT_NOR_BUNDLE:?通常bundleの出力先を設定してください}/bundle.tar.gz" \
    "$OUT_NOR_BUNDLE/bundle.tar.gz.sha256" \
    "${OUT_RAM_BOOT:?RAM起動用FITの出力先を設定してください}/release/images/k3-pico-itx-keystone-optee.dtb" \
    "${JUPITER2_SSH}:tmp/" &&
scp .build-k3/optee-hardware/ftpm/jupiter2-ftpm.tar "${JUPITER2_SSH}:" &&
scp -r scripts/jupiter2-ftpm-initramfs "${JUPITER2_SSH}:tmp/"
```

`FSBL.bin` と `ram-boot-keystone.itb` はUSB転送用の開発PCに置きます。ビルドしたPCから転送する場合は
`$OUT_RAM_BOOT/release/` を使います。別のPCから転送する場合は、そのPCに `ram-boot-bundle.tar.gz` と
対応するSHA-256ファイルをコピーし、検証して展開した `release/` を使います。
[別の開発PCでの展開手順](doc/jupiter2-build-install-test.md#ram-boot-bundle)

### 4.2 Linux・モジュール・sampleを配置する

Jupiter2実機のLinux上で、`$HOME/tmp` の通常bundleのSHA-256を照合して `$HOME/tmp/bundle/` に展開します。

```bash
(
    cd "$HOME/tmp" || exit
    sha256sum -c bundle.tar.gz.sha256 || exit
    if [[ -e bundle || -L bundle ]]; then
        printf '展開先が既に存在します %s/bundle\n' "$PWD" >&2
        exit 1
    fi
    tar -xzf bundle.tar.gz
)
```

展開先が既にある場合の手順と、展開後の事前検査は導入手順を参照してください。
[bundleの展開と事前検査](doc/milkv-jupiter2-stack-install.md#4-bundleの転送と事前検査)

実機の起動パーティションが `/boot` から参照できることを確認し、一括配置を実行します。

```bash
BUNDLE="$HOME/tmp/bundle"
cat "$BUNDLE/kernelrelease.txt"
findmnt -T /boot
sudo bash "$BUNDLE/tools/install-linux.sh"
```

`<release>` は `kernelrelease.txt` の値です。Imageと設定は `/boot/Image-<release>-keystone` と
`/boot/config-<release>-keystone`、モジュールとKeystoneドライバーは `/lib/modules/<release>/`、
hello二種は `/opt/keystone/<release>/` に配置されます。
上書き・バックアップの確認、配置先と失敗時の確認方法は導入手順第6章に記載しています。
[Linuxとアプリの配置](doc/milkv-jupiter2-stack-install.md#6-新linuxとアプリを追加配置する)

### 4.3 早期fTPM登録用のinitrdとLinux用DTBを配置する

4.2節の通常bundleの配置が済んだら、以下の順に進めます。

1. [早期登録ファイルの配置](doc/jupiter2-ftpm-ima-bianbu.md#2-bianbuのinitramfsに早期起動処理を追加する)の案内に従って実機でfTPMのtarを展開し、続けて次のスクリプトを実行してinitramfsフックを配置します。
   1つ目のスクリプトによる転送は第4.1節で完了しています。
2. bundleと配置済みImage・config・ドライバーを照合し、必要なら旧 `/boot/config-<release>` を
   バックアップしてから `mkinitramfs` で `/boot/initrd.img-<release>-ftpm-ima` を生成し、TA・supplicant・フックの実行ファイル・fTPMモジュールが含まれることを確認します。
   **この構成では通常の「新kernel用initrdを生成する」工程は省きます。**
   [早期登録用initrdの生成と確認](doc/jupiter2-ftpm-ima-bianbu.md#build-ftpm-ima-initrd)
3. `$HOME/tmp/k3-pico-itx-keystone-optee.dtb` を、U-Bootが読む `/boot/` 以下のDTBディレクトリに配置します。
   既存の `dtb_dir` が `spacemit/6.18.3-generic` なら、配置先は `/boot/spacemit/6.18.3-generic/` です。
   [実機用DTBの配置](doc/milkv-jupiter2-stack-install.md#linux用dtbを配置する)

復旧用に従来のImage・initrd・DTBを保持します。

### 4.4 同梱FITでBianbuをUSB RAM起動する

Jupiter2のUARTと **USB DRD Type-Cポート** をUSB転送用PCに接続します。DRDはDual-Role Dataの略です。
この手順ではType-CポートをUSBデバイス側として使い、データケーブル経由でBootROMのFDLとSPLのfastbootに接続します。

ビルド用PCとUSB転送用PCが異なる場合は、3.7節の手順3で作った次の2ファイルを、
ビルド用PCからUSB転送用PCの同じ空ディレクトリにコピーします。

- `$OUT_RAM_BUNDLE/ram-boot-bundle.tar.gz`
- `$OUT_RAM_BUNDLE/ram-boot-bundle.tar.gz.sha256`

**USB転送用PC**で、次の例の `$HOME/jupiter2-ram-boot` を実際のコピー先に置き換え、照合・展開します。

```bash
cd "$HOME/jupiter2-ram-boot" &&
sha256sum -c ram-boot-bundle.tar.gz.sha256 &&
tar -xzf ram-boot-bundle.tar.gz &&
REL="$PWD/release"
```

ビルド用PCから直接USB転送する場合は、同じPCで `REL="$OUT_RAM_BOOT/release"` を設定します。
`$REL/images/` にある同じビルドのFSBLとKeystone＋OP-TEE同梱FITを、FDL/fastbootで実機のRAMへ転送します。
UARTのU-Bootで新しいLinux Image、早期登録用initrd、同梱FITに対応するLinux用DTBをロードし、
既存のrootfs指定とコンソール設定に `ima_ftpm=1 ima_hash=sha256` を加えて起動します。
標準名のOP-TEE用DTBを指定した起動コマンド生成ツールは、この引数を既定で付加します。
[USB RAM起動ガイドの開始位置](doc/jupiter2-ram-boot-guide.md#ram-boot-start)

### 4.5 Linux IMAとfTPMの連携を確認する

LinuxでOP-TEEドライバーの初期化と、IMA初期化前のfTPM登録成功を確認します。
`/dev/tpmrm0` に対する `tpm2_getrandom` でfTPMの応答を確認し、IMA測定ログと
SHA-256バンクのPCR 10を測定前後で照合します。
[実機での起動と連携確認](doc/jupiter2-build-install-test.md#linux-imaとftpmの連携を確認する)

### 4.6 Keystone sampleを実行する

実機Linuxでkernel release、オンラインCPU、対応driverと`/dev/keystone_enclave`を確認し、
[アプリ試験第6章](doc/jupiter2-keystone-app-test.md)の直接コマンドでhello二種を一つずつ実行します。
今回の配置先は次です。

```text
/opt/keystone/6.18.3/hello.ke
/opt/keystone/6.18.3/hello-native.ke
```

アプリの期待出力・終了コード0・DESTROYと、SM/Linuxに例外がないことを確認します。
失敗した場合はUARTとdmesgを保存し、[不具合台帳](doc/keystone-bug-report.md)と照合します。
UTM読み取りの終了139については[KSB-073の修正・試験結果](doc/jupiter2-utm-host-access-issue.md)を参照してください。

### 4.7 KeystoneのみをNORへ導入する場合

Keystoneのみの構成を採用し、RAM起動とsample試験の成功後に永続導入する場合の手順です。
実機の容量・バックアップ・最終ITBのhashを再確認し、
[導入手順第8章](doc/milkv-jupiter2-stack-install.md#8-ブートイメージの導入)の書き込み・読み戻し・再起動確認へ進みます。
RAM起動用の統合FITを、そのままNORのOpenSBI区画へ書く手順ではありません。

### 4.8 各段階のrollbackとFDLリカバリー

試験起動が失敗した場合は、元のファームウェアとkernel/initrd/DTB・起動設定で起動します。
NOR更新後に失敗した場合は、実機外にも保存した元OpenSBIのバックアップを使って復旧します。
[導入手順第10章](doc/milkv-jupiter2-stack-install.md)と
[RAM起動・FDL準備](doc/jupiter2-ram-boot-procedure.md)に、起動できない場合の復旧経路を記載しています。

<a id="rebuild"></a>
## 5. 個別コンポーネントを修正した場合の再ビルド・再配置

| 変更したもの | 開発PCでの主なbuild | その後の作業 |
| --- | --- | --- |
| SM/OpenSBI | `make firmware JOBS=20` | RAM統合FITを再作成し、同じLinuxで再試験。QEMU用は`make install-opensbi` |
| OP-TEE Core | [実機用Coreのビルド](doc/jupiter2-build-install-test.md#12-op-tee入り構成の共通準備) | 対応するTAと同梱FITを用意して再試験 |
| fTPM TA / supplicant | [実機用fTPMのビルド](doc/jupiter2-build-install-test.md#hardware-ftpm-build) | 早期登録用initrdを作り直し、PCR 10を確認 |
| kernel/driver | `make keystone JOBS=20` | 対応Image/modules/driverを再配布し、initrd生成と一時起動を再確認 |
| SDK/Eyrie | `make samples JOBS=20` | 二つのruntime profileとpackageを更新し、OCALL・正常終了まで再試験 |
| sampleアプリのみ | `make -C samples` | 作成したpackageを更新。SDK/runtime準備済みの場合 |
| QEMUモデル | `make qemu JOBS=20` | `make install-qemu`後、既存構成と変更対象構成で再試験 |

buildとinstallには同じ`K3_BUILD_DIR`、`KEYSTONE_BUILD_DIR`、`PREFIX`を指定します。
`make install`は古い成果物の鮮度を自動判定しないため、ソース変更後はbuild→installの順に実行します。
ビルド先の変更、cleanup、既存rootfsの更新は[make手順](doc/make-build-install.md)と
[QEMU運用手順](doc/jupiter2-qemu-operations.md)を参照してください。

<a id="status"></a>
## 6. 既知の制約・不具合・検証状況

- 2026年11月29日、Pico-ITX実機のBianbu起動でKeystone・OP-TEE・fTPM・Linux IMAの連携動作を確認しました。
  確認時点のソースに `Keystone-optee-ftpm-ima-integration-v0` タグを付けています。
  [Bianbu実機確認の記録](doc/jupiter2-ftpm-ima-bianbu.md#bianbu-hardware-result)
- 試験用Imageとinitramfsによる実機試験では、測定ダイジェストから再計算したPCR 10が実測値と一致しました。
  [試験用Imageでの実機結果](doc/jupiter2-ftpm-ima-hardware-test.md#4-pico-itx実機の結果)
- 評価用の早期fTPM構成では、再起動するとfTPMのストレージ状態は失われます。
- 実機では販売元版を含む参照RAM起動経路でU-Boot・UFS・Linux起動を確認しています。
- KSB-073修正後は、実QEMUのLinux guestで提供hello二種を一律/混在PMP構成とCPU3/8で実行し、計8回の正常終了を確認しました。
  修正前の同じ位置のload access fault・終了139もQEMUで再現しています。
- これは全sample・全verification suite、修正版の実機hello、DMA隔離、attestation/sealingの一括合格ではありません。
- QEMUの実機との差は[PMP・domain・周辺機器の不足一覧](doc/jupiter2-qemu-hardware-test-gaps.md)、
  バグごとの修正・試験範囲は[不具合台帳](doc/keystone-bug-report.md)を参照してください。
- LinuxのSstcとSMのM_TIMERは[共存方式](doc/keystone-sstc-coexistence.md)を使います。
  過去のSstcを抑止する方針と、現在の実装を混同しないでください。

<a id="documents"></a>
## 7. 詳細ドキュメント一覧

| 用途 | ドキュメント |
| --- | --- |
| ビルド全般・出力・install・変数 | [makeによるビルドと配置](doc/make-build-install.md) |
| UART接続・PC端末設定 | [UART接続手順](doc/milkv-jupiter2-uart.md) |
| 実機情報・CPU/メモリーの記録 | [実機調査](hardware/jupiter2/jupiter2-hardware-compatibility.md)、[インベントリ](hardware/jupiter2/jupiter2-hardware-inventory.json) |
| バックアップ・Linux配置・NOR更新・復旧 | [実機導入手順](doc/milkv-jupiter2-stack-install.md)、[OpenSBI置換調査](doc/milkv-jupiter2-opensbi-replacement.md) |
| RAM起動の操作・イメージ作成 | [RAM起動ガイド](doc/jupiter2-ram-boot-guide.md)、[準備・判断手順](doc/jupiter2-ram-boot-procedure.md) |
| RAM起動したU-Bootから販売元Linuxを起動 | [販売元Linuxの一時起動手順](doc/jupiter2-vendor-linux-ram-boot.md) |
| 参照FSBL/ESOS/RPMIの整合 | [開発記録](doc/jupiter2-reference-ram-boot-development.md)、[試験手順](doc/jupiter2-reference-ram-boot-tests.md) |
| SM用DTB・実機hello試験 | [SM起動・アプリ試験](doc/jupiter2-keystone-app-test.md) |
| QEMU/Bianbuの操作・共有・ゲストツール | [QEMU運用手順](doc/jupiter2-qemu-operations.md)、[guestコマンド](doc/keystone-guest-commands.md) |
| samplesと既存examplesの関係 | [samples](samples/README.md)、[統合説明](doc/keystone-examples-integration.md)、[変更レビュー](doc/keystone-samples-change-review.md) |
| 実guestの検証・検証範囲 | [verification](verifications/README.md)、[検証方法](doc/keystone-verification-methods.md)、[sampleの過去結果](samples/results.md) |
| 混在PMP・粒度・UTM復帰 | [16/32 PMP](doc/jupiter2-heterogeneous-pmp-plan.md)、[PMP実機調査](doc/jupiter2-pmp-granularity-issue.md)、[KSB-073](doc/jupiter2-utm-host-access-issue.md) |
| 容量削減・大容量EPM・タイマー・reset | [firmwareサイズ](doc/jupiter2-firmware-size-reduction.md)、[大容量EPM](doc/keystone-large-epm.md)、[Sstc共存](doc/keystone-sstc-coexistence.md)、[system reset](doc/keystone-system-reset.md) |
| Eyrie/raw loader等の過去の修正 | [累積修正記録](doc/keystone-cumulative-changes.md)、[Eyrie入口問題](doc/keystone-eyrie-entry-build-id.md) |
| 乱数SBI 3001 | [移植計画](doc/keystone-sbi-3001-plan.md)、[3方式設計](doc/keystone-sbi-3001-three-backends.md)、[実装記録](doc/keystone-sbi-3001-implementation.md)、[試験](verifications/random/README.md) |
| attestation/sealing SBI 3002/3003 | [共通計画](doc/keystone-sbi-3002-3003-joint-plan.md)、[3003計画](doc/keystone-sbi-3003-plan.md)、[実装記録](doc/keystone-sbi-3002-3003-implementation.md)、[試験](verifications/crypto/README.md) |
| 未移植機能・OP-TEE同居 | [移植計画](doc/keystone-porting-plan.md)、[Keystone・OP-TEE同居設計](doc/keystone-optee-coexistence-design.md) |
| バグの追跡 | [不具合台帳](doc/keystone-bug-report.md) |
