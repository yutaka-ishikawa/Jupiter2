**English** | [日本語](../ja/milkv-jupiter2-stack-install.md)

<a id="milk-v-jupiter2実機へのkeystoneop-teeスタック導入手順"></a>

# Keystone and OP-TEE stack installation instructions for Milk-V Jupiter2 real machine

SpacemiT K3 Mirk-V Jupiter2 Pico-ITX transfers the results created on the development PC to the actual machine,
Place the Linux module app and check the startup. First, back up the startup settings in use.
Use dedicated instructions for writing and restoration of OpenSBI.
[Real-machine configuration and conformity](../../hardware/jupiter2/jupiter2-hardware-compatibility.md)

<a id="1-導入範囲と順序"></a>

## 1. Range and Order

| RECRUIT | Use of Result | Start with real machine |
| --- | --- | --- |
| Keystone | Normal bundle for NOR. Keystone version to test with USB `FSBL.bin` FIT for integration | OpenSBI sections are updated when RAM is launched and permanently introduced. |
| Keystone and OP-TEE are included | Same build `FSBL.bin`,Core-integrating FIT,DTB for Linux. Linux driver app uses normal bundle | Test the bundled FIT with USB RAM |
| OP-TEE | OP-TEE alone `FSBL.bin`, Integrated FIT, DTB for Linux and TA | USB RAM is launched. To use existing Linux, check TEE and MPXY support. |

If you want to update Linux, you can check it in the following order:

1. Unlock the original Linux and startup settings and place new Linux from bundle. Check the launch with DTB for new Linux and compatible initrd and Linux, as it is the existing OpenSBI. At this stage, the Keystone driver is not loaded.
2. Use the same Linux Image to start with the FIT with the target OpenSBI/SM or OP-TEE. Select the DTB for Linux for the firmware to use and test Keystone/OP-TEE according to the configuration.

