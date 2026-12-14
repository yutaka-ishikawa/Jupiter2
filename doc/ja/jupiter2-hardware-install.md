[English](../en/jupiter2-hardware-install.md) | **日本語**

# Jupiter2 実機へのインストール

Keystone・OP-TEE・fTPM・Linux IMAを実機のUSB RAM起動で確認するための導入手順です。
第1節はビルドした開発PC、第2節以降はJupiter2実機のBashで実行します。
各ブロックが成功してから次へ進みます。更新が途中で止まった場合は、配置を完了するか旧ファイルを復元してから再起動します。

## 1. 開発PCから実機へのパッケージコピー

リポジトリルートから、実機のログインユーザーの `$HOME/deploy/tmp/` にアーカイブとLinux用DTBを、
`$HOME/deploy/jupiter2-ftpm-initramfs/` にフックのファイルを転送します。
`OUT_NOR_BUNDLE` はREADME第3.8節で作ったLinux配布bundleの出力先に合わせます。

```bash
(
    set -eu
    : "${JUPITER2_SSH:?実機のSSH接続先を user@host 形式で設定してください}"
    OUT_NOR_BUNDLE="${OUT_NOR_BUNDLE:-$PWD/work/jupiter2-release-20261213-155217}"
    : "${OUT_RAM_BOOT:?第3.7節のRAM起動用出力先を設定してください}"
    ssh "$JUPITER2_SSH" 'mkdir -p "$HOME/deploy/tmp" "$HOME/deploy/saved_boot"'
    scp .build-k3/optee-hardware/ftpm/jupiter2-ftpm.tar "${JUPITER2_SSH}:deploy/tmp/"
    scp -r scripts/jupiter2-ftpm-initramfs "${JUPITER2_SSH}:deploy/"
    scp "$OUT_NOR_BUNDLE/bundle.tar.gz" "$OUT_NOR_BUNDLE/bundle.tar.gz.sha256" \
        "$OUT_RAM_BOOT/release/images/k3-pico-itx-keystone-optee.dtb" \
        "${JUPITER2_SSH}:deploy/tmp/"
)
```

