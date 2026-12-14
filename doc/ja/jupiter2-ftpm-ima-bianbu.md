[English](../en/jupiter2-ftpm-ima-bianbu.md) | **日本語**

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

コピー後、実機上で先に `$HOME/jupiter2-ftpm.tar` を `$HOME/jupiter2-optee/ftpm` に展開する。
展開先に同名ファイルがあれば、対象のパスを表示してから上書きする。

```sh
(
    set -eu
    FTPM_UUID=bc50d971-d4c9-42c4-82cb-343fb7f37896
    FTPM_STAGE="$HOME/jupiter2-optee/ftpm"
    mkdir -p -- "$FTPM_STAGE"
    for file in "$FTPM_STAGE/$FTPM_UUID.ta" "$FTPM_STAGE/tee-supplicant"; do
        if [ -f "$file" ] || [ -L "$file" ]; then
            printf '上書きします %s\n' "$file"
        fi
    done
    tar -xf "$HOME/jupiter2-ftpm.tar" -C "$FTPM_STAGE" -- "$FTPM_UUID.ta" tee-supplicant
    test -s "$FTPM_STAGE/$FTPM_UUID.ta"
    test -s "$FTPM_STAGE/tee-supplicant"
)
```

展開が成功したら、続けて実機上で次のスクリプトを実行し、initramfsフックを配置する。
配置先に既存ファイルがあれば、対象のパスを表示してから上書きする。

```sh
(
    set -eu
    cd "$HOME/tmp/jupiter2-ftpm-initramfs"
    FTPM_STAGE="$HOME/jupiter2-optee/ftpm"
    ASSETS=/usr/local/lib/jupiter2-ftpm-initramfs
    HOOK=/etc/initramfs-tools/hooks/jupiter2-ftpm
    UUID=bc50d971-d4c9-42c4-82cb-343fb7f37896

    test -s "$FTPM_STAGE/tee-supplicant"
    test -s "$FTPM_STAGE/$UUID.ta"
    sudo mkdir -p "$ASSETS" /etc/initramfs-tools/hooks
    for file in "$ASSETS/prepare" "$ASSETS/tee-supplicant" "$ASSETS/$UUID.ta" "$HOOK"; do
        if sudo test -f "$file" || sudo test -L "$file"; then
            printf '上書きします %s\n' "$file"
        fi
    done
    sudo install -m 0755 prepare "$ASSETS/prepare"
    sudo install -m 0755 "$FTPM_STAGE/tee-supplicant" "$ASSETS/tee-supplicant"
    sudo install -m 0644 "$FTPM_STAGE/$UUID.ta" "$ASSETS/$UUID.ta"
    sudo install -m 0755 hook "$HOOK"
)
```

<a id="build-ftpm-ima-initrd"></a>
### 配置済みのカーネルに合わせて早期登録用initrdを作る

READMEの標準構成では、通常bundleを実機へ展開し、`tools/install-linux.sh` で
Image、モジュール、`/boot/config-<release>-keystone` を配置してから、以下を実機で実行する。
カーネルリリースはbundleの `kernelrelease.txt` から取得する。
通常の `initrd.img-<release>` の生成はこの起動には不要。

initramfs-toolsは `/boot/config-<release>` を参照する。このファイルが旧ビルドのもので
`cmp` に差分が出ていた場合も、まずbundleと配置済みのImage、`-keystone` 付きconfig、
Keystoneドライバーの組を照合する。一致したら、旧configに番号付きバックアップを作って
新しい設定を標準名に配置する。

```bash
(
    set -eu
    set -o pipefail
    BUNDLE="${BUNDLE:-$HOME/tmp/bundle}"
    KREL=$(cat "$BUNDLE/kernelrelease.txt")
    case "$KREL" in ''|.|..|*[!A-Za-z0-9._+-]*) exit 1;; esac
    CONFIG="/boot/config-$KREL"
    INITRD="/boot/initrd.img-$KREL-ftpm-ima"
    UUID=bc50d971-d4c9-42c4-82cb-343fb7f37896

    cmp -- "$BUNDLE/linux/Image" "/boot/Image-$KREL-keystone"
    cmp -- "$BUNDLE/linux/config" "$CONFIG-keystone"
    cmp -- "$BUNDLE/modules/$KREL/extra/keystone-driver.ko" \
      "/lib/modules/$KREL/extra/keystone-driver.ko"
    test -x /etc/initramfs-tools/hooks/jupiter2-ftpm
    modinfo -k "$KREL" tpm_ftpm_tee >/dev/null

    if ! cmp -s -- "$CONFIG-keystone" "$CONFIG"; then
        sudo install --backup=numbered -m 0644 -- "$CONFIG-keystone" "$CONFIG"
    fi
    cmp -- "$CONFIG-keystone" "$CONFIG"

    workdir=$(mktemp -d)
    trap 'sudo rm -f -- "$workdir/initrd"; rmdir -- "$workdir"' EXIT
    sudo mkinitramfs -o "$workdir/initrd" "$KREL"
    test -s "$workdir/initrd"
    listing=$(sudo lsinitramfs "$workdir/initrd")
    grep -Fx 'jupiter2-ftpm-prepare' <<< "$listing"
    grep -Fx 'jupiter2-ftpm/tee-supplicant' <<< "$listing"
    grep -Fx "jupiter2-ftpm/$UUID.ta" <<< "$listing"
    grep -E '/tpm_ftpm_tee[.]ko([.](gz|xz|zst))?$' <<< "$listing"
    sudo install --backup=numbered -m 0600 -- "$workdir/initrd" "$INITRD"
    sudo cmp -- "$workdir/initrd" "$INITRD"
    printf '早期fTPM登録用initrdを配置しました %s\n' "$INITRD"
)
```

