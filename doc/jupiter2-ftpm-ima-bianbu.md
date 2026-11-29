# IMAとfTPMをBianbu起動に組み込む

Pico-ITXで通常のBianbu rootfsを起動しながら、IMA初期化前にfTPMを登録する。
カーネルの起動引数 `ima_ftpm=1` で早期処理を有効にする。カーネルは
initramfsの展開を待って `/jupiter2-ftpm-prepare` を実行し、その終了後にIMAを初期化する。
試験専用Imageとinitramfsによる実機の結果は別の手順に記録している。
[Pico-ITXの試験結果](jupiter2-ftpm-ima-hardware-test.md#4-pico-itx実機の結果)

## 1. カーネルとOP-TEEを用意する

更新したJupiter2リポジトリから `make linux JOBS=20` でK3 Linuxをビルドする。
`CONFIG_IMA=y`、`CONFIG_IMA_MEASURE_PCR_IDX=10`、`CONFIG_OPTEE=y`、
`CONFIG_RISCV_SBI_MPXY_MBOX=y`、`CONFIG_TCG_FTPM_TEE=m`、
`CONFIG_BINFMT_SCRIPT=y` を確認する。
実機で同じビルドのImage、config、モジュールを配置する。
既存のカーネルも起動できるよう、試験用のカーネルリリースまたは別の起動エントリーを使用する。
[Linuxのビルド](jupiter2-build-install-test.md#linux-kernel-build) ·
[実機への配置](milkv-jupiter2-stack-install.md#6-新linuxとアプリを追加配置する)

基本動作を確認した実機用Keystone・OP-TEE同梱FITと、そのFITに対応する
`microsoft,ftpm` 入りのLinux用DTBを使う。FITのCoreが検証できる署名済みfTPM TAと、
静的リンクされたRV64版 `tee-supplicant` を用意する。
[実機用TAとsupplicantのビルド](jupiter2-build-install-test.md#hardware-ftpm-build)

## 2. Bianbuのinitramfsに早期起動処理を追加する

開発PCのJupiter2リポジトリのルートから、`scripts/jupiter2-ftpm-initramfs/` を
**実機の `$HOME/tmp/`** にコピーする。`user@jupiter2` は実機のSSH接続先に置き換える。

```sh
JUPITER2_SSH=user@jupiter2
ssh "$JUPITER2_SSH" 'mkdir -p "$HOME/tmp"' &&
scp -r scripts/jupiter2-ftpm-initramfs "${JUPITER2_SSH}:tmp/"
```

コピー後、実機上で次を実行する。

```sh
cd "$HOME/tmp/jupiter2-ftpm-initramfs"
```

先に `$HOME/jupiter2-ftpm.tar` を `$HOME/jupiter2-optee/ftpm` に展開する。
実機スタック導入手順の最初の展開ブロックを使い、以下の `FTPM_STAGE` から両ファイルを取り込む。
[実機でのfTPM tarの展開](milkv-jupiter2-stack-install.md#op-teeのlinux側ファイルを追加配置する)

```sh
(
    set -eu
    FTPM_STAGE="$HOME/jupiter2-optee/ftpm"
    ASSETS=/usr/local/lib/jupiter2-ftpm-initramfs
    UUID=bc50d971-d4c9-42c4-82cb-343fb7f37896

    test -s "$FTPM_STAGE/tee-supplicant"
    test -s "$FTPM_STAGE/$UUID.ta"
    sudo mkdir -p "$ASSETS" /etc/initramfs-tools/hooks
    sudo install -m 0755 prepare "$ASSETS/prepare"
    sudo install -m 0755 "$FTPM_STAGE/tee-supplicant" "$ASSETS/tee-supplicant"
    sudo install -m 0644 "$FTPM_STAGE/$UUID.ta" "$ASSETS/$UUID.ta"
    sudo install -m 0755 hook /etc/initramfs-tools/hooks/jupiter2-ftpm
)
```

カーネルリリースを、手順1で配置したモジュールのディレクトリ名に合わせる。
例の `6.18.3` は新しいカーネルのリリースに置き換える。initramfsは別名で生成する。

```sh
KREL=6.18.3
sudo mkinitramfs -o "/boot/initrd.img-$KREL-ftpm-ima" "$KREL"
lsinitramfs "/boot/initrd.img-$KREL-ftpm-ima" |
  grep -E 'jupiter2-ftpm|tpm_ftpm_tee[.]ko'
```

`jupiter2-ftpm-prepare`、`jupiter2-ftpm/tee-supplicant`、TAとfTPMモジュールが
含まれることを確認する。この構成はinitramfs-toolsとudevで `/dev` を
通常のrootfsへ引き継ぐBianbu起動を対象とする。devtmpfsは早期ヘルパーがマウントする。
後から通常の `/init` が同じ `/dev` をマウントしようとすると、既にマウント済みのため
`Device or resource busy` と表示される場合がある。

早期のsupplicantは `/dev/.jupiter2-ftpm` をルートにして動作するため、
initramfsからBianbuのrootfsに切り替わった後も同じ接続とストレージを利用する。
含める外部TAはfTPMのみ。REEストレージはdevtmpfs上にあり、再起動で失われる。
この構成の用途はIMA連携の評価であり、既存の永続TPM状態は引き継がない。
早期起動を使う構成では、同じOP-TEEデバイスに接続する別のsupplicantサービスを起動しない。

## 3. 一時起動して確認する

従来のBianbu用rootfs引数を使い、新しいImage、手順2のinitrd、実機用DTBを
U-Bootからロードする。従来の `bootargs` に `ima_ftpm=1 ima_hash=sha256` を追加し、
`booti` で一時起動する。試験専用の `ima_test_ftpm=1` は不要。
[U-Bootからの一時起動](jupiter2-ram-boot-guide.md#coexistence-linux-boot)

ログイン後に確認する。

```sh
sudo dmesg | grep -Ei 'fTPM preparation|TPM-bypass|ftpm-tee'
ls -l /dev/tpmrm0
sudo head /sys/kernel/security/ima/ascii_runtime_measurements
sudo tpm2_pcrread -T device:/dev/tpmrm0 sha256:10
```

`fTPM preparation completed before IMA initialization` と `/dev/tpmrm0` を確認する。
使用中のIMAポリシーが測定対象とする新しいファイルを読み、対応するIMAイベントが増えて
PCR 10が更新されることを確認する。ファイル測定ポリシー自体の設定は運用に合わせて行う。
早期ヘルパーが失敗するとカーネルに `fTPM preparation failed` が記録され、IMAの初期化は続行する。
復旧時は従来のImage・initrdと起動引数で起動する。

## 4. 検証範囲

Jupiter2の標準Kconfigを解決し、手順1の設定値を確認した。
16 hart QEMUでは、移植したカーネルのフックと早期起動ヘルパーを使い、試験用のramfsへ
切り替えた後にIMA測定とPCR 10の更新を確認した。Pico-ITX実機のBianbu rootfsを使った起動と
実機でのinitramfs-toolsによる生成・引き継ぎは未検証。