USB転送には同じビルドのFSBLとFITを使用します。Linux用DTBは第4節で配置します。
[READMEの成果物一覧](../../README-ja.md#39-実機用イメージのまとめ)

## 2. fTPMのインストール

Measured Bootを有効にして作った `jupiter2-ftpm.tar` を展開し、fTPM TAと
`tee-supplicant`、早期起動処理、initramfsフックを実機に配置します。
第4節でinitrdへ取り込まれます。

```bash
(
    set -eu
    DEPLOY="$HOME/deploy"
    UUID=bc50d971-d4c9-42c4-82cb-343fb7f37896
    ASSETS=/usr/local/lib/jupiter2-ftpm-initramfs
    FTPM_STAGE=$(mktemp -d "$DEPLOY/tmp/ftpm.XXXXXX")
    tar -xf "$DEPLOY/tmp/jupiter2-ftpm.tar" -C "$FTPM_STAGE"
    test -s "$FTPM_STAGE/$UUID.ta"
    test -s "$FTPM_STAGE/tee-supplicant"
    sudo install -d -- "$ASSETS" /etc/initramfs-tools/hooks
    sudo install -m 0644 -- "$FTPM_STAGE/$UUID.ta" "$ASSETS/$UUID.ta"
    sudo install -m 0755 -- "$FTPM_STAGE/tee-supplicant" "$ASSETS/tee-supplicant"
    sudo install -m 0755 -- "$DEPLOY/jupiter2-ftpm-initramfs/prepare" "$ASSETS/prepare"
    sudo install -m 0755 -- "$DEPLOY/jupiter2-ftpm-initramfs/hook" \
        /etc/initramfs-tools/hooks/jupiter2-ftpm
)
```

## 3. カーネルモジュールのインストール

以下は同じ実機シェルで実行します。毎回新しい場所にbundleを展開します。
同じカーネルリリースのモジュールがすでにある場合は、旧ディレクトリを
`/lib/modules/` に別名で残します。新しいImageとモジュールは同じbundleから配置します。

```bash
BUNDLE_DIR=$(mktemp -d "$HOME/deploy/tmp/linux.XXXXXX")
BUNDLE="$BUNDLE_DIR/bundle"
(
    set -eu
    cd "$HOME/deploy/tmp"
    sha256sum -c bundle.tar.gz.sha256
    tar -xzf bundle.tar.gz -C "$BUNDLE_DIR"
    bash "$BUNDLE/tools/preflight.sh"
    KREL=$(cat "$BUNDLE/kernelrelease.txt")
    case "$KREL" in ''|.|..|*[!A-Za-z0-9._+-]*) exit 1;; esac
    test -s "$BUNDLE/modules/$KREL/extra/keystone-driver.ko"
    modules="/lib/modules/$KREL"
    stage=$(sudo mktemp -d /lib/modules/.jupiter2-install.XXXXXX)
    sudo cp -a -- "$BUNDLE/modules/$KREL" "$stage/new"
    if [[ -e "$modules" || -L "$modules" ]]; then
        saved_modules="$modules.backup-${stage##*.}"
        sudo mv -T -- "$modules" "$saved_modules"
        printf '旧モジュールの退避先 %s\n' "$saved_modules"
    fi
    if sudo mv -T -- "$stage/new" "$modules" && sudo depmod -a "$KREL"; then
        sudo rmdir -- "$stage"
    else
        printf '%s\n' 'モジュールの配置に失敗しました。再起動前に配置先と退避先を確認してください。' >&2
        exit 1
    fi
)
```

README第4.3節の試験で使うKeystoneサンプルも同じbundleから配置します。

```bash
(
    set -eu
    KREL=$(cat "${BUNDLE:?第3節でBUNDLEを設定してください}/kernelrelease.txt")
    case "$KREL" in ''|.|..|*[!A-Za-z0-9._+-]*) exit 1;; esac
    sudo install -d -- "/opt/keystone/$KREL"
    sudo install --backup=numbered -m 0755 -- \
        "$BUNDLE/apps/hello.ke" "$BUNDLE/apps/hello-native.ke" "/opt/keystone/$KREL/"
)
```

[README第4.3節「Keystone sampleを実行する」](../../README-ja.md#43-keystone-sampleを実行する)

## 4. initramfsの設定と起動ファイルの配置

実機で `findmnt -T /boot` と `lsblk -o PATH,PARTUUID,MOUNTPOINTS` を実行し、
`/boot` がU-Bootの `load` が参照する起動パーティションであることを確認します。
以下の `LINUX_DTB_DIR` はU-Bootの `dtb_dir` に合わせます。
例は `dtb_dir=spacemit/6.18.3-generic` の場合です。
`df -h /boot "$HOME/deploy"` で両方の空きを確認します。退避先は `/boot` と別の
ファイルシステムに置きます。稼働中のファイル更新なので、作業中は再起動しません。

以下のブロックは、置き換えるファイルごとに旧版を `$HOME/deploy/saved_boot/<作業ID>/`
へコピーし、`cmp` で照合してから更新します。`/boot` の空きに、旧ファイルを
置き換えて回収できるブロック数を加えて容量を判定します。新規配置の場合は空きだけで判定します。
同じ内容のファイルはスキップします。書き込みに失敗した場合は、照合済みの旧版の復元を試みます。
電源断に備え、退避先のパスを控えてください。

```bash
(
    set -euo pipefail
    BUNDLE="${BUNDLE:?第3節でBUNDLEを設定してください}"
    KREL=$(cat "$BUNDLE/kernelrelease.txt")
    case "$KREL" in ''|.|..|*[!A-Za-z0-9._+-]*) exit 1;; esac
    UUID=bc50d971-d4c9-42c4-82cb-343fb7f37896
    DEPLOY="$HOME/deploy"
    SAVE=$(mktemp -d "$DEPLOY/saved_boot/install.XXXXXX")
    printf '旧起動ファイルの退避先 %s\n' "$SAVE"
    [[ $(stat -c %d /boot) != "$(stat -c %d "$SAVE")" ]]
    workdir=$(mktemp -d "$DEPLOY/tmp/initrd.XXXXXX")
    trap 'sudo rm -f -- "$workdir/initrd"; rmdir -- "$workdir"' EXIT

    put_boot_file() {
        local source=$1 target=$2 mode=$3
        local old="" reclaim=0 available required unit status
        [[ -f "$source" && ! -L "$target" ]]
        if [[ -e "$target" ]]; then
            [[ -f "$target" ]]
            if sudo cmp -s -- "$source" "$target"; then
                printf '内容が一致 %s\n' "$target"
                return
            else
                status=$?
                [[ $status -eq 1 ]] || return "$status"
            fi
            old="$SAVE/${target##*/}"
            sudo cp -a -- "$target" "$old"
            sudo cmp -- "$target" "$old"
            if [[ $(stat -c %h -- "$target") -eq 1 ]]; then
                reclaim=$(( $(stat -c %b -- "$target") * 512 ))
            fi
        fi
        available=$(df -B1 --output=avail /boot | tail -n 1)
        unit=$(stat -f -c %S /boot)
        required=$(( ($(stat -c %s -- "$source") + unit - 1) / unit * unit + unit ))
        if (( available + reclaim < required )); then
            printf '/boot の空き容量不足 %s\n' "$target" >&2
            return 1
        fi
        sudo sync
        if sudo install -m "$mode" -- "$source" "$target" && sudo cmp -- "$source" "$target"; then
            return
        fi
        printf '配置失敗 %s\n' "$target" >&2
        if [[ -n "$old" ]]; then
            sudo cp --remove-destination -a -- "$old" "$target" &&
                sudo cmp -- "$old" "$target" ||
                printf '復元失敗。退避ファイル %s\n' "$old" >&2
        fi
        return 1
    }

    LINUX_DTB_DIR="${LINUX_DTB_DIR:-/boot/spacemit/6.18.3-generic}"
    LINUX_DTB=k3-pico-itx-keystone-optee.dtb
    test -s "$DEPLOY/tmp/$LINUX_DTB"
    test -d "$LINUX_DTB_DIR"
    sudo cmp -- "$BUNDLE/modules/$KREL/extra/keystone-driver.ko" \
        "/lib/modules/$KREL/extra/keystone-driver.ko"
    test -x /etc/initramfs-tools/hooks/jupiter2-ftpm
    modinfo -k "$KREL" tpm_ftpm_tee >/dev/null
    put_boot_file "$BUNDLE/linux/config" "/boot/config-$KREL-keystone" 0644
    put_boot_file "$BUNDLE/linux/config" "/boot/config-$KREL" 0644
    sudo mkinitramfs -o "$workdir/initrd" "$KREL"
    test -s "$workdir/initrd"
    listing=$(sudo lsinitramfs "$workdir/initrd")
    grep -Fx 'jupiter2-ftpm-prepare' <<< "$listing"
    grep -Fx 'jupiter2-ftpm/tee-supplicant' <<< "$listing"
    grep -Fx "jupiter2-ftpm/$UUID.ta" <<< "$listing"
    grep -E '/tpm_ftpm_tee[.]ko([.](gz|xz|zst))?$' <<< "$listing"
    put_boot_file "$BUNDLE/linux/Image" "/boot/Image-$KREL-keystone" 0644
    put_boot_file "$workdir/initrd" "/boot/initrd.img-$KREL-ftpm-ima" 0600
    put_boot_file "$DEPLOY/tmp/$LINUX_DTB" "$LINUX_DTB_DIR/$LINUX_DTB" 0644
    sudo sync
)
```

### env_k3.txtを更新する場合

更新候補がある場合だけ、実機の `$HOME/deploy/tmp/env_k3.txt` に置いて実行します。
現行ファイルと内容が同じなら何も更新しません。異なる場合は、現行ファイルがあり
`/boot/env_k3.txt.org` がまだなければ、現行ファイルを `.org` にコピーして照合します。
既存の `.org` は保持します。また、上書きの直前の版を作業ごとの退避先に保存します。

```bash
(
    set -eu
    candidate="$HOME/deploy/tmp/env_k3.txt"
    current=/boot/env_k3.txt
    original=/boot/env_k3.txt.org
    test -s "$candidate"
    [[ ! -L "$current" ]]
    if sudo test -e "$current"; then
        sudo test -f "$current"
        if sudo cmp -s -- "$candidate" "$current"; then
            printf '%s\n' 'env_k3.txt の内容は同じです。'
            exit 0
        else
            status=$?
            [[ $status -eq 1 ]] || exit "$status"
        fi
        saved_env=$(mktemp -d "$HOME/deploy/saved_boot/env.XXXXXX")
        sudo cp -a -- "$current" "$saved_env/"
        sudo cmp -- "$current" "$saved_env/env_k3.txt"
        if [[ ! -e "$original" && ! -L "$original" ]]; then
            sudo cp -a -- "$current" "$original"
            sudo cmp -- "$current" "$original"
        fi
    fi
    staged=$(sudo mktemp /boot/.env_k3.XXXXXX)
    trap 'sudo rm -f -- "$staged"' EXIT
    sudo install -m 0644 -- "$candidate" "$staged"
    sudo cmp -- "$candidate" "$staged"
    sudo mv -T -- "$staged" "$current"
    sudo sync
)
```

USB RAM起動後、SHA-256バンクのPCR 0・1・8・9とIMAのPCR 10を確認します。
[USB RAM起動手順](jupiter2-ram-boot-guide.md#coexistence-linux-boot)

```bash
sudo tpm2_pcrread -T device:/dev/tpmrm0 sha256:0,1,8,9,10
```
