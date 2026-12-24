**English** | [日本語](README-ja.md)

# Milk-V Jupiter2 / SpacemiT K3 hardware build and deployment guide

The standard hardware configuration uses **Keystone, OP-TEE, fTPM, and Linux IMA**.
The combined FIT contains Keystone SM and OP-TEE Core. The Bianbu initramfs
registers the fTPM before IMA initializes.

**Early fTPM registration** takes place on every Linux boot with this configuration.
The initrd starts `tee-supplicant` and loads the Linux fTPM driver, which causes
OP-TEE Core to load the fTPM TA. Use this initrd for the standard configuration.

## Contents

1. [Overview and workflow](#overview)
2. [Phase 1: Collect hardware information and back up the board](#phase-info)
3. [Phase 2: Build on the development PC](#phase-build)
4. [Phase 3: Deploy and verify on the board](#phase-deploy)
5. [Rebuild and redeploy individual components](#rebuild)
6. [Known limitations, issues, and verification status](#status)
7. [Detailed documentation](#documents)

<a id="overview"></a>
<a id="1-目的と全体の作業順序"></a>

## 1. Overview and workflow

| Phase | Where to work | Outputs and checks |
| --- | --- | --- |
| 1. Collect hardware information | Board Linux and UART. Save the results on the development PC. | CPU, OS, DTB, boot settings, partition information, and backups of the original boot environment. |
| 2. Build and test | Development PC and QEMU Linux guest | Combined FIT, Linux DTB, Linux distribution bundle, fTPM TA, and `tee-supplicant`. |
| 3. Deploy and verify | Development PC, U-Boot over UART, and board Linux | Bianbu boot with the combined FIT, followed by Keystone, fTPM, and IMA PCR 10 checks. |

Collect and back up hardware information, build on the development PC,
deploy the Linux files and generate the initrd, then USB RAM-boot the
combined FIT and verify Keystone, IMA, and fTPM. This workflow leaves
SPI NOR untouched.

| Operation | Purpose |
| --- | --- |
| `make install` on the development PC | Stages existing build outputs under `install/keystone/` and creates or updates the QEMU root filesystem. |
| `sudo bash tools/install-linux.sh` on the board | Deploys the bundle's Linux Image, modules, driver, and two hello applications. |
| Temporary boot through UART | Tests the boot configuration in RAM. Persistent boot settings and NOR are managed separately. |
| NOR programming on the board | Writes the verified final ITB to the OpenSBI partition. |

Source trees are under `qemu/`, `opensbi/`, `keystone/`, and `linux-k3/`.
Applications are under `samples/`, and integration patches are under `patches/`.

<a id="phase-info"></a>
<a id="2-フェーズ1実機情報の取得とバックアップ"></a>

## 2. Phase 1: Collect hardware information and back up the board

<a id="21-uart接続と開発pc側の準備"></a>

### 2.1 Connect UART and prepare the development PC

Use a separate UART session and command terminal on the development PC.
Capture the UART log from power-on. See the wiring, voltage, terminal
settings, and U-Boot input instructions. [UART connection guide](doc/en/milkv-jupiter2-uart.md)

<a id="22-導入前の実機情報を採取"></a>

### 2.2 Collect information before deployment

Boot the Linux installation you intend to compare or update and run the
following commands on the board before making changes. Continue in the
same shell through section 2.3 using the same `INFO_DIR`. Section 2.3
collects the NOR partition capacity.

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

| Captured files | Recorded information |
| --- | --- |
| `captured-at.txt`, `uname.txt` | Capture time and running Linux release |
| `lscpu.txt`, `cpuinfo.txt`, `cpu-online.txt` | CPU topology, per-CPU information, and online CPU range |
| `meminfo.txt`, `iomem.txt`, `dmesg.txt` | RAM visible to Linux, physical memory map, and kernel log |
| `running.dtb` | Original FDT passed to Linux, or `running-reconstructed.dtb` when reconstructed from sysfs |
| `lsblk.txt`, `findmnt.txt`, `root-mount.txt`, `boot-mount.txt` | Storage and filesystem mounts, including `/` and `/boot` |
| `partitions.txt` | Linux device paths, PARTUUIDs, partition labels, and mount points |
| `cmdline.txt`, `proc-mtd.txt`, `env_k3.txt` | Linux command line, MTD partitions, and active boot configuration where available |

If you use GRUB or extlinux, back up its active configuration in this
directory as well. Record the boot medium, board model, firmware version,
and selected DTB in `capture-notes.txt`.
[Back up the running configuration](doc/en/milkv-jupiter2-stack-install.md#5-実機の現状記録とバックアップ)

Jupiter2 combines X100 and A100 cores. Confirm PMP capabilities in the
per-hart firmware logs alongside the CPU type and online CPU count.
[Hardware survey](hardware/jupiter2/jupiter2-hardware-compatibility.md) ·
[Mixed 16/32-entry PMP implementation and tests](doc/en/jupiter2-heterogeneous-pmp-plan.md)

<a id="capture-nor"></a>
<a id="23-nor区画容量の確認とファームウェアのバックアップ"></a>

### 2.3 Check NOR capacity and back up firmware

Save partition information, the original OpenSBI image, and boot settings
under the same `INFO_DIR`. Record backup hashes and verify how to recover
the board and where to obtain the matching vendor FSBL and U-Boot.
[Back up the OpenSBI partition](doc/en/milkv-jupiter2-opensbi-replacement.md#capture-opensbi-partition) ·
[Back up the Linux boot configuration](doc/en/milkv-jupiter2-stack-install.md#5-実機の現状記録とバックアップ)

When creating a bundle containing a NOR FIT, copy the capacity-check
script to the board and run it in the same shell. It reads the OpenSBI
partition device name, capacity, and erase size from sysfs and writes
`capacity_bytes` to JSON for bundle creation.
[Capacity-check script](scripts/check-jupiter2-install-capacity.py)

```bash
python3 scripts/check-jupiter2-install-capacity.py --json > "$INFO_DIR/jupiter2-nor-capacity.json"
```

On the measured board, the `opensbi` partition was `mtd5` with a capacity
of `0x60000` bytes (393,216 bytes, or 384 KiB). Verify the device number
and capacity for the target board against `/proc/mtd`.
[SPI NOR inspection](doc/en/jupiter2-spi-nor-inspection.md)

<a id="capture-save"></a>
<a id="24-取得情報バックアップを開発pcへ保存"></a>

### 2.4 Save the captured information and backups off the board

Copy the entire capture and backup directory to
`hardware/jupiter2/captures/<capture-id>/` on the development PC. Place the
contents of `INFO_DIR` in that directory and save the power-on UART capture
beside them as `uart.log`.

To capture the SPL USB transfer limit, enter SPL Fastboot on the board and
run the command below from the development PC. If several boards are
connected, select the target with `fastboot -s SERIAL`.

```bash
CAPTURE_ID=20261124-165032  # 実機で採取したIDに置き換える
CAPTURE_DIR="$PWD/hardware/jupiter2/captures/$CAPTURE_ID"
(
    set -o pipefail
    cd "$CAPTURE_DIR" || exit
    fastboot getvar max-download-size 2>&1 | tee spl-fastboot.log
)
```

Place the vendor `FSBL.bin`, `esos.itb`, `fw_dynamic.itb`, and
`u-boot.itb` from the same release under `hardware/jupiter2/vendor/`.
Record their source, release, and SHA-256 hashes, and verify that they
match the target board. If you replace them, run the extraction script to
extract the U-Boot DTB and the ESOS RCPU DTBs into the same `vendor/` folder.
[Vendor files and DTB extraction](hardware/jupiter2/README.md)

From the repository root on the development PC, set `CAPTURE_ID` and
record the hashes after copying all files and capturing the logs.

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

Store QEMU-generated DTB and DTS files under `.build-k3/dtb-compare/`.
Keep the hardware capture in a location accessible even if the board
can no longer boot.

<a id="採取ファイルとビルドの対応"></a>

### Captured files and build inputs

| Purpose | Inputs used by the script |
| --- | --- |
| Keystone RAM boot image | `scripts/build-jupiter2-ram-boot.sh` uses `vendor/esos.itb` and the ESOS configuration in `vendor-fit.json` to build OpenSBI, FSBL, and U-Boot. It uses the captured limit when you pass `FASTBOOT_LOG="$CAPTURE_DIR/spl-fastboot.log"`. |
| NOR installation bundle | Pass `capacity_bytes` from the board's `jupiter2-nor-capacity.json` to `scripts/build-jupiter2-install-image.py` with `--capacity-bytes`. |
| Vendor DTB extraction | `scripts/extract-jupiter2-vendor-dtbs.py` reads `vendor-fit.json`, `vendor/u-boot.itb`, and `vendor/esos.itb`, and writes DTBs under `vendor/`. |
| Linux build and QEMU startup | The Linux build reads `hardware/jupiter2/linux.config`. `run-k3.sh` reads `hardware/jupiter2/qemu.conf`. |

Use `running.dtb` and the Linux and UART captures for comparison and
recovery. A standard build does not automatically use files from
`captures/`. To prepare a board-specific Linux DTB, pass it explicitly to
`scripts/prepare-jupiter2-keystone-linux-dtb.py` using `--input`.
[Hardware image build guide](doc/en/jupiter2-build-install-test.md)

Keep the original boot configuration and recovery information available
before proceeding to deployment.

<a id="phase-build"></a>
<a id="3-フェーズ2開発pcでのビルド"></a>

## 3. Phase 2: Build on the development PC

| Goal | Steps |
| --- | --- |
| **USB RAM-boot the standard configuration on the board** | **3.1 → 3.2 → 3.7 → 3.8 → Chapter 4** |
| Verify in QEMU | 3.1 → 3.2 → 3.6 |

Once `make build` in section 3.2 succeeds, skip the individual builds in
sections 3.3–3.5 and continue to section 3.7. The hardware OpenSBI build is
covered by section 1.4 of the hardware build guide linked from section 3.7.
See section 3.9 for the files to check before deployment and section 3.10 for
the default Measured Boot settings.

<a id="31-cloneと依存ツールのインストール"></a>

### 3.1 Clone the repository and install build dependencies

The following is performed on APT-based development PCs such as Ubuntu 24.04.

```bash
git clone https://github.com/yutaka-ishikawa/Jupiter2.git
cd Jupiter2
sudo bash scripts/install-build-deps.sh

# FIT作成・ESOS展開・実機へのRAM転送に使う追加ツール
sudo apt-get install -y u-boot-tools lzop fastboot
```

Compile is usually performed by a user. After the introduction of dependencies, the repository root of the development PC
`CROSS_COMPILE` set. This is a suffix of the command name of the cross compiler, and the end
`-` include, for example `gcc` RECRUIT `riscv64-linux-gnu-gcc` . .
`export` Then, the setting of Linux, OpenSBI, and OP-TEE build executed from the same shell is inherited.

```bash
export CROSS_COMPILE=riscv64-linux-gnu-
"${CROSS_COMPILE}gcc" -dumpmachine
```

`riscv64-linux-gnu` When the shell is displayed, continue to build with the same shell. When restarting with a new device,
Please re-set the compiler to your own location.
`PATH` Add to or specify an absolute path-based prefix as follows:

```bash
export CROSS_COMPILE=/opt/riscv/bin/riscv64-linux-gnu-
"${CROSS_COMPILE}gcc" -dumpmachine
```

`JOBS` is the number of concurrents of the build. For example `make keystone JOBS=20` and set the number of the execution to 20.
You may be unable to obtain external sources for the preparation of the first QEMU, guest tools, rootfs, etc.

<a id="実機向け成果物の出力先"></a>

#### Output destination for actual equipment

The following is a shell variable that you set when you execute commands for each creation procedure on your development PC.
The path you set is `printf '%s\n' "$OUT_RAM_BOOT"` Like this:

| } else { | Examples of output and deliverables |
| --- | --- |
| `OUT_RAM_BOOT` | FSBL for RAM startup, FIT for integration, DTB for Linux. Example `work/jupiter2-ram-boot/keystone-optee-<日時>/` |
| `OUT_RAM_BUNDLE` | USB RAM transfer `ram-boot-bundle.tar.gz`. Example `$OUT_RAM_BOOT/ram-boot-bundle/` |
| `OUT_NOR_BUNDLE` | Linux Image, Module, Keystone, etc. `work/jupiter2-release-<日時>/` |
| `OUT_NOR_FIRMWARE` | bundle for NOR, including only FIT for OpenSBI. Example `work/jupiter2-firmware-<日時>/` |

FIT `$OUT_RAM_BOOT/release/images/ram-boot-keystone.itb`、
Normal bundle for Linux `$OUT_NOR_BUNDLE/bundle.tar.gz` ..
[Build procedure for real machine](doc/en/jupiter2-build-install-test.md)

<a id="32-全体ビルドと出力先"></a>

### 3.2 Full build and output locations

```bash
make build JOBS=20
```

QEMU, OpenSBI+SM, Linux and modules, SDK/Eyrie, Keystone driver, sample group
Build each profile of random numbers and cictions, verification programs and validation modules.

**`make build` If the build is successfully completed, you can omit the individual build of 3.3 to 3.5.**
If you are testing with QEMU, go to 3.6 and go to 3.7 to 3.8 if you want to make OP-TEE, fTPM, and bundle for actual machine.
**This command does not perform QEMU testing, placement on actual machine, creating integrated FIT for RAM, and writing NOR.**

| Result/Application | Default location |
| --- | --- |
| QEMU/Linux/normal working area of firmware | `.build-k3/` |
| Working area of SDK/Eyrie/driver | `.build-keystone/` |
| Result before placement | `.build-keystone/stage/` |
| ELF, CV, and distribution package of sample | `samples/*/build/` |
| verification deliverables | `verifications/` Each build directory in |
| PC Development `make install` Configure by | `install/keystone/` |

`JOBS=20` is the number of variants within each build process. The order of the process is managed by Makefile.
Variables, individual targets, and output details[make](doc/en/make-build-install.md)See

<a id="33-opensbikeystone-smのビルド"></a>

### 3.3 Build OpenSBI and Keystone SM

To build OpenSBI+Keystone SM only, run:
In the standard FIT for the actual machine, in the section 1.4 of the actual machine build procedure referred to from Section 3.7
`make opensbi` .

```bash
make firmware JOBS=20
```

The BIN for normal startup is the following. SM alone `sm-combined.o`...

```text
.build-k3/firmware/build-opensbi-k3-keystone/platform/generic/firmware/fw_dynamic.bin
```

crypto provider `unavailable` QEMU Development Key `qemu-dev` is a separate profile,
Do not judge whether or not to use attestation/sealing from hello's behavior.
SM optimization and generation size[Size Survey](doc/en/jupiter2-firmware-size-reduction.md)See

<a id="34-linuxカーネルモジュールドライバーのビルド"></a>

### 3.4 Build the Linux kernel, modules, and Keystone driver

To build a Linux kernel module and Keystone driver, run:

```bash
export CROSS_COMPILE=riscv64-linux-gnu-
make keystone JOBS=20
```

`make keystone` handles dependent SM, Linux, SDK/Eyrie and makes the corresponding driver and guest-overlay.
Linux builds are included.`make linux` No need to run individually.
SM links to OpenSBI `make firmware`} else {`make opensbi`. .
IMA (Standard Jupiter2 Linux Settings)`ima-ng` Enable SHA-256, PCR 10) and fTPM drivers.
Image `.build-k3/linux/arch/riscv/boot/Image`,driver `.build-keystone/driver/keystone-driver.ko`. .
In the actual machine, place the module and driver corresponding to the same kernel build.

<a id="35-sdkeyriesampleのビルド"></a>

### 3.5 Build the SDK, Eyrie, and samples

```bash
make samples JOBS=20
```

Prepare dependent SDK and two Eyrie profiles.

```text
samples/helloworld/build/hello.ke
samples/hello-native/build/hello-native.ke
samples/attestation/build/attestor.ke
samples/tests/build/tests.ke
```

`test-loop` ELF for Enclave is launched via Groonga. It is not a program to run Linux program.
Configuration and execution method[samples](samples/README.md),existing examples[Integration Description](doc/en/keystone-examples-integration.md)See

<a id="36-qemuでの動作確認任意"></a>

### 3.6 Verify in QEMU (optional)

After the build is completed, stop QEMU and place it in the directory for the development PC.

```bash
make install
bash scripts/run-k3.sh --image keystone --pmp-profile mixed
```

`make install` not recompile,`install/keystone/` and create and update rootfs for QEMU.
This is not written on the board. You may get the Bianbu base archive for the first time.

In addition to the activation confirmation, we will test sample ''' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '
If you start all Hart, you can't detect any problems such as returning to the host's shared memory.
[QEMU Operation Procedure](doc/en/jupiter2-qemu-operations.md)、[Sample execution](samples/README.md)、
[verification](verifications/README.md)Please go to
Current `samples/run-qemu.py` The range of the test is different from the usual test and the dedicated test for mixed PMP.

<a id="37-op-tee-coreftpm同梱fitを用意する"></a>

### 3.7 Prepare OP-TEE Core, fTPM, and the combined FIT

For the standard 32 GiB Pico-ITX configuration, Section 1.4 builds the SM and driver together with `make --no-print-directory jupiter2-epm JOBS=20`. Include the Linux bundle from Section 3.8.

Choose the hardware build path for your configuration. Measured Boot is
enabled by default for the standard Keystone + OP-TEE + fTPM + Linux IMA
configuration. For OP-TEE only, run `export JUPITER2_MEASURED_BOOT=0` before
step 1. [Measured Boot build options](#measured-boot)

Section 1.6 of the hardware build guide covers deployment and boot testing.
For the standard build, create the Linux distribution bundle in section
3.8 below and then follow [Chapter 4](#phase-deploy) for deployment.

1. **Build OP-TEE Core and create the combined FIT.** This produces
   `tee.bin` and the RV64 TA development kit. Follow the path for your configuration.

   - **Keystone + OP-TEE (standard):** [1.2](doc/en/jupiter2-build-install-test.md#12-op-tee入り構成の共通準備) → [1.4](doc/en/jupiter2-build-install-test.md#14-keystoneとop-teeを同梱する) → [1.5](doc/en/jupiter2-build-install-test.md#optee-fit-build)
   - **OP-TEE only:** [1.2](doc/en/jupiter2-build-install-test.md#12-op-tee入り構成の共通準備) → [1.3](doc/en/jupiter2-build-install-test.md#13-op-teeのみ) → [1.5](doc/en/jupiter2-build-install-test.md#optee-fit-build)

   Section 1.5 generates the combined FIT, its matching `FSBL.bin`, and
   the Linux DTB containing `microsoft,ftpm`. The standard FIT is
   `ram-boot-keystone.itb` and its Linux DTB is
   `k3-pico-itx-keystone-optee.dtb`. Use the FSBL and FIT from the same build.

2. **Build the fTPM TA and `tee-supplicant`.** Use the RV64 development
   kit from step 1 to build the signed TA. Package it with the statically
   linked `tee-supplicant` in `jupiter2-ftpm.tar`. Run the first build
   block on the linked page. The hardware installation guide covers
   transferring the archive with the other board files.
   [fTPM build instructions](doc/en/jupiter2-build-install-test.md#hardware-ftpm-build)

3. **Create a USB RAM boot archive if using a separate USB transfer PC.**
   Run the first packaging block on the linked page to put the FSBL and
   FIT from section 1.5 in `ram-boot-bundle.tar.gz`. Section 4.1 covers
   transfer, checksum verification, and extraction.
   [USB RAM boot archive (section 1.7)](doc/en/jupiter2-build-install-test.md#ram-boot-bundle)

<a id="38-usb-ram起動で使うlinux配布bundleを作る"></a>

### 3.8 Create the Linux distribution bundle for USB RAM boot

For the USB RAM boot Measured Boot test, use the `FSBL.bin` and
`ram-boot-keystone.itb` from section 3.7. Package the Linux Image, kernel
configuration, modules, Keystone driver, and sample applications for
deployment. Run the following from the repository root on the development PC.

```bash
OUT_NOR_BUNDLE="$PWD/work/jupiter2-release-$(date +%Y%m%d-%H%M%S)"
python3 scripts/build-jupiter2-install-image.py --linux-only --output "$OUT_NOR_BUNDLE"
```

The outputs are `$OUT_NOR_BUNDLE/bundle.tar.gz` and
`$OUT_NOR_BUNDLE/bundle.tar.gz.sha256`. Keep `OUT_NOR_BUNDLE` available for
the following steps. The `--linux-only` option does not require the NOR
partition capacity.

Check section 3.9 for the transfer list, including the fTPM TA,
`tee-supplicant`, and the Linux DTB. Follow the installation guide, then
USB RAM-boot the board in section 4.1.
[Install on a Jupiter2 board](doc/en/jupiter2-hardware-install.md)

For NOR boot, follow the existing procedures using the NOR partition
capacity of the target board.
[Build a NOR bundle](doc/en/jupiter2-build-install-test.md#nor-bundle) ·
[Install the boot image](doc/en/milkv-jupiter2-stack-install.md#8-ブートイメージの導入)

<a id="39-実機用イメージのまとめ"></a>

### 3.9 Hardware build outputs

The standard Keystone + OP-TEE + fTPM + Linux IMA build produces these files
on the development PC. Paths under `.build-k3/` are relative to the
repository root.

| Output | Source and destination |
| --- | --- |
| `$OUT_NOR_BUNDLE/bundle.tar.gz` and `$OUT_NOR_BUNDLE/bundle.tar.gz.sha256` | Section 3.8. Linux Image, modules, Keystone driver, and apps. Transfer in section 1 of the installation guide and deploy in sections 3–4. |
| `.build-k3/optee-hardware/ftpm/jupiter2-ftpm.tar` | Section 3.7, step 2. fTPM TA and `tee-supplicant`. Transfer to `$HOME/deploy/tmp/` on the board in section 1 of the installation guide, then include them in the initrd in sections 2 and 4. |
| `$OUT_RAM_BOOT/release/images/k3-pico-itx-keystone-optee.dtb` | Section 3.7, step 1. Linux DTB with `microsoft,ftpm`. Transfer and install it in sections 1 and 4 of the installation guide. |
| `$OUT_RAM_BOOT/release/images/FSBL.bin` and `$OUT_RAM_BOOT/release/images/ram-boot-keystone.itb` | Section 3.7, step 1. Transfer the matching pair from the USB transfer PC in section 4.1. |
| `$OUT_RAM_BUNDLE/ram-boot-bundle.tar.gz` and `$OUT_RAM_BUNDLE/ram-boot-bundle.tar.gz.sha256` | Section 3.7, step 3, when using a separate USB transfer PC. Copy and extract the files on that PC in section 4.1. |

Verify the files from the repository root on the development PC using the
output paths established during the build. Set `OUT_RAM_BUNDLE` when using
the archive for a separate USB transfer PC.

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

Generate `initrd.img-<release>-ftpm-ima` on the board in section 4 of the
installation guide once the files above are ready.
[Configure initramfs and install the boot files](doc/en/jupiter2-hardware-install.md#4-initramfsの設定と起動ファイルの配置)

<a id="measured-boot"></a>
<a id="310-measured-bootのビルド設定"></a>

### 3.10 Measured Boot build settings

In the standard Keystone+OP-TEE+fTPM+Linux IMA configuration, enable the Meassian Boot of the SPL and U-Boot body by default.
3.7 In the actual machine build procedure,`JUPITER2_MEASURED_BOOT` Unset `1` Use the following configurations to define each component:

| Build target | Optional to specify by default | RECRUIT |
| --- | --- | --- |
| FSBL(U-Boot SPL)・U-Boot body・integrated FIT | Builder `--spl-measurement-log`.U-Boot side `CONFIG_SPL_JUPITER2_MEASURED_BOOT=y` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `CONFIG_JUPITER2_LINUX_MEASURED_BOOT=y` GET IN | Create event log when SPL starts, and U-Boot will add the event before Linux starts via OpenSBI. |
| OP-TEE Core | `CFG_CORE_TPM_EVENT_LOG=y`、`CFG_K3_FSBL_EVENT_LOG=y` | Logs that OpenSBI has been confirmed are passed from protected areas to fTPM TA. |
| fTPM TA | `CFG_TA_MEASURED_BOOT=y`、`CFG_TA_EVENT_LOG_SIZE=8192` | Up to 8 KiB event log playback and reflect it on PCR of SHA-256 bank. |

Linux arguments at the time of actual launch `ima_ftpm=1 ima_hash=sha256` set IMA's SHA-256.
Create the corresponding FSBL, FIT, and fTPM TA in the same configuration and start with the steps in Chapter 4.

The following document shows the difference between the measured object, PCR assignment, upstream U-Boot, and the actual PCR measurement value in QEMU.
[Jupiter2 boot target and PCR assignment](doc/en/jupiter2-linux-measured-boot.md)

<a id="phase-deploy"></a>
<a id="4-フェーズ3実機への配置と起動確認"></a>

## 4. Phase 3: Deploy and verify on the board

Verify that the phase 1 backup is saved on the development PC. Deploy the
outputs listed in section 3.9 using the installation guide. After
deployment, continue to section 4.1 for USB RAM boot.
[Install on a Jupiter2 board](doc/en/jupiter2-hardware-install.md)

<a id="41-同梱fitでbianbuをusb-ram起動する"></a>

### 4.1 USB RAM-boot Bianbu using the combined FIT

Connect Jupiter2 UART and its **USB DRD Type-C port** to the USB transfer
PC. DRD means Dual-Role Data. Use the Type-C port in USB device mode with
a data cable for BootROM FDL and SPL fastboot.

If the build PC and USB transfer PC are separate, copy these two files
from section 3.7, step 3, into the same empty directory on the USB
transfer PC.

- `$OUT_RAM_BUNDLE/ram-boot-bundle.tar.gz`
- `$OUT_RAM_BUNDLE/ram-boot-bundle.tar.gz.sha256`

On the **USB transfer PC**, replace `$HOME/jupiter2-ram-boot` below with
the actual destination, verify the archive, and extract it.

```bash
cd "$HOME/jupiter2-ram-boot" &&
sha256sum -c ram-boot-bundle.tar.gz.sha256 &&
tar -xzf ram-boot-bundle.tar.gz &&
REL="$PWD/release"
```

If transferring directly from the build PC, set
`REL="$OUT_RAM_BOOT/release"` on that PC. Transfer the FSBL and the combined
Keystone + OP-TEE FIT from `$REL/images/` into board RAM using FDL and
fastboot. Both files must come from the same build.

In U-Boot over UART, load the new Linux Image, the early fTPM initrd, and
the Linux DTB that matches the FIT. Keep the existing console and rootfs
arguments and add `ima_ftpm=1 ima_hash=sha256`. The boot-command generator
adds these arguments by default when using the standard OP-TEE DTB name.
[USB RAM boot guide](doc/en/jupiter2-ram-boot-guide.md#ram-boot-start)

<a id="boot-pcr-ima-check"></a>
<a id="42-起動後の最初の試験pcrとlinux-imaを確認する"></a>

### 4.2 First boot test: Check PCRs and Linux IMA

After USB RAM boot, run these checks in Linux on the Jupiter2 board before
starting the Keystone samples.

```bash
cat /proc/cmdline
sudo dmesg | grep -Ei 'ima:|TPM-bypass'
sudo tpm2_pcrread -T device:/dev/tpmrm0 sha256:0,1,2,3,4,5,6,7,8,9,10
sudo head -n 10 /sys/kernel/security/ima/ascii_runtime_measurements
```

- **Early fTPM registration.** The command line includes
  `ima_ftpm=1 ima_hash=sha256`. The kernel log reports
  `fTPM preparation completed before IMA initialization`. Investigate
  fTPM registration if the log reports `TPM-bypass`.
- **Measured Boot.** In the standard configuration, SHA-256 PCRs 0, 1,
  8, and 9 are nonzero, while PCRs 2–7 are zero. A nonzero PCR 10 alone
  does not confirm replay of the boot measurement log.
- **Linux IMA.** The IMA log contains a `boot_aggregate` event for PCR 10,
  and PCR 10 is nonzero. To verify the exact value, replay the IMA
  events in order and compare the result with the reported PCR.

[Measured components and PCR assignments](doc/en/jupiter2-linux-measured-boot.md) ·
[Hardware boot and integration checks](doc/en/jupiter2-build-install-test.md#linux-imaとftpmの連携を確認する)

<a id="43-keystone-sampleを実行する"></a>

### 4.3 Run the Keystone samples

kernel release, online CPU, compatible driver on real-machine Linux `/dev/keystone_enclave` Check
[Keystone App Testing Procedure](doc/en/jupiter2-keystone-app-test.md)execute two hello types one by one with the direct command.
The following is the place of this time.

```text
/opt/keystone/6.18.3/hello.ke
/opt/keystone/6.18.3/hello-native.ke
```

Please note that there are no exceptions to the expected output/end code 0/DESTROY and SM/Linux for the app.
If you fail, save UART and dmesg,[Bulletin](doc/en/keystone-bug-report.md). . .
UTM Read 139[KSB-Series3](doc/en/jupiter2-utm-host-access-issue.md)See

<a id="44-keystoneのみをnorへ導入する場合"></a>

### 4.4 Install the Keystone-only configuration to NOR

Keystone only configuration is used to introduce the RAM and sample tests after success.
reconfirm the hash of the actual machine's capacity, backup, and final ITB,
[Chapter 8](doc/en/milkv-jupiter2-stack-install.md#8-ブートイメージの導入)Click on the button to read, read, and reboot.
It is not a procedure to apply the integrated FIT for RAM startup to NOR OpenSBI compartment.

<a id="45-各段階のrollbackとfdlリカバリー"></a>

### 4.5 Rollback and FDL recovery

If the test start fails, the original firmware and kernel/initrd/DTB and startup settings will be launched.
If you fail after NOR update, you can recover it using the original OpenSBI backup that you saved outside the actual machine.
[Chapter 10](doc/en/milkv-jupiter2-stack-install.md), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
[RAM start-up and FDL preparation](doc/en/jupiter2-ram-boot-procedure.md)If the recovery path is not activated, it is described.

<a id="rebuild"></a>
<a id="5-個別コンポーネントを修正した場合の再ビルド再配置"></a>

## 5. Rebuild and redeploy individual components

| Changes | Main build on development PC | After that work |
| --- | --- | --- |
| SM/OpenSBI | `make firmware JOBS=20` | Recreate RAM integrated FIT and retest on the same Linux. For QEMU `make install-opensbi` |
| OP-TEE Core | [Build a Core for real-world machines](doc/en/jupiter2-build-install-test.md#12-op-tee入り構成の共通準備) | Prepare the FIT included with the corresponding TA and retest |
| fTPM TA / supplicant | [Build of fTPM for real machine](doc/en/jupiter2-build-install-test.md#hardware-ftpm-build) | Re-create initrd for early registration and check PCR 10 |
| kernel/driver | `make keystone JOBS=20` | Re-send the corresponding Image/modules/driver and re-confirm initrd generation and temporary startup |
| SDK/Eyrie | `make samples JOBS=20` | Update two runtime profiles and package, and retest until OCALL and normal end |
| Sample App Only | `make -C samples` | Updated package. If you have already installed SDK/runtime |
| QEMU Model | `make qemu JOBS=20` | `make install-qemu` After retesting with existing configuration and change target configuration |

same for build and install `K3_BUILD_DIR`、`KEYSTONE_BUILD_DIR`、`PREFIX`..
`make install` will not automatically determine the freshness of the old commodities, so after the source change, execute it in the order of build→install.
Changes to build destinations, cleanups, and existing rootfs[make](doc/en/make-build-install.md), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
[QEMU Operation Procedure](doc/en/jupiter2-qemu-operations.md)See

<a id="status"></a>
<a id="6-既知の制約不具合検証状況"></a>

## 6. Known limitations, issues, and verification status

- On November 29, 2026, I confirmed the collaboration of Keystone, OP-TEE, fTPM, and Linux IMA by Bianbu of Pico-ITX real machine.
  On the source at the time of confirmation `Keystone-optee-ftpm-ima-integration-v0` I have a tag.
  [Bianbu Real-Time Check Record](doc/en/jupiter2-ftpm-ima-bianbu.md#bianbu-hardware-result)
- In the actual machine test by the test image and initramfs, the PCR 10 recalculation from the measurement digest matches the actual metering value.
  [Real-time test results in Image](doc/en/jupiter2-ftpm-ima-hardware-test.md#4-pico-itx実機の結果)
- The premature fTPM configuration for evaluation will lose the storage state of fTPM when restarted.
- In actual aircraft, U-Boot, UFS, and Linux are confirmed by the RAM startup route including the original version of the sales.
- After KSB’s KSB’s KSB’s KSB’s KSB’s KSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s GSB’s
  The same location of load access fault and ending 139 are reproduced in QEMU.
- This is not a full-sample and full verification suite, a modified version of the actual machine hello, DMA isolate, attestation/sealing.
- Difference with QEMU real machine[List of shortages of PMP, Propeller and Perioperative Equipment](doc/en/jupiter2-qemu-hardware-test-gaps.md)、
  Bug fixes and test ranges[Bulletin](doc/en/keystone-bug-report.md)See
- M_TIMER of Linux Sstc and SM[Collaborative method](doc/en/keystone-sstc-coexistence.md)..
  Do not confuse the policy to suppress the previous Sstc and the current implementation.

<a id="documents"></a>
<a id="7-詳細ドキュメント一覧"></a>

## 7. Detailed documentation

| RECRUIT | Docs |
| --- | --- |
| Build, output, install, variable | [Build and Place by make](doc/en/make-build-install.md) |
| UART connection and PC terminal setting | [UART Connection Procedure](doc/en/milkv-jupiter2-uart.md) |
| Recording actual machine information, CPU/memory | [Real-Time Survey](hardware/jupiter2/jupiter2-hardware-compatibility.md)、[Inventory](hardware/jupiter2/jupiter2-hardware-inventory.json) |
| Backup, Linux placement, NOR update, recovery | [Introductory instructions](doc/en/milkv-jupiter2-stack-install.md)、[OpenSBI Replacement Survey](doc/en/milkv-jupiter2-opensbi-replacement.md) |
| RAM startup operation and image creation | [RAM Startup Guide](doc/en/jupiter2-ram-boot-guide.md)、[Preparation and Judgment Procedure](doc/en/jupiter2-ram-boot-procedure.md) |
| Launched the original Linux from U-Boot which started RAM | [Twisting instructions for the Linux source](doc/en/jupiter2-vendor-linux-ram-boot.md) |
| FSBL/ESOS/RPMI | [RECRUIT](doc/en/jupiter2-reference-ram-boot-development.md)、[Test Procedure](doc/en/jupiter2-reference-ram-boot-tests.md) |
| Real machine hello test | [Keystone App Testing](doc/en/jupiter2-keystone-app-test.md) |
| QEMU/Bianbu | [QEMU Operation Procedure](doc/en/jupiter2-qemu-operations.md)、[Guest Commands](doc/en/keystone-guest-commands.md) |
| Relationship between samples and existing examples | [samples](samples/README.md)、[Integration Description](doc/en/keystone-examples-integration.md)、[Changes](doc/en/keystone-samples-change-review.md) |
| Verification and verification of real guest | [verification](verifications/README.md)、[QA Method](doc/en/keystone-verification-methods.md)、[Sample results](samples/results.md) |
| Mixed PMP, Particle Size, UTM Restoration | [16/32 PMP](doc/en/jupiter2-heterogeneous-pmp-plan.md)、[PMP Real-Time Survey](doc/en/jupiter2-pmp-granularity-issue.md)、[KSB-073](doc/en/jupiter2-utm-host-access-issue.md) |
| Reduced capacity, large capacity EPM, timer, reset | [Firm Size](doc/en/jupiter2-firmware-size-reduction.md)、[Large capacity EPM](doc/en/keystone-large-epm.md)、[Sstc Coexistence](doc/en/keystone-sstc-coexistence.md)、[system reset](doc/en/keystone-system-reset.md) |
| Eyrie/raw loader | [cumulative correction record](doc/en/keystone-cumulative-changes.md)、[Eyrie Entrance Problem](doc/en/keystone-eyrie-entry-build-id.md) |
| SBI 3001 | [Transplantation Plan](doc/en/keystone-sbi-3001-plan.md)、[3Mold design](doc/en/keystone-sbi-3001-three-backends.md)、[RECORD](doc/en/keystone-sbi-3001-implementation.md)、[Test](verifications/random/README.md) |
| attestation/sealing SBI 3002/3003 | [Common Plan](doc/en/keystone-sbi-3002-3003-joint-plan.md)、[3003 Plan](doc/en/keystone-sbi-3003-plan.md)、[RECORD](doc/en/keystone-sbi-3002-3003-implementation.md)、[Test](verifications/crypto/README.md) |
| Untransplanted function / OP-TEE do-it | [Transplantation Plan](doc/en/keystone-porting-plan.md)、[Keystone・OP-TEE](doc/en/keystone-optee-coexistence-design.md) |
| Bug tracking | [Bulletin](doc/en/keystone-bug-report.md) |

<a id="ベンチマーク技術仕様の資料"></a>

## Materials for sintering and technical specifications

| RECRUIT | RECRUIT |
| --- | --- |
| [Qwen llama-bench procedure](doc/en/llama-bench-jupiter2.md) | In the X100 of Jupiter2, execute Qwen thrust using the CPU/ CVV path. The measurement condition of one and eight cores is described. |
| [How to apply for Llama 2 7B](doc/en/llama-bench-4167-jupiter2.md) | llama.cpp: align with #4167 conditions to avoid prompting and generating the Tokens with F16, Q8_0, Q4_0. |
| [llama.cpp for A100/IME2](doc/en/llama-bench-a100-jupiter2.md) | This is the procedure to compare the IME2 route and X100 'V' route of A100 by building llama.cpp compatible with IME2. |
| [Source of technical specifications and comparison materials of Jupiter2](doc/en/milkv-jupiter2-specs-comparison-sources.md) | Jupiter2 is a survey record that summarizes the source of numbers and descriptions used by the slide. |