OP-TEEのみの構成でLinuxを個別に配置した場合は、そのImageと同じビルドのconfigを
`/boot/config-<release>` に用意する。Keystone用bundleの照合を使う構成とは配置元が異なる。
対応リリースを `KREL` に指定し、フックを配置した状態で
`sudo mkinitramfs -o "/boot/initrd.img-$KREL-ftpm-ima" "$KREL"` を実行する。
`sudo lsinitramfs` で上の4種類のファイルを確認する。

この構成はinitramfs-toolsとudevで `/dev` を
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
切り替えた後にIMA測定とPCR 10の更新を確認した。

<a id="bianbu-hardware-result"></a>
### Pico-ITX実機のBianbu起動結果

2026年11月29日、Keystone＋OP-TEE同梱FITをUSB RAM起動し、早期fTPM登録用initrdを指定して
Bianbu 4.0.4にログインした。実機の操作者はKeystone、OP-TEE、fTPM、Linux IMAの連携動作を確認した。
確認時点のリポジトリ版は `Keystone-optee-ftpm-ima-integration-v0`（`c3d68fcce`）。

添付UARTログで、起動引数 `ima_ftpm=1 ima_hash=sha256` と
`ima: fTPM preparation completed before IMA initialization` を確認した。
新しいFITによる起動区間ではOP-TEEの `trace_syscall` は出力されなかった。
使用した `ram-boot-keystone.itb` のSHA-256は
`0262b2248c12585c4ee31d68e0fae03c4a413d9ecd9529a23fbd45ebcb8286d5`。

実機のLinuxで、IMAの測定ログとfTPMのSHA-256バンクのPCR 10を採取した。

```text
# cat /sys/kernel/security/ima/ascii_runtime_measurements
10 6bdad7efa602f84ca31ffe3f11ff7c476e25dcdd ima-ng sha256:7b6436b0c98f62380866d9432c2af0ee08ce16a171bda6951aecd95ee1307d61 boot_aggregate
# tpm2_pcrread -T device:/dev/tpmrm0 sha256:10
  sha256:
    10: 0xBF0D858E3904704B36740BC2DDCF4820B93A9323C1098338B7C38E338735257B
```

ログにある `sha256:7b6436b0c98f62380866d9432c2af0ee08ce16a171bda6951aecd95ee1307d61` は
`boot_aggregate` 自体のダイジェスト。PCR 10の期待値は、次の手順で計算した。
`||` はバイト列の連結、`LE32` は4バイトのリトルエンディアン、`NUL` はゼロ1バイトを表す。

```text
D = ログの boot_aggregate SHA-256 をデコードした32バイト
F1 = ASCII("sha256:") || NUL || D
F2 = ASCII("boot_aggregate") || NUL
T  = LE32(40) || F1 || LE32(15) || F2

SHA1(T)   = 6bdad7efa602f84ca31ffe3f11ff7c476e25dcdd
SHA256(T) = 7b400d2dda1901cf39118a43ceb3837cd1de0b584b757e8ee2cf173c9e1b3444

PCR 10 の期待値 = SHA256(ゼロ32バイト || SHA256(T))
                = 0xBF0D858E3904704B36740BC2DDCF4820B93A9323C1098338B7C38E338735257B
PCR 10 の実測値 = 0xBF0D858E3904704B36740BC2DDCF4820B93A9323C1098338B7C38E338735257B
```

`SHA1(T)` はログのテンプレートハッシュと一致した。初期値ゼロから
1件のイベントをextendしたSHA-256バンクのPCR 10は、期待値とfTPMの実測値が完全に一致した。

採取したBianbu測定ログはこの1イベント。追加ファイルの測定試験は
[Pico-ITXの試験用Imageでの結果](jupiter2-ftpm-ima-hardware-test.md#4-pico-itx実機の結果)に記録した。
