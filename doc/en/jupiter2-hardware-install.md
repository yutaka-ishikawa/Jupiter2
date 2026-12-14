**English** | [日本語](../ja/jupiter2-hardware-install.md)

<a id="jupiter2-実機へのインストール"></a>

# Install on a Jupiter2 board

Use this guide to deploy Keystone, OP-TEE, fTPM, and Linux IMA for a USB RAM
boot. Run section 1 on the build PC and the remaining sections in Bash on the
Jupiter2 board. Continue after each command block succeeds. If an update
stops midway, finish deployment or restore the old files before rebooting.

<a id="1-開発pcから実機へのパッケージコピー"></a>

## 1. Copy the packages to the board

Run these commands from the repository root. The files go to
`$HOME/deploy/tmp/` and the hook sources to `$HOME/deploy/jupiter2-ftpm-initramfs/`
under the login user's home directory on the board. Set `OUT_NOR_BUNDLE` to
the Linux bundle output directory from README section 3.8.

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

Use the FSBL and FIT from the same build for USB transfer. Install the Linux
DTB in section 4. [Build outputs](../../README.md#39-実機用イメージのまとめ)

<a id="2-ftpmのインストール"></a>

## 2. Install fTPM

Extract `jupiter2-ftpm.tar` built with Measured Boot enabled. Install the
fTPM TA, `tee-supplicant`, the early startup script, and the initramfs hook.
Section 4 incorporates these files into the initrd.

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

<a id="3-カーネルモジュールのインストール"></a>

## 3. Install the kernel modules

Run the commands in the same shell on the board. Each invocation extracts
the bundle to a fresh directory. If modules for the same kernel release
already exist, the old directory is kept under a distinct name in
`/lib/modules/`. Install the Image and modules from the same bundle.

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

Install the Keystone samples from the same bundle for the test in README
section 4.3.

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

[README section 4.3: Run the Keystone samples](../../README.md#43-keystone-sampleを実行する)

<a id="4-initramfsの設定と起動ファイルの配置"></a>

## 4. Configure initramfs and install the boot files

Use `findmnt -T /boot` and `lsblk -o PATH,PARTUUID,MOUNTPOINTS` on the board
to verify that `/boot` is the boot partition used by U-Boot's `load` commands.
Set `LINUX_DTB_DIR` to match U-Boot's `dtb_dir`. The example uses
`dtb_dir=spacemit/6.18.3-generic`.

Run `df -h /boot "$HOME/deploy"` to check free space on both filesystems.
Store the backups on a filesystem separate from `/boot`. Keep the board
running until the boot files have been updated.

For each replacement, the script copies the old file to
`$HOME/deploy/saved_boot/<run-id>/` and verifies the copy with `cmp` before
writing. The space check includes any blocks that can be reclaimed by
replacing the old file. New files use the available space alone. The script
skips identical files and attempts to restore the verified backup if
writing fails. Record the backup path in case power is lost during the update.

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

<a id="env_k3txtを更新する場合"></a>

### Update env_k3.txt when needed

Place the candidate at `$HOME/deploy/tmp/env_k3.txt` on the board before
running the block. If it matches the active file, the script skips the
update. If the active file exists and differs, the script backs it up
under the per-run backup directory. It also creates and verifies
`/boot/env_k3.txt.org` when that file does not already exist.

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

After USB RAM boot, check SHA-256 PCRs 0, 1, 8, and 9 for Measured Boot
and PCR 10 for IMA. [USB RAM boot guide](jupiter2-ram-boot-guide.md#coexistence-linux-boot)

```bash
sudo tpm2_pcrread -T device:/dev/tpmrm0 sha256:0,1,8,9,10
```