[Placement and initrd generation](#6-新linuxとアプリを追加配置する) · [Introduction of boot image](#8-ブートイメージの導入) · [Linux](#9-実機での基本確認)

<a id="2-書き込み前の停止条件"></a>

## 2. Stop condition before writing

Real machine model number, FW version, FSBL reads OpenSBI media, Linux bootfs and rootfs in use
Consolidate with UART log and collection record. In NOR update, the actual machine `opensbi` Compare the capacity and final ITB of the compartment.
Check the source firmware, original startup settings, recovery route and work.
[Real-time machine collection record](../../hardware/jupiter2/README.md) · [Identify startup media and backup OpenSBI compartments](milkv-jupiter2-opensbi-replacement.md#capture-opensbi-partition)

Pico-ITX 16-frames included configurations are confirmed on PC with development of FIT for real aircraft and DTB for Linux.
In real machine, check the firmware and Linux reach stage with UART, and PMP and perience equipment
Inspection is subject to the actual machine inspection item of the bundled configuration.
[16-frames included inspection items](jupiter2-coexistence-16-pmp-plan.md#2-検証項目と合格条件)

<a id="3-開発ホストで候補をビルドする"></a>

## 3. Build candidates on the development host

Build Linux and OpenSBI on the development PC and create a bundle that fits the startup method.
Normally, the result of bundle is `$OUT_NOR_BUNDLE/bundle.tar.gz`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`$OUT_NOR_BUNDLE/bundle.tar.gz.sha256`。
[Linux Kernel Build](jupiter2-build-install-test.md#linux-kernel-build) ·
[Create bundle for NOR introduction](jupiter2-build-install-test.md#nor-bundle)

In the USB RAM startup, the FSBL and FIT are generated in the first chapter of the actual machine build procedure.
If you have OP-TEE, you can also make DTB for Linux corresponding to the same FIT in Section 1.5.
[Create an image for RAM startup](jupiter2-build-install-test.md#ram-boot-images)

If you use fTPM, after building the actual Linux, you can use the target Core TA development kit.
signed fTPM TA and sampling 64 edition `tee-supplicant` ,`jupiter2-ftpm.tar` Transfer to the actual machine.
[Build and transfer fTPM for real machine](jupiter2-build-install-test.md#hardware-ftpm-build)

<a id="4-容量確認とインストールイメージ作成"></a>
<a id="4-bundleの転送と事前検査"></a>

## 4. Transfer and Pre-Inspection of bundle

Create a normal bundle with Linux Image, Keystone driver app on your development PC.
Linux distribution bundle used for USB RAM startup `--linux-only` Create. If you want to bundle FIT for NOR
Specify the space of the target actual machine.
[3.8 of the sect of the sect of the sect of the sect of the sect of the sect of the sect of the sect of the sect of the sect of the sect of the sect of the sect of the sect of the sect of the sect of the sect of the sect of the sect of the sect of the s of the sect of the s.](../../README.md#38-usb-ram起動で使うlinux配布bundleを作る) ·
[Chapter 2 of the actual machine build procedure](jupiter2-build-install-test.md#nor-bundle)
The source is the development PC `$OUT_NOR_BUNDLE/bundle.tar.gz` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `$OUT_NOR_BUNDLE/bundle.tar.gz.sha256`。
USB RAM `ram-boot-bundle.tar.gz` is used for transfer of FSBL and FIT integrated.
Copy 2 files of bundle to the actual machine.
The following is the actual machine `$HOME/tmp` Example of copying to. Expanded `bundle/` If you have
transfer to another directory,`TRANSFER_DIR` to the path.

```bash
TRANSFER_DIR="$HOME/tmp"
(
    cd "$TRANSFER_DIR" || exit
    sha256sum -c bundle.tar.gz.sha256 || exit
    if [[ -e bundle || -L bundle ]]; then
        printf '展開先が既に存在します %s/bundle\n' "$PWD" >&2
        exit 1
    fi
    tar -xzf bundle.tar.gz
) && BUNDLE="$TRANSFER_DIR/bundle"
```

Normally in bundle, it is in the directory you deployed `kernelrelease.txt`. .
Perform read-only pre-examination on real-machine Linux.

```bash
bash "${BUNDLE:?展開したbundleのパスを設定してください}/tools/preflight.sh"
```

This command is included `SHA256SUMS` verifying the actual machine `opensbi` FIT for NOR partitions
check if you have the commands you need,`/boot`...`/lib/modules`...`/opt` Displays the free space.
In-apply startup medium `/boot` The response is confirmed in Chapter 5. If there is a capacity exceeding or collation error, it will not be moved to the placement.

Packages for actual machine side include Bianbu and other real machine OS.
Python 3.11 or higher, use Bash, coreutils, kmod, and tar and gzip for deployment.
If you want to make initrd in Bianbu `initramfs-tools` Also available. When writing NOR
`mtd-utils` Refer to the writing procedure for the introduction.
[NOR Write Procedures for Real Machine](milkv-jupiter2-opensbi-replacement.md#keystone配布用bundleからspi-norを更新する)

| Files to use for confirmation | RECRUIT |
| --- | --- |
| `kernelrelease.txt` | Release of the included Image and Module |
| `firmware/fw_dynamic.itb`、`capacity.json` | FIT and capacity inspection record for NOR FIT |
| `SHA256SUMS` | Post-development file sorting |
| `source-commit.txt`、`source-local.patch`、`source-untracked.txt` | Commits at creation, differences in tracked files, paths of untracked files |
| `tools/`、`docs/` | Practical scripts and instructions |

`--firmware-only` FIT is used for distribution. Image module for Linux configuration
Prepare a normal bundle containing the app. DTB for Linux is placed separately.
[Procedures to Packaging FIT Only](jupiter2-build-install-test.md#nor-firmware-only)

<a id="5-実機の現状記録とバックアップ"></a>

## 5. Real-time recording and backup

Follow the pre-introduction process `INFO_DIR` set on the board side. UART is the voltage and
Check the terminal and record it from the power supply power supply without 115200/8N1 flow control.
[Real-Time Information Collection](../../README.md#22-導入前の実機情報を採取) · [UART Connect](milkv-jupiter2-uart.md)

`findmnt -T /boot` Compare the collection record and check that U-Boot is mounted.
Remain the original Image, initrd, DTB, module and startup settings for recovery. If you use G-flu or ext-flute,
Save the current entry and actual configuration file.
Record and backup of OpenSBI compartments on NOR and GPT is done in the boot image procedure.
[OpenSBI partition backup](milkv-jupiter2-opensbi-replacement.md#capture-opensbi-partition)

<a id="linux起動設定の復旧用バックアップ"></a>

### Backup for Linux startup settings

`env_k3.txt` In the configuration to use Linux,`/boot/env_k3.txt.<日付>`,
Copy to recovery directory.`ROLLBACK` is used when recovery.

```bash
ROLLBACK="${INFO_DIR:?採取先のINFO_DIRを設定してください}/jupiter2-rollback-$(date +%Y%m%d-%H%M%S)"
(
    set -eu
    mkdir -m 700 "$ROLLBACK"
    uname -r > "$ROLLBACK/original-kernel-release.txt"
    findmnt -T /boot > "$ROLLBACK/boot-mount.txt"
    lsblk -o NAME,PATH,FSTYPE,UUID,PARTUUID,PARTLABEL,MOUNTPOINTS > "$ROLLBACK/storage.txt"

    ENV_BACKUP="/boot/env_k3.txt.$(date +%Y%m%d-%H%M%S)"
    sudo test ! -e "$ENV_BACKUP"
    sudo test ! -L "$ENV_BACKUP"
    sudo cp -a -- /boot/env_k3.txt "$ENV_BACKUP"
    sudo cmp -- /boot/env_k3.txt "$ENV_BACKUP"
    sudo cp -a -- "$ENV_BACKUP" "$ROLLBACK/env_k3.txt"
    cd "$ROLLBACK"
    sudo sha256sum env_k3.txt > env_k3.txt.sha256
)
```

Save the copy of the collection record and recovery directory to your PC.

<a id="6-新linuxとアプリを追加配置する"></a>

## 6. Add new Linux and apps

<a id="通常bundleを一括配置する"></a>

### Configure bundles in bulk

After you have backed up Chapter 5, run on Linux.
`findmnt -T /boot` matches the targeted bootfs.
In the first test, use another release Image and module that can leave old Linux modules.

```bash
BUNDLE="${BUNDLE:-$HOME/tmp/bundle}"
cat "$BUNDLE/kernelrelease.txt"
findmnt -T /boot
```

Check the destination and bootfs and execute the bunch arrangement.

```bash
sudo bash "$BUNDLE/tools/install-linux.sh"
```

| Files in bundle | Placement destination of real machine |
| --- | --- |
| `linux/Image` | `/boot/Image-<release>-keystone` |
| `linux/config` | `/boot/config-<release>-keystone` |
| `modules/<release>/`(including Keystone drivers) | `/lib/modules/<release>/` |
| `apps/hello.ke`、`apps/hello-native.ke` | `/opt/keystone/<release>/` |

`<release>`:`kernelrelease.txt`. The script is used for each file.
Check overwrite and backup storage, get all the answers and place them.
Default overwrite is rejected, and the default backup is saved. The module is released,
Update the app in the directory for the existing app by file.
The old version of the destination is next to each location `*.backup-*` as shown.

Configure and `depmod` After the success of the file, delete the recess file selected if not saved.
If the script fails on the way, try to restore the old file and the new file that has been placed.
Check the destination displayed when the restore error occurs.
After bunch placement, specify initrd and DTB for Linux, and specify the start destination in Chapter 7.

<a id="新kernel用initrdを生成する"></a>

### Create initrd for new kernel

IMA+fTPM[Initrd generation for early registration](jupiter2-ftpm-ima-bianbu.md#build-ftpm-ima-initrd)
Go to the following steps when you normally generate initrd.

Once the bulk arrangement is successful, make a new release initrd on the Linux of Bianbu.
`update-initramfs -k` to pass `kernelrelease.txt` RECRUIT
Example `Image-6.18.3-keystone` Supported releases `6.18.3`。

```bash
(
    set -eu
    BUNDLE="${BUNDLE:-$HOME/tmp/bundle}"
    KREL=$(cat "$BUNDLE/kernelrelease.txt")
    case "$KREL" in ''|.|..|*[!A-Za-z0-9._+-]*) exit 1;; esac
    cmp -- "$BUNDLE/linux/Image" "/boot/Image-$KREL-keystone"
    cmp -- "$BUNDLE/modules/$KREL/extra/keystone-driver.ko" \
      "/lib/modules/$KREL/extra/keystone-driver.ko"
    CONFIG="/boot/config-$KREL"
    if [[ -e "$CONFIG" || -L "$CONFIG" ]]; then
        cmp -- "$BUNDLE/linux/config" "$CONFIG"
    else
        sudo install -m 0644 -- "$BUNDLE/linux/config" "$CONFIG"
    fi

    INITRD="/boot/initrd.img-$KREL"
    INITRD_MODE=-c
    if [[ -e "$INITRD" ]]; then
        INITRD_MODE=-u
    fi
    if sudo update-initramfs "$INITRD_MODE" -k "$KREL"; then
        if [[ ! -s "$INITRD" ]]; then
            printf 'initrdの生成・更新に失敗しました。出力が存在しないか空です %s\n' "$INITRD" >&2
            exit 1
        fi
        printf 'initrdの生成・更新に成功しました（終了コード 0） %s\n' "$INITRD"
    else
        status=$?
        printf 'initrdの生成・更新に失敗しました（終了コード %s） %s\n' "$status" "$INITRD" >&2
        exit "$status"
    fi
)
```

`/boot/config-<release>` is the standard name referenced by initramfs-tools.
If the contents are different, check bundle and installed Image, Module, config.
After the successful generation, the driver of the storage and file system required for the actual machine rootfs
Make sure that the image or initrd are included.

<a id="linux用dtbを配置する"></a>

### Place DTB for Linux

Keystone only tested for real machines `k3-pico-itx-keystone.dtb`..
Select DTB that fits the firmware in the first stage of launching new Linux with existing OpenSBI.
Create the DTB for Linux on the actual device on the development PC with an alias.
`BASE_LINUX_DTB` set the path of the pre-retained input DTB.

```bash
python3 scripts/prepare-jupiter2-keystone-linux-dtb.py \
  --input "${BASE_LINUX_DTB:?対象実機のLinux用DTBを指定してください}" \
  --output "$PWD/k3-pico-itx-keystone.dtb"
```

Transfer the generated DTB to the actual machine and use U-Boot `dtb_dir` Contact Us
`/boot/` Place the DTB file to the directory under the distribution.

OP-TEE FIT uses DTB for Linux generated from the same FIT build.
The following is the 1.5th section `$OUT_RAM_BOOT/release/images/k3-pico-itx-keystone-optee.dtb`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
Real Machine `$HOME/tmp` Example of the case where the transfer is already made.`DTB_DIR` is used to the directory used to start the actual machine.
Place the DTB to be used to hold the original startup.
[OP-TEE FIT and DTB for Linux](jupiter2-build-install-test.md#optee-fit-build)

```bash
DTB_SRC="$HOME/tmp/k3-pico-itx-keystone-optee.dtb"
DTB_DIR=/boot/spacemit/6.18.3-generic
sudo install --backup=numbered -m 0644 -- "$DTB_SRC" "$DTB_DIR/"
```

When the file is launched, it is read by explicitly using U-Boot.`fdt print /firmware/optee` Check.
[U-Boot start procedure of the included configuration](jupiter2-ram-boot-guide.md#5-linuxを一時起動するuartでコマンドを直接入力)

<a id="op-teeのlinux側ファイルを追加配置する"></a>

### Add OP-TEE Linux-side files

Created on the PC `jupiter2-ftpm.tar` copy to the home directory of the actual machine.
Existing TA or `tee-supplicant` Save the service settings and check the actual TA search destination and execution path.
[Build and transfer fTPM for real machine](jupiter2-build-install-test.md#hardware-ftpm-build)

Linux `$HOME/jupiter2-ftpm.tar` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , **`$HOME/jupiter2-optee/ftpm`** ...
This destination is[Create initramfs for early registration of Bianbu](jupiter2-ftpm-ima-bianbu.md#2-bianbuのinitramfsに早期起動処理を追加する)But use it.

```bash
(
    set -eu
    FTPM_UUID=bc50d971-d4c9-42c4-82cb-343fb7f37896
    FTPM_STAGE="$HOME/jupiter2-optee/ftpm"
    mkdir -p -- "$FTPM_STAGE"
    tar -xf "$HOME/jupiter2-ftpm.tar" -C "$FTPM_STAGE" -- "$FTPM_UUID.ta" tee-supplicant
    test -s "$FTPM_STAGE/$FTPM_UUID.ta"
    test -s "$FTPM_STAGE/tee-supplicant"
)
```

If you want to start fTPM after login and check the basic operation, place the expanded two files as follows:
The directory to be placed is `mkdir -p` で. Some Rs coreutils `install -D` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
To replace the symbolic link in the parent directory to the real directory, place and
Create a directory with another command.
[uutils](https://github.com/uutils/coreutils/issues/11469) · [KSB-101](keystone-bug-report.md#ksb-101)

```bash
(
    set -eu
    FTPM_UUID=bc50d971-d4c9-42c4-82cb-343fb7f37896
    FTPM_STAGE="$HOME/jupiter2-optee/ftpm"
    test -s "$FTPM_STAGE/$FTPM_UUID.ta"
    test -s "$FTPM_STAGE/tee-supplicant"
    sudo mkdir -p -- /lib/optee_armtz /usr/local/sbin
    sudo install --backup=numbered -m 0644 -- \
      "$FTPM_STAGE/$FTPM_UUID.ta" "/lib/optee_armtz/$FTPM_UUID.ta"
    sudo install --backup=numbered -m 0755 -- \
      "$FTPM_STAGE/tee-supplicant" /usr/local/sbin/jupiter2-tee-supplicant
)
```

OP-TEE FIT is launched, and the existing service of the actual OS, or the other terminal
`sudo /usr/local/sbin/jupiter2-tee-supplicant`..
[OP-TEE and TA](#op-teeの試験)

<a id="install-kernel-modules-only"></a>
<a id="カーネルモジュールのみをインストールする"></a>

### Install only kernel modules

Run on Linux. The destination is `$HOME/tmp/bundle` If you are different from
Real path `BUNDLE` set. New configuration of a module
Perform the corresponding person of the addition and update of the Keystone driver alone.
`findmnt -T /boot` aligned with the record of Chapter 5 and use the target bootfs.

<a id="モジュール一式の新規配置更新"></a>

#### Newly deployed and updated module

Supports Linux Image of the same build as bundle
Newly placed a module. If the confirmation fails, it will not be placed in the subsequent position.
Existing `/lib/modules/<release>/` If you have any overwrite, check it.
If you have approved overwrite, check whether the old directory remains as a backup.
Save default. Even if it is not saved, the old set will be temporarily removed until the change and initrd generation and update succeed.
Use the same build module as the target image.
[Initrd generation procedure for new kernel](#新kernel用initrdを生成する)See
RECRUIT `/boot` mount the same build `/boot/config-<release>` Prepare.
Script `depmod` generate and update initrd. Since the module before replacement remains initrd,
A new U-Boot script has succeeded `initrd.img-<release>` Start using

```bash
(
    set -eu
    BUNDLE="${BUNDLE:-$HOME/tmp/bundle}"
    KREL=$(cat "$BUNDLE/kernelrelease.txt")
    case "$KREL" in ''|.|..|*[!A-Za-z0-9._+-]*) exit 1;; esac
    cmp -- "$BUNDLE/linux/Image" "/boot/Image-$KREL-keystone" || {
        status=$?
        printf 'エラー: bundleと起動用Imageの照合に失敗しました（cmp終了コード %s）。\n' "$status" >&2
        printf '起動用Imageと同じビルドのbundleを指定してください。モジュール交換とinitrd更新を中止します。\n' >&2
        exit "$status"
    }
    bash "$BUNDLE/tools/verify.sh"
    SRC="$BUNDLE/modules/$KREL"
    DEST="/lib/modules/$KREL"
    test -d "$SRC"
    test -s "/boot/config-$KREL"
    command -v update-initramfs >/dev/null
    BACKUP=
    KEEP_BACKUP=yes
    if [[ -e "$DEST" || -L "$DEST" ]]; then
        read -r -p "$DEST を上書きしますか？ [y/N] " answer || exit 1
        case "$answer" in y|Y) ;; *) exit 1;; esac
        read -r -p '旧モジュールのバックアップを残しますか？ [Y/n] ' answer || exit 1
        case "$answer" in
            ''|y|Y) ;;
            n|N) KEEP_BACKUP=no ;;
            *) exit 1 ;;
        esac
        BACKUP="$DEST.backup-$(date +%Y%m%d-%H%M%S)"
        test ! -e "$BACKUP"
        test ! -L "$BACKUP"
    fi

    STAGE=$(sudo mktemp -d "/lib/modules/.$KREL.install.XXXXXX")
    sudo cp -a -- "$SRC" "$STAGE/modules"
    if [[ -n "$BACKUP" ]]; then
        sudo mv -T -- "$DEST" "$BACKUP"
        printf '旧モジュールの退避先 %s\n' "$BACKUP"
    fi
    if ! sudo mv -T -- "$STAGE/modules" "$DEST"; then
        if [[ -n "$BACKUP" ]]; then
            sudo mv -T -- "$BACKUP" "$DEST"
        fi
        exit 1
    fi
    sudo rmdir -- "$STAGE"
    sudo depmod -a "$KREL"
    INITRD="/boot/initrd.img-$KREL"
    if [[ -e "$INITRD" ]]; then
        INITRD_MODE=-u
    else
        INITRD_MODE=-c
    fi
    if sudo update-initramfs "$INITRD_MODE" -k "$KREL"; then
        if [[ ! -s "$INITRD" ]]; then
            printf 'initrdの生成・更新に失敗しました。出力が存在しないか空です: %s\n' "$INITRD" >&2
            exit 1
        fi
        printf 'initrdの生成・更新に成功しました（終了コード 0）: %s\n' "$INITRD"
    else
        status=$?
        printf 'initrdの生成・更新に失敗しました（終了コード %s）: %s\n' "$status" "$INITRD" >&2
        exit "$status"
    fi
    if [[ -n "$BACKUP" && "$KEEP_BACKUP" == no ]]; then
        sudo rm -rf -- "$BACKUP"
        printf '一時退避した旧モジュールを削除しました: %s\n' "$BACKUP"
    fi
)
```

<a id="keystoneドライバ単体の追加更新"></a>

#### Keystone Drivers

Image is running
bundle `linux/Image` U-Boot launch record and Image match to be the same build
check and execute. The following is `/boot/Image-<release>-keystone` Example when starting.
END ENclave and Keystone apps running before updating. If loaded, the driver will be
Remove and update the old files. `keystone-driver.ko.~1~` Save with a serial number, etc.
config of the target target user initrd and the standard name,`depmod` update initrd after.
If you make initrd for the first time, use the above generation procedure.
If Image is also changed, the corresponding new image and module set are arranged as a separate release.

```bash
(
    set -eu
    BUNDLE="${BUNDLE:-$HOME/tmp/bundle}"
    bash "$BUNDLE/tools/verify.sh"
    KREL=$(cat "$BUNDLE/kernelrelease.txt")
    case "$KREL" in ''|.|..|*[!A-Za-z0-9._+-]*) exit 1;; esac
    test "$(uname -r)" = "$KREL"
    cmp "$BUNDLE/linux/Image" "/boot/Image-$KREL-keystone"
    test -d "/lib/modules/$KREL"
    cmp -- "$BUNDLE/linux/config" "/boot/config-$KREL"
    INITRD="/boot/initrd.img-$KREL"
    test -s "$INITRD"
    command -v update-initramfs >/dev/null
    SRC="$BUNDLE/modules/$KREL/extra/keystone-driver.ko"
    DEST="/lib/modules/$KREL/extra/keystone-driver.ko"
    test -s "$SRC"
    test ! -L "$DEST"
    if [[ -e "$DEST" ]]; then
        test -f "$DEST"
    fi
    if [[ -d /sys/module/keystone_driver ]]; then
        sudo modprobe -r keystone_driver
    fi
    sudo mkdir -p -- "/lib/modules/$KREL/extra"
    sudo install --backup=numbered -m 0644 -- "$SRC" "$DEST"
    sudo depmod -a "$KREL"
    if sudo update-initramfs -u -k "$KREL"; then
        if [[ ! -s "$INITRD" ]]; then
            printf 'initrdの更新に失敗しました。出力が存在しないか空です %s\n' "$INITRD" >&2
            exit 1
        fi
        printf 'initrdの更新に成功しました（終了コード 0） %s\n' "$INITRD"
    else
        status=$?
        printf 'initrdの更新に失敗しました（終了コード %s） %s\n' "$status" "$INITRD" >&2
        exit "$status"
    fi
    sudo modprobe keystone_driver
    test -c /dev/keystone_enclave
)
```

If initrd has failed to update, check the exit code and the destination of the old driver.
Use the target target target target target to properly update initrd and then to start next time.

<a id="toolsappsを個別に配置する"></a>

### Configure tools and apps individually

Use the usual bundle that has been transferred and expanded on Linux. Substitute the path to the actual deployment,
After that, execute the necessary items.

**apps**。`hello.ke` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `hello-native.ke` release. Run is supported
Run after running with the Linux, Keystone driver, SM. If you want to reposition the same release,
Save the old app with a serial number and update it.

```bash
(
    set -eu
    BUNDLE="${BUNDLE:-$HOME/tmp/bundle}"
    bash "$BUNDLE/tools/verify.sh"
    KREL=$(cat "$BUNDLE/kernelrelease.txt")
    case "$KREL" in ''|.|..|*[!A-Za-z0-9._+-]*) exit 1;; esac
    DEST="/opt/keystone/$KREL"
    test -s "$BUNDLE/apps/hello.ke"
    test -s "$BUNDLE/apps/hello-native.ke"
    test ! -L "$DEST"
    sudo install -d -- "$DEST"
    sudo install --backup=numbered -m 0755 -- \
      "$BUNDLE/apps/hello.ke" "$BUNDLE/apps/hello-native.ke" "$DEST/"
)
```

**tools**。`check-capacity.py` can be placed alone. When running on the board
Read the NOR partition for OpenSBI.

```bash
(
    set -eu
    BUNDLE="${BUNDLE:-$HOME/tmp/bundle}"
    bash "$BUNDLE/tools/verify.sh"
    sudo install -m 0755 -- "$BUNDLE/tools/check-capacity.py" /usr/local/bin/jupiter2-check-capacity
    python3 /usr/local/bin/jupiter2-check-capacity --json
)
```

`verify.sh`、`preflight.sh`、`install-linux.sh`、`run-hello.sh` :
use the own parent directory as bundle. If you use only these tools,
Keep the deployed bundle as it is, Linux files and apps in the real system area
call the necessary tools without being placed. For example, reconfirmation of integrity is
`bash "$BUNDLE/tools/verify.sh"` . .

<a id="実機linux上でkeystoneとop-teeをテストする"></a>

### Test Keystone and OP-TEE on Linux

Steps to start Chapter 7 - 8 and use the firmware to be tested and corresponding to Image, initrd, and DTB
Start Linux and run it.

<a id="keystoneの試験"></a>

#### Keystone Testing

Run on Linux, which is launched with Keystone SM. The script is running and
aligned with bundle to load the driver `hello.ke`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`hello-native.ke` executes in order.

```bash
BUNDLE="${BUNDLE:-$HOME/tmp/bundle}"
sudo bash "$BUNDLE/tools/run-hello.sh"
```

Please check that Linux will respond even after the test.
The test on the mixed CPU is performed with X100/A100 after confirming the compatibility of Linux CPU number and hart ID.
[Keystone App](jupiter2-keystone-app-test.md#6-ドライバーとhello二種を試験する実機linux)

<a id="op-teeの試験"></a>

#### OP-TEE Test

Linux build settings `CONFIG_TEE`、`CONFIG_OPTEE`、`CONFIG_RISCV_SBI_MPXY_MBOX` Check.
In Linux, the initialization log of the OP-TEE driver, the DTB node for Linux compatible with MPXY,
Check TEE devices.

```bash
test -d /sys/firmware/devicetree/base/firmware/optee
sudo dmesg | grep -Ei 'op.?tee|mpxy'
ls -l /dev/tee[0-9]* /dev/teepriv[0-9]*
```

`optee: initialized driver` and usually `/dev/tee0`...`/dev/teepriv0` '''
The device number changes depending on the configuration. Once you have confirmed the driver initialization, you can check the call to TA.
[Pico-ITX](jupiter2-coexistence-16-pmp-plan.md#pico-itx-linux-pass)

<a id="pico-itx-optee-ta-smoke"></a>
<a id="現在のfitで内蔵のdeviceptaを確認する"></a>

##### Check the device.pta built-in with current FIT

Pico-ITX `device.pta` I checked the session with UART until the session is closed.
Check the results of device enumeration on the same startup real-machine Linux. By default, the RTC PTA UUID
`f389f8c8-845f-496c-8bbe-d64bd24c92fd` ... `optee-ta-…` . . .
[UART](../evidence/jupiter2-coexistence-16-pmp/2026-11-28-pico-itx-linux-boot-pass-uart.txt) ·
[Linux OP-TEE device enumeration](../../linux-k3/drivers/tee/optee/device.c)

```bash
ls -l /dev/tee[0-9]* /dev/teepriv[0-9]*
ls -l /sys/bus/tee/devices/
```

If you call from a user space,**PC**Run the following command in the root of the Jupiter2 repository:
Create a static64 client for Linux and integrate it into Core `device.pta` Read-only
`PTA_CMD_GET_DEVICES` FIT, Linux, and DTB are available as it is.`tee-supplicant` s
No signed external TAs are required.
[device.pta source](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/pta/device.c)

```bash
(
    set -eu
    CROSS="${CROSS_COMPILE:-riscv64-linux-gnu-}"
    OPTEE_SRC="${OPTEE_SRC:-$PWD/.build-k3/optee-hardware/optee_os}"
    TEST_OUT="$PWD/.build-k3/optee-hardware/pta-smoke"
    CLIENT="$TEST_OUT/optee_client"
    CLIENT_REV=9f4414f62dfc5692fd39f760515ce2d344d07b6d

    test -s "$OPTEE_SRC/lib/libutee/include/pta_device.h"
    mkdir -p "$TEST_OUT"
    if [[ ! -e "$CLIENT" ]]; then
        git clone https://github.com/OP-TEE/optee_client.git "$CLIENT"
        git -C "$CLIENT" checkout --detach "$CLIENT_REV"
    fi
    test "$(git -C "$CLIENT" rev-parse HEAD)" = "$CLIENT_REV"
    make -C "$CLIENT" O="$TEST_OUT/client" CROSS_COMPILE="$CROSS" build-libteec

    cat > "$TEST_OUT/device-pta-smoke.c" <<'EOF'
#include <stdio.h>
#include <pta_device.h>
#include <tee_client_api.h>

int main(void)
{
    const TEEC_UUID uuid = PTA_DEVICE_UUID;
    unsigned char devices[1024];
    TEEC_Context context;
    TEEC_Session session;
    TEEC_Operation operation = { 0 };
    uint32_t origin = 0;
    TEEC_Result rc;
    size_t bytes;

    rc = TEEC_InitializeContext("optee-tz", &context);
    if (rc != TEEC_SUCCESS) {
	fprintf(stderr, "TEEC_InitializeContext: %#x\n", rc);
	return 1;
    }

    rc = TEEC_OpenSession(&context, &session, &uuid, TEEC_LOGIN_PUBLIC,
                          NULL, NULL, &origin);
    if (rc != TEEC_SUCCESS) {
	fprintf(stderr, "TEEC_OpenSession: %#x origin=%u\n", rc, origin);
	TEEC_FinalizeContext(&context);
	return 1;
    }

    operation.paramTypes = TEEC_PARAM_TYPES(TEEC_MEMREF_TEMP_OUTPUT, TEEC_NONE,
                                            TEEC_NONE, TEEC_NONE);
    operation.params[0].tmpref.buffer = devices;
    operation.params[0].tmpref.size = sizeof(devices);
    rc = TEEC_InvokeCommand(&session, PTA_CMD_GET_DEVICES, &operation, &origin);
    bytes = operation.params[0].tmpref.size;
    TEEC_CloseSession(&session);
    TEEC_FinalizeContext(&context);

    if (rc != TEEC_SUCCESS || !bytes || bytes > sizeof(devices) ||
        bytes % sizeof(TEEC_UUID)) {
	fprintf(stderr, "PTA_CMD_GET_DEVICES: %#x origin=%u bytes=%zu\n",
		rc, origin, bytes);
	return 1;
    }

    printf("PASS OP-TEE device.pta: %zu device(s)\n", bytes / sizeof(TEEC_UUID));
    return 0;
}
EOF

    "${CROSS}gcc" -static -O2 -Wall -Wextra -Werror \
        -I"$CLIENT/libteec/include" -I"$OPTEE_SRC/lib/libutee/include" \
        "$TEST_OUT/device-pta-smoke.c" "$TEST_OUT/client/libteec/libteec.a" \
        -pthread -o "$TEST_OUT/device-pta-smoke"
)
```

`.build-k3/optee-hardware/pta-smoke/device-pta-smoke` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , **Jupiter2**, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `$HOME` Transfer to and execute.
`PASS OP-TEE device.pta: … device(s)` Session from user space to OP-TEE Core with end code 0
Opens and checks that more than one device information is returned to the command.

```bash
sudo "$HOME/device-pta-smoke"
printf 'OP-TEE PTA exit=%s\n' "$?"
```

API name, return value, and `origin` , ,
`sudo dmesg | grep -Ei 'op.?tee|mpxy'` OP-TEE UART

<a id="外部taとftpm-taを確認する"></a>

##### Check the external TA and fTPM TA

In this actual machine, OP-TEE detects unwritten eFuse bank 1 and 2 and refused to lead the UK.
This SpacemiT version `CFG_REE_FS_TA=y` Core is also on the road of the external TA
Use secure storage for managing version information. Testing of external TAs including fTPM is done in a working environment where HK can use.
[HUK Logs](../evidence/jupiter2-coexistence-16-pmp/2026-11-28-pico-itx-linux-boot-pass-uart.txt) ·
[K3 HUK implementation](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/k3_huk.c#L88-L103)

Enabled to load fTPM TA from the file on the REE side `microsoft,ftpm` Node required.
For actual machine `k3-pico-itx-keystone-optee.dtb` The generation process of MPXY and `/firmware/optee` In addition to
Incorporate this node. If you are using the generated old DTB, regenerate and place the same name DTB.
[Linux fTPM Driver](../../linux-k3/drivers/char/tpm/tpm_ftpm_tee.c) ·
[REE-Remove fTPM TA exam](jupiter2-ftpm-ta-test.md#linuxのtpmリソースマネージャー経由の試験)

In the configuration of fTPM Linux driver as a module, fTPM TA is placed in the above steps,
`tee-supplicant` Start `sudo modprobe tpm_ftpm_tee` execute.

`tpm2-tools` identifies the TPM device that corresponds to fTPM with sysfs and log.
: : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : :`TPM_DEVICE` matches the number assigned by the actual machine.

```bash
sudo dmesg | grep -Ei 'op.?tee|ftpm|tpm'
ls -l /dev/tpmrm*
TPM_DEVICE=/dev/tpmrm0
sudo tpm2_getrandom -T "device:$TPM_DEVICE" --hex 16
```

When the thrade number of 32 digits equivalent to 16 bytes is returned with the ending code 0, the response of fTPM TA was confirmed.
To verify the external TA directly, create it for the same Core `ftpm-smoke` Transfer to the actual machine
`sudo ./ftpm-smoke` execute `fTPM PASS` and check the exit code 0.
[TA direct call preparation](jupiter2-ftpm-ta-test.md#テストコードとtee-supplicantのビルド) ·
[Test using TPM devices](jupiter2-ftpm-ta-test.md#linuxのtpmリソースマネージャー経由の試験)

<a id="pico-itx-ftpm-pass"></a>
<a id="pico-itx実機でのftpm動作結果"></a>

##### FTPM operation result of Pico-ITX real machine

On November 28, 2026, the development of the new Pico-ITX machine was allowed.
OP-TEE Core（`CFG_K3_HUK_ALLOW_UNFUSED=y`、`CFG_RPMB_FS=n`)Incorporated to the same FIT and started.
`microsoft,ftpm` Use DTB for Linux including, after login `tee-supplicant` Start
`tpm_ftpm_tee` Reloaded.`/dev/tpm0` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `/dev/tpmrm0` is registered and the actual machine operator
`sudo tpm2_getrandom -T device:/dev/tpmrm0 --hex 16` I confirmed the success of the
This test is **IMA and fTPM are not linked**. PCR 10 update by IMA is not verified.
Core outputs detailed traces during testing. The build setting to suppress UART output is
[Build the Core for real-world machines](jupiter2-build-install-test.md#12-op-tee入り構成の共通準備)..

<a id="pico-itx-ima-ftpm"></a>
<a id="linux-imaとftpmのpcr-10を確認する"></a>

##### Check PCR 10 for Linux IMA and fTPM

By Pico-ITX machine on November 28, 2026 `CONFIG_TCG_TPM=y`、`CONFIG_TCG_FTPM_TEE=m`、
`CONFIG_SECURITYFS=y`、`# CONFIG_INTEGRITY is not set` I checked it.`securityfs` :
`/sys/kernel/security` mounted in `ima/ascii_runtime_measurements`、`/sys/class/tpm/tpmN`、
`/dev/tpmrmN` No. IMA was invalid in the kernel and TPM was not registered.

IMA enabled Image, the same build module, and the corresponding initrd to run Linux temporarily.
Keystone drivers are also available in the configuration with Keystone.
Logs after login `boot_aggregate` and check the TPM device if fTPM is tested.
[Linux Kernel Build](jupiter2-build-install-test.md#linux-kernel-build) ·
[Kernel and Modules](#6-新linuxとアプリを追加配置する) ·
[USB RAM activation procedure](jupiter2-ram-boot-guide.md#coexistence-linux-boot)

```bash
sudo head -n 5 /sys/kernel/security/ima/ascii_runtime_measurements
ls -ld /sys/class/tpm/tpm[0-9]* /dev/tpmrm[0-9]*
```

To disable measurement to fTPM,`ima_init()` FTPM before running. After logging in
`modprobe` If the TPM device appears, the IMA of the startup will be initialized. `TPM-bypass` If
PCR 10 has been updated only when QEMU has registered early.
In actual aircraft, we prepare a state that can use HUK and the early registration route of fTPM, and correspond to the measurement added to IMA log
SHA-256 Bank PCR 10 Update `tpm2_pcrread -T device:/dev/tpmrmN sha256:10` aligned.
`N` the number assigned to fTPM.
[Kernel IMA Initialization](../../linux-k3/security/integrity/ima/ima_init.c#L118) ·
[Comparison of early and late registrations in QEMU](../evidence/jupiter2-ftpm-ima/uart.txt) ·
[Embedded instructions to the real machine Bianbu](jupiter2-ftpm-ima-bianbu.md)

In the bundled configuration, the result of Keystone and OP-TEE is collected during the same startup.
Use actual machine inspection items that fit the configuration for additional confirmation of IMA, PMP, etc., for simultaneous execution, reboot retention, and re-checking.
[Inspection of the included configuration](jupiter2-coexistence-16-pmp-plan.md#2-検証項目と合格条件)

<a id="7-試験用boot-entryを追加する"></a>

## 7. Adding boot entry for testing

In the first stage, the existing OpenSBI will launch DTB for initrd and Linux which corresponds to the Linux positioned.
Use the startup route specified in Chapter 5.

<a id="u-bootから直接起動する場合"></a>

### U-Boot

Bianbu `env_k3.txt` In the configuration of the UART, stop U-Boot and use the image, initrd,
Specify DTB on the RAM of the startup. Before the start test `/boot/env_k3.txt` not edited
`saveenv` not to run. Keep old files and their backups.

| Items to be specified | Example of U-Boot | Pre-conforming files on actual machines |
| --- | --- | --- |
| `knl_name` | `Image-6.18.3-keystone` | `/boot/Image-6.18.3-keystone` |
| `ramdisk_name` | `initrd.img-6.18.3` | `/boot/initrd.img-6.18.3` |
| `dtb_dir`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`fdtfile` | `spacemit/6.18.3-generic`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`k3-pico-itx-keystone.dtb` | `/boot/` DTB for Linux and the actual directory specified below |

Image and initrd releases `kernelrelease.txt` The path of the DTB is aligned with the placement result of Chapter 6.
bootfs device number and rootfs PARTUUID check in the list of collection records and U-Boot.
U-Boot prompts you to check UFS and files in line with the RAM startup guide section 4 to 5
Image・initrd・DTB `booti` Start with each `load`'', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', '
[Check UFS and startup files](jupiter2-ram-boot-guide.md#4-ufsと起動ファイルを確認するuart) ·
[Twisting in U-Boot](jupiter2-ram-boot-guide.md#5-linuxを一時起動するuartでコマンドを直接入力)

<a id="正常起動後にenv_k3txtへ永続化する"></a>

#### Persistent to env_k3.txt after normal startup

If you use new Linux even if it is normal startup, check the conditions of the first stage and save it.
Bianbu standard U-Boot configuration successfully tested `knl_name`、`ramdisk_name`、`dtb_dir`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`/boot/env_k3.txt`. The DTB for Linux is normally started.
Check whether the setting is set. In the setting to select automatically by model information, in that setting
Check the DTB name to be read by the start log.

Save settings and `sync` and then restart the same Linux without specifying the variable in UART.
In case of failure, restore to the original startup setting of Chapter 10.
[K3 Launch and Configuration Materials](https://github.com/spacemit-com/docs-buildroot/blob/main/en/k3_buildroot/device/boot.md)

<a id="edk2からgrubを使っている場合"></a>

### When using G-flute from E-flu2

Copy the entry in operation and add the "Keystone trial" that has changed only.

- kernel `Image-KERNELRELEASE-keystone` Change to
- New initramfs `initrd.img-KERNELRELEASE` Change to
- root UUID, con, storage related arguments, and the required DT specification inherit the normal entry of the actual machine.

The path referenced by G-series is `/boot`................................................................................
ENTRY `grub-probe` Check the path on Linux, etc., and do not add to unconditionally.
`/etc/grub.d/40_custom` Using the addition method of OS standard such as `update-grub` Check the later generated entry.
Direct `grub.cfg` It is not permanent setting.
In the environment where the signature is forced, the new Image and module must be signed. It does not assume the force invalidation.

<a id="extlinux等を使っている場合"></a>

### When using ext value, etc.

Add another LABEEL to the actual settings, and specify the necessary DT with the new Image/initramfs as well.
E-mail: info@e-s.com `extlinux.conf` not reflected when editing. If loader cannot be specified
Stop file placement and confirm the format of the entry in use.

If you want to add another entry in G-Series/ext-Series, leave the default entry in the old environment and manually select trial from the UART/screen.
`init=/bin/bash`、`root=/dev/vda` QEMU virtio/9p configuration is not included.
First, try only the normal memory amount hello, and CMA for 256 MiB EPM in the second
[Large-capacity EPM procedure](keystone-large-epm.md)Follow the instructions to add the actual aircraft to the booking area.

<a id="第1段階の合格条件"></a>

### 1st Stage Passing Conditions

New Linux is launched with existing OpenSBI,`uname -r` bundle `kernelrelease.txt` Make sure to match.
In this example, we will check all 16 CPUs, storage, network, UART, and normal timer operation.
Save this step of the log and then go to Verify the new firmware in Chapter 8.

<a id="8-ブートイメージの導入"></a>

## 8. Introduction of boot image

**USB RAM**. Fits the configuration `FSBL.bin` Develop and transfer integrated FIT from PC.
Use the same Linux Image and initrd to select the DTB for Linux for the firmware to use.
OP-TEE FIT selects the same build DTB for Linux, and
U-Boot `/firmware/optee` Check and start.
[USB RAM activation procedure](jupiter2-ram-boot-guide.md)

**Keystone NOR Persistent Introduction**.Confirm the first stage and RAM start, and the target OpenSBI compartment and
Check the original image backup. Write, read, and restart to the actual machine
Follow the dedicated steps for the boot image.
[Normally write bundle NOR](milkv-jupiter2-opensbi-replacement.md#keystone配布用bundleからspi-norを更新する) ·
[Restore to the original OpenSBI](milkv-jupiter2-opensbi-replacement.md#restore-stack-opensbi)

<a id="9-実機での基本確認"></a>

## 9. Basic confirmation on actual machine

If you start Linux with the firmware for the test, the corresponding Image, initrd, and DTB for Linux,
Make sure that the initialization of the firmware selected by Core and SM is recorded in the UART log.
Next, check the release of Linux, start all CPUs, rootfs and start arguments.

```bash
uname -r
cat /sys/devices/system/cpu/online
cat /proc/cmdline
findmnt /
```

Perform the tests that correspond to the configuration and save the used Image, DTB, UART log and results.
[Keystone and OP-TEE test commands](#実機linux上でkeystoneとop-teeをテストする)

<a id="10-復旧と正式採用"></a>

## 10. Restore and officially recrient

<a id="第1段階のrollback"></a>

### 1st step rollback

If the failure before saving the startup setting, restart it with the original setting and return it.
If you fail while arrange or initrd is created, check the error and place destination and use the boot settings of the old Linux.

`env_k3.txt` After permanenting, restore the original settings from Chapter 5 recovery directory.
If you can't operate on the current Linux, tap the old kernel, old initrd, old DTB and start it temporarily.
When using the temporary startup procedure of the source Linux, saved `env_k3.txt.<日付>` Specify the path to load.
[Launch of the Linux](jupiter2-vendor-linux-ram-boot.md#販売元の設定を取り込む)

Real path of recovery directory `ROLLBACK` set and then execute.

```bash
(
    set -eu
    cd "${ROLLBACK:?復旧ディレクトリを設定してください}"
    read -r ENV_HASH _ < env_k3.txt.sha256
    printf '%s  env_k3.txt\n' "$ENV_HASH" | sudo sha256sum -c -
    sudo cp -a -- env_k3.txt /boot/env_k3.txt
    sudo cmp -- env_k3.txt /boot/env_k3.txt
    sync
)
```

Next restart `uname -r`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`original-kernel-release.txt`''', '', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', '
Use the settings and original entry saved in G-flute and ext-flute methods. After returning the settings of G-flute,
`update-grub`. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .

If the old kernel cannot be launched temporarily, use recovery Linux that can access the actual storage.
Chapter 5: Check the bootfs PARTUUID and mount the target partition
Original `env_k3.txt` Recover. In Linux, the mount destination is located directly below.

```bash
(
    set -eu
    cd "${ROLLBACK:?復旧ディレクトリを設定してください}"
    read -r ENV_HASH _ < env_k3.txt.sha256
    printf '%s  env_k3.txt\n' "$ENV_HASH" | sudo sha256sum -c -
    sudo mkdir -p /mnt/jupiter2-bootfs
    sudo mount "${BOOTFS_DEV:?実機のbootfsデバイスを設定してください}" /mnt/jupiter2-bootfs
    sudo cp -a -- env_k3.txt /mnt/jupiter2-bootfs/env_k3.txt
    sudo cmp -- env_k3.txt /mnt/jupiter2-bootfs/env_k3.txt
    sync
    sudo umount /mnt/jupiter2-bootfs
)
```

After the old Linux starts, the old files that have been removed and the location of this time are matched, and the unwanted test files are sorted separately.

<a id="restore-usrmerge-lib"></a>
<a id="libのシンボリックリンクを復旧する"></a>

### Recover /lib symbolic links

TA placement method `ls` s `sudo` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `cannot execute: required file not found` . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
`/lib` the procedure when the current shell is changed to a real directory containing only TA.
`/usr/lib` and then make sure that the dynamic loader is visible.
[Symptoms and causes confirmed by actual machine](keystone-bug-report.md#ksb-101)

Enter U-Boot with UART and read DTB for Image, initrd, and Linux as in the previous article. `bootargs` } else {
`break=bottom` Add `booti` execute. Now enter the shell of initramfs-tools,
You can repair rootfs. No need to use U-Boot to persist the configuration.
[Twisting from U-Boot](jupiter2-ram-boot-guide.md#5-linuxを一時起動するuartでコマンドを直接入力) ·
[boot options for initramfs-tools](https://manpages.debian.org/unstable/initramfs-tools-core/initramfs-tools.7.en.html)

```text
setenv bootargs ${bootargs} break=bottom
printenv bootargs
booti ${kernel_addr_r} ${ramdisk_addr}:${initrd_size} ${fdt_addr_r}
```

`(initramfs)` s `cat /proc/mounts` run and the target rootfs `/root` Make sure that the mounted on.
`ls -la /root/lib /root/lib/optee_armtz` The directory that I replaced with is only TA
Check and run the following. The directory you put is saved in rootfs.

```sh
(
    set -eu
    ROOTFS=/root
    OLD_LIB="$ROOTFS/lib-ftpm-backup"
    LOADER=ld-linux-riscv64-lp64d.so.1
    grep -F " $ROOTFS " /proc/mounts
    test -d "$ROOTFS/lib/optee_armtz"
    test ! -L "$ROOTFS/lib"
    test -x "$ROOTFS/usr/lib/riscv64-linux-gnu/$LOADER"
    test -x "$ROOTFS/usr/lib/$LOADER"
    test ! -e "$OLD_LIB"
    test ! -L "$OLD_LIB"
    mount -o remount,rw "$ROOTFS"
    mv "$ROOTFS/lib" "$OLD_LIB"
    if ! ln -s usr/lib "$ROOTFS/lib"; then
        mv "$OLD_LIB" "$ROOTFS/lib"
        exit 1
    fi
    test -x "$ROOTFS/lib/$LOADER"
    ls -ld "$ROOTFS/lib" "$OLD_LIB"
    sync
)
```

`/root/lib -> usr/lib` If all the commands above are successful `exit` . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
After login, `ls -ld /lib /usr/lib` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `sudo -v` Check. TA repositions in the post-modification procedure.
[OP-TEE Linux file placement](#op-teeのlinux側ファイルを追加配置する)

<a id="opensbiを復旧する場合"></a>

### Recovering OpenSBI

If you have any problems after updating NOR, please restore the original OpenSBI with the dedicated procedure.
If you change the Linux startup setting, execute the above rollback if necessary.
[Boot image recovery](milkv-jupiter2-opensbi-replacement.md#restore-stack-opensbi)

<a id="正式採用"></a>

### RECRUIT

Save the test results of new Linux, target firmware, Keystone, OP-TEE.
Commits used, Image, DTB, FIT, startup log, test result and recovery files
Include in the introduction record.

<a id="関連資料"></a>

## RECRUIT

- [Real-time and physical compatibility](../../hardware/jupiter2/jupiter2-hardware-compatibility.md)
- [OpenSBI replacement and recovery](milkv-jupiter2-opensbi-replacement.md)
- [Separation of build and install](make-build-install.md)
- [SPI NOR](jupiter2-spi-nor-inspection.md)
- [Sstc and SM timer coexistence](keystone-sstc-coexistence.md)
- [Keystone Transplantation Plan](keystone-porting-plan.md)
- [Known Bug Book](keystone-bug-report.md)
- [Keystone and OP-TEE](keystone-optee-coexistence-design.md)
