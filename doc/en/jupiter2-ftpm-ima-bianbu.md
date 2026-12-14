**English** | [日本語](../ja/jupiter2-ftpm-ima-bianbu.md)

<a id="imaとftpmをbianbu起動に組み込む"></a>

# IMA and fTPM are embedded in Bianbu

You can use fTPM before initializing IMA while starting the usual Bianbu rootfs with Pico-ITX.
Kernel startup arguments `ima_ftpm=1` .. The kernel is
Waiting for the deployment of initramfs `/jupiter2-ftpm-prepare` execute and initialize IMA after that.
The results of the test-only Image and initramfs are recorded in another procedure.
[Pico-ITX Test Results](jupiter2-ftpm-ima-hardware-test.md#4-pico-itx実機の結果)

<a id="1-カーネルとop-teeを用意する"></a>

## 1. Prepare kernel and OP-TEE

From the updated Jupiter2 repository `make linux JOBS=20` Build K3 Linux.
`CONFIG_IMA=y`、`CONFIG_IMA_MEASURE_PCR_IDX=10`、`CONFIG_OPTEE=y`、
`CONFIG_RISCV_SBI_MPXY_MBOX=y`、`CONFIG_TCG_FTPM_TEE=m`、
`CONFIG_BINFMT_SCRIPT=y` Check.
Place the same build image, config, and module on the board.
Use the kernel release or another startup entry for testing so that existing kernels can also be launched.
[Linux build](jupiter2-build-install-test.md#linux-kernel-build) ·
[Placement to actual machine](milkv-jupiter2-stack-install.md#6-新linuxとアプリを追加配置する)

Keystone and OP-TEE included FIT for actual machine confirmed basic operation and corresponding to the FIT
`microsoft,ftpm` Use the DTB for Linux. The signed fTPM TA that can be verified by FIT Core,
Static Linked Bullet 64 Version `tee-supplicant` Prepare.
[Build real-world TA and supplicant](jupiter2-build-install-test.md#hardware-ftpm-build)

<a id="2-bianbuのinitramfsに早期起動処理を追加する"></a>

## 2. Adding early start processing to Bianbu initramfs

From the root of the Jupiter2 repository of the development PC,`scripts/jupiter2-ftpm-initramfs/` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
**Real Machine `$HOME/tmp/`** Copy to.`user@jupiter2` replace the SSH connection destination of the actual machine.

```sh
JUPITER2_SSH=user@jupiter2
ssh "$JUPITER2_SSH" 'mkdir -p "$HOME/tmp"' &&
scp -r scripts/jupiter2-ftpm-initramfs "${JUPITER2_SSH}:tmp/"
```

After copying, first on the board `$HOME/jupiter2-ftpm.tar` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `$HOME/jupiter2-optee/ftpm` ...
If you have the same name file to the deployment destination, display the target path and overwrite it.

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

Once the deployment is successful, continue to execute the following script on the board and place the initramfs hucks.
If you have an existing file to place it, display the target path and overwrite it.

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
<a id="配置済みのカーネルに合わせて早期登録用initrdを作る"></a>

### Make early registration initrd to match the installed kernel

In the standard configuration of the sampling machine, we usually expand bundle to the actual machine,`tools/install-linux.sh` s
Image, Module,`/boot/config-<release>-keystone` Place the following in the actual machine.
Kernel release is bundle `kernelrelease.txt` Get from.
Normal `initrd.img-<release>` No need to start this.

initramfs-tools `/boot/config-<release>` see this file.
`cmp` If the difference was not found, firstly, the image, which is placed with bundle `-keystone` config,
align the keystone driver pair. Once the driver matches, make a numbered backup to the old config
Set the new configuration as the standard name.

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

If you place Linux separately in the configuration of OP-TEE only, you can use the same build config as that image.
`/boot/config-<release>` . The configuration using bundle for Keystone differs from the source.
Release `KREL` specified in the state where the hucks are placed
`sudo mkinitramfs -o "/boot/initrd.img-$KREL-ftpm-ima" "$KREL"` execute.
`sudo lsinitramfs` Check the four files above.

This configuration is initramfs-tools and udev `/dev` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
Bianbu launches to the normal rootfs. The devtmpfs mounts early.
After normal `/init` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `/dev` If you try to mount, it is already mounted
`Device or resource busy` may be displayed.

Early supplicant `/dev/.jupiter2-ftpm` to run
Switch from initramfs to Bianbu rootfs and use the same connection and storage.
The external TA included is only fTPM. The REE storage is on the devtmpfs and is lost in the restart.
This configuration is used for IMA cooperation, and there is no inheritance in existing standing TPM state.
In the configuration that uses early startup, it does not start another supplicant service that connects to the same OP-TEE device.

<a id="3-一時起動して確認する"></a>

## 3. Start and check

Use the rootfs argument for Bianbu to create new Image, step 2 initrd, and DTB for real machine.
Load from U-Boot. `bootargs` } else { `ima_ftpm=1 ima_hash=sha256` Add
`booti` to start. Test only `ima_test_ftpm=1` No need
[Twisting from U-Boot](jupiter2-ram-boot-guide.md#coexistence-linux-boot)

Login to check.

```sh
sudo dmesg | grep -Ei 'fTPM preparation|TPM-bypass|ftpm-tee'
ls -l /dev/tpmrm0
sudo head /sys/kernel/security/ima/ascii_runtime_measurements
sudo tpm2_pcrread -T device:/dev/tpmrm0 sha256:10
```

`fTPM preparation completed before IMA initialization` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `/dev/tpmrm0` Check.
Read new files for the IMA policy being used and increase the corresponding IMA events
Make sure that PCR 10 is updated. Set the file measurement policy itself according to the operation.
Kernel if early uterus fails `fTPM preparation failed` IMA initialization is continued.
When recovery, start with the conventional Image・initrd and the startup argument.

<a id="4-検証範囲"></a>

## 4. Validation Range

Fixed Jupiter2 standard Kconfig and confirmed the configuration value of step 1.
16 hart QEMU uses the hucks of the transplanted kernel and the early activation method to ramfs for testing
I checked the IMA measurement and PCR 10 update after switch.

<a id="bianbu-hardware-result"></a>
<a id="pico-itx実機のbianbu起動結果"></a>

### Pico-ITX Bianbu Launch Result

On November 29, 2026, USB RAM is launched with Keystone+OP-TEE included FIT, and initrd for early fTPM registration is specified.
Bianbu 4.0.4 was fixed. The actual operator confirmed the linkage operation of Keystone, OP-TEE, fTPM, and Linux IMA.
The repository version at the time of confirmation is `Keystone-optee-ftpm-ima-integration-v0`（`c3d68fcce`）。

In the attached UART log, start argument `ima_ftpm=1 ima_hash=sha256` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`ima: fTPM preparation completed before IMA initialization` I checked it.
OP-TEE in the new FIT startup zone `trace_syscall` not output.
Used `ram-boot-keystone.itb` SHA-256
`0262b2248c12585c4ee31d68e0fae03c4a413d9ecd9529a23fbd45ebcb8286d5`。

I took the IMA measurement log and fTPM SHA-256 bank PCR 10 on Linux.

```text
# cat /sys/kernel/security/ima/ascii_runtime_measurements
10 6bdad7efa602f84ca31ffe3f11ff7c476e25dcdd ima-ng sha256:7b6436b0c98f62380866d9432c2af0ee08ce16a171bda6951aecd95ee1307d61 boot_aggregate
# tpm2_pcrread -T device:/dev/tpmrm0 sha256:10
  sha256:
    10: 0xBF0D858E3904704B36740BC2DDCF4820B93A9323C1098338B7C38E338735257B
```

Log `sha256:7b6436b0c98f62380866d9432c2af0ee08ce16a171bda6951aecd95ee1307d61` :
`boot_aggregate` Digest of itself. The expectation value of PCR 10 was calculated by the following procedure.
`||` is the byte column linkage,`LE32` is a 4 bytes of Little Endian,`NUL` is a zero bytes.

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

`SHA1(T)` matches the log template value. From the initial value zero
The PCR 10 of the SHA-256 bank that extended one event was perfectly matched with the expected and the actual measurement of fTPM.

This is the event of Bianbu measurement log.
[Pico-ITX](jupiter2-ftpm-ima-hardware-test.md#4-pico-itx実機の結果). . . .
