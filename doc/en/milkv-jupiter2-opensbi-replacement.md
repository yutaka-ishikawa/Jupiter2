**English** | [日本語](../ja/milkv-jupiter2-opensbi-replacement.md)

<a id="milk-v-jupiter2edk2を維持したopensbiの置換手順"></a>

# Milk-V Jupiter2: OpenSBI replacement procedure that maintains EMK2

Created: 2026-11-11 (Japan time)

The introduction order including Linux, driver, and Eyrie apps is
[Software stack implementation procedure](milkv-jupiter2-stack-install.md)See

<a id="1-対象と検証範囲"></a>

## 1. Target and verification range

Sales `itb.tar.gz` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `bin.tar.gz` The configurations are for parsed. The actual machine is not written and started. This document is a procedure to confirm the actual machine's startup medium and placement, and does not guarantee the application of all shipment lots.

Existing `doc/` I checked the Markdown document. There is a calibration and build procedure of the actual machine, but there is no procedure for the replacement and recovery of OpenSBI alone.

Fedora’s K3 Pico-ITX materials are sold on the same board as SpacemiT K3 Pico-ITX and Milk-V Jupiter 2. However, the generation of real-machine revisions, storage and firmware are individually confirmed.[S1]

Purpose `opensbi` Area `fw_dynamic.itb` to replace only.`uboot` Area `edk2.itb` FSBL, bootinfo, ESOS, EC, and OS are not updated. EFuse operation is unnecessary.

<a id="このリポジトリのkeystone版に関する先決条件"></a>

## Keystone version of this repository

[Existing real-machine conformity survey](../../hardware/jupiter2/jupiter2-hardware-compatibility.md)aligned with Keystone `fw_dynamic.bin` 532,320 bytes, and the real machine NOR area is over 393,216 bytes.**The result cannot be used for the NOR-only replacement procedure of the book.** FIT makes it even bigger. Re-measuring the current build, and not writing Chapter 7 and Chapter 8 until the size reduction is completed. The efficacy of the area expansion and compression is another work including the neighboring placement and FSBL support.

Also, there are no unconfirmations of OpenSBI input DT, K3 override, X100/A100, PMP, Sstc, IPI, and RTI in the same survey. Even if you supplement the load format with this distribution analysis, you can check the actual compatibility of those.

Normal build of the repository is root `make opensbi JOBS=4`.The current Makefile is generated `.build-k3/firmware/build-opensbi-k3-keystone/platform/generic/firmware/`. This is the generation of OpenSBI+SM, not writing to the actual machine NOR.`make install-opensbi` also the host.[Build/install Description](make-build-install.md)See. This SM link process is not altered in general build example of Chapter 5.

FIT templates already exist [opensbi/platform/generic/spacemit/fw_dynamic.its](../../opensbi/platform/generic/spacemit/fw_dynamic.its) This format and key settings are matched. You can copy to the candidate directory.

<a id="2-添付ファイルから確認した構成"></a>

## 2. Configurations confirmed from attachments

The expected execution order is BootROM → FSBL (U-Boot SPL) → OpenSBI → E-FI → EFI loader → OS. FSBL loads OpenSBI and EK2 and aligns with the configuration that OpenSBI passes to the latter stage, but the actual load source and delivery are confirmed by UART log.

| RECRUIT | Attached values |
| --- | --- |
| OpenSBI FIT | `fw_dynamic.itb`、271,311 bytes |
| Internal body | `fw_dynamic.bin` 270,552 bytes |
| Load/Entry | `0x100000000` |
| FIT Main Unit | `/images/opensbi` |
| Body mount | CRC32、`ec98567e` |
| SHA-256 | `33072ac8216a74981ed36785a7d515f3c3cadcab3cef8d775972c28e2b9e6a9c` |
| E-mail: info@e-s.co.jp | `0x102000000` |
| UART DT Settings | `uart0:115200` |

The following two types of attachments are available. The JSON can not be judged only if the actual machine is used.

| Media/JSON | OpenSBI Start Offset | Area size |
| --- | --- | --- |
| SPI NOR／`partition_4M.json` | 1728 KiB = `0x1b0000` | 384 KiB = 393216 bytes |
| GPT block media/`partition_universal.json` | 7 MiB = `0x700000` | 1 MiB = 1048576 bytes |

Both `uboot` Partition `edk2.itb` Specify.`partition_flash.json` : `u-boot.itb` The other write configuration that is specified, and should not be applied to the UEFI maintenance.

`partition_4M.json` The flash volume is not determined from the name. The end of the attachment is reached 5.0625 MiB.

FSBL has two RSA-2048/SHA-256 signatures, and the file has been successfully verified with the public key. On the other hand, there is no signing node for subsequent FITs. Only this is not true for eFuse, for validation of actual machines, and UEFI Secure Boot.

<a id="3-作業前の準備"></a>

## 3. Pre-work preparation

Prepare a Linux host PC, a data-communicable USB cable, a power supply suitable for the substrate, and a UART console. The UART signal voltage and array are checked by the substrate material. The terminal is 115200/8N1, and flow control is not available.

Host-required commands:`fastboot`、`mkimage`、`dumpimage`、`dtc`,Python 3, if necessary, RSC-V cross compiler. Normally in De `fastboot u-boot-tools device-tree-compiler gcc-riscv64-linux-gnu` is applicable. Packages are introduced according to the host management procedure.

Create the following working directory to the host:

```sh
set -e
mkdir -p jupiter2-opensbi/original jupiter2-opensbi/candidate
cd jupiter2-opensbi
```

Same release of the seller `FSBL.bin`、`u-boot.itb`、`edk2.itb`、`fw_dynamic.itb`、`esos.itb` Full distribution archive, all kinds of bootinfo, JSON, if possible `original/` to store. U-Boot for writing on RAM is not EMK2 `u-boot.itb` necessary.

```sh
set -e
sha256sum original/* > original.sha256
dumpimage -l original/fw_dynamic.itb
```

<a id="4-実機の起動媒体と配置を確定しバックアップする"></a>

## 4. Defining and backing up the actual machine's startup and placement

Get the following on Linux. Save command output and UART log to host.

```sh
set -e
cat /proc/mtd
lsblk -o NAME,PATH,TYPE,SIZE,PARTLABEL,MOUNTPOINTS
cat /proc/cmdline
sudo dmesg > dmesg-before.txt
```

`opensbi` The MTD or GPT names are not currently used. They are matched with UART's FSBL load display, MTD offset, and startup media settings. If you have a copy on both SPI NOR and UFS, you will not write until you specify the copy you are using. Even if your OS root device is UFS, the firmware is NOR.

<a id="41-spi-norの場合"></a>

### 4.1 SPI NOR

`/proc/mtd` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `opensbi` Check and set the corresponding actual number. `N` replaces the actual number.

```sh
set -e
MTD_NAME=mtdN
cat /sys/class/mtd/"$MTD_NAME"/name
cat /sys/class/mtd/"$MTD_NAME"/type
cat /sys/class/mtd/"$MTD_NAME"/size
cat /sys/class/mtd/"$MTD_NAME"/erasesize
cat /sys/class/mtd/"$MTD_NAME"/offset
sudo dd if=/dev/"$MTD_NAME" of=opensbi-partition-before.bin bs=64K status=progress
sha256sum opensbi-partition-before.bin
```

`offset` In kernels that are not published, check from DT, start log, MTD placement. In this procedure, `type=nor` Start `0x1b0000` assumes size 393216. NAND does not apply this writing procedure. Copy the backup to the host and make sure the file size matches the entire area.

If possible, the entire NOR is also saved by the individual reading of all MTD partitions if the master device is published. If you use a writing Linux tool, `mtd-utils` necessary.

<a id="capture-opensbi-partition"></a>
<a id="opensbi区画の記録とバックアップ"></a>

### OpenSBI compartment recording and backup

Save Linux Settings `jupiter2-rollback-日時/`,
`opensbi-partition-info-日時/` Create and save OpenSBI section information, backup, checksum together.
NOR `mtd5` The procedure to read from Linux does not write to the compartment.
The actual starting source compartment is confirmed by the replacement procedure referred to in the previous section.

```bash
set -euo pipefail
OPENSBI_INFO="$INFO_DIR/opensbi-partition-info-$(date +%Y%m%d-%H%M%S)"
mkdir -m 700 "$OPENSBI_INFO"
MTD_NAME=mtd5
test "$(cat /sys/class/mtd/"$MTD_NAME"/name)" = opensbi
test "$(cat /sys/class/mtd/"$MTD_NAME"/type)" = nor

cat /proc/mtd > "$OPENSBI_INFO/proc-mtd.txt"
printf '%s\n' "$MTD_NAME" > "$OPENSBI_INFO/mtd-name.txt"
for field in name type size erasesize; do
    cat /sys/class/mtd/"$MTD_NAME"/"$field" > "$OPENSBI_INFO/$field.txt"
done
if test -r /sys/class/mtd/"$MTD_NAME"/offset; then
    cat /sys/class/mtd/"$MTD_NAME"/offset > "$OPENSBI_INFO/offset.txt"
fi

BACKUP="$OPENSBI_INFO/opensbi-partition-before.bin"
sudo dd if=/dev/"$MTD_NAME" of="$BACKUP" bs=64K status=progress
test "$(stat -c %s "$BACKUP")" -eq "$(cat "$OPENSBI_INFO/size.txt")"
(cd "$OPENSBI_INFO" && sha256sum opensbi-partition-before.bin) > "$BACKUP.sha256"
```

In this actual machine `opensbi-partition-before.bin` は393,216 bytes。
**After creating the file, copy the entire directory to the PC that is not working on the machine.**

```text
opensbi-partition-info-YYYYMMDD-HHMMSS/
    ├── opensbi-partition-before.bin
    ├── opensbi-partition-before.bin.sha256
    ├── proc-mtd.txt
    ├── mtd-name.txt
    ├── name.txt
    ├── type.txt
    ├── size.txt
    ├── erasesize.txt
    └── offset.txt    sysfsで取得できる場合だけ
```

[OpenSBI Recovery Instructions](#restore-stack-opensbi)..........................................................................................`OPENSBI_INFO` Use it as specified.
Do not re-create new directory or overwrite original backups with post-update compartments.
Check that you can access bootfs from recovery Linux before changing the start.
If Linux is not launched, it is to return the original setting from the usual shell of the same actual machine.

<a id="42-ufsなどgptブロック媒体の場合"></a>

### 4.2 For GPT block media such as UFS

`lsblk` and in the partition table `opensbi` Identify.`/dev/sda` No number is fixed. `sudo sfdisk --dump /dev/実際のディスク` Save

```sh
set -e
OPENSBI_DEV=/dev/disk/by-partlabel/opensbi
readlink -f "$OPENSBI_DEV"
sudo blockdev --getsize64 "$OPENSBI_DEV"
sudo dd if="$OPENSBI_DEV" of=opensbi-partition-before.bin bs=64K status=progress
sha256sum opensbi-partition-before.bin
```

If there are multiple partitions, by-partlabel is not used, and the disk identification information and PARTUUID is unique. The attachment is 1048576 in size and 7 MiB in start. Save the backup to the host.

<a id="43-既存ファイルとの対応確認"></a>

### 4.3 Checking for existing files

Backing up 271311 bytes from the seller `fw_dynamic.itb` compares the same or host.

```sh
set -e
cmp -n "$(stat -c %s original/fw_dynamic.itb)" \
    original/fw_dynamic.itb opensbi-partition-before.bin
```

If unmatched, there is a possibility of another release or another load source. We will not take out FIT from the existing area and analyze it, and proceed to replace until we confirm the same configuration.

<a id="5-交換用opensbi本体を用意する"></a>

## 5. Prepare the replacement OpenSBI body

First replacement uses the current Seller release and the K3 SDK OpenSBI source configuration toolchain. Save the source commit and change difference before building.

```sh
set -e
git rev-parse HEAD > opensbi-source-commit.txt
git diff > opensbi-local.patch
```

Prioritize it if the supported SDK build method is available. The general K3 build form is in the OpenSBI source directory.[S2]

```sh
set -e
make -j"$(nproc)" O=build-k3 \
    CROSS_COMPILE=riscv64-linux-gnu- \
    PLATFORM=generic PLATFORM_RISCV_ISA=rv64gc \
    FW_TEXT_START=0x100000000
```

`CROSS_COMPILE` can be replaced with the supported SDK tool chain prefix. This command does not support any OpenSBI source K3. It requires K3 compatibility, ESOS/RPMI integration, and compatibility with the kernel in use. The product is generated `build-k3/platform/generic/firmware/fw_dynamic.bin`。

For the upstream `spacemit-com/opensbi-upstream` There are examples of use, but the compatibility with the manufacturer’s own functions and the Vendor Kernel requires separate confirmation. [S3] The experiment using the upstream version is distinguished from the small changes in the same SDK.

Note that the problem that UART disappears. In the upper-fluided material for K3, it is compatible with UART DT that passes to OpenSBI. `spacemit,k1-uart`、`intel,xscale-uart`、`ns16550` The corresponding to this order is explained. The combination of the necessary DT and FSBL updates is not the scope of the OpenSBI substitute of this document.[S2]

<a id="6-添付と同じ単独fit形式へ包装する"></a>

## 6. Packaging to the same FIT format as attached

`fw_dynamic.bin` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `opensbi` Attached FSBL `fw_dynamic.itb` Make a corresponding SDK `fw_dynamic.its` If there is a template, it will prevail. If there is no, the following will be used according to the FIT configuration analyzed this time. `candidate/fw_dynamic.its` Save as

```dts
/dts-v1/;
/ {
    description = "Configuration to load OpenSBI before U-Boot";
    #address-cells = <2>;
    fit,fdt-list = "of-list";
    images {
        opensbi {
            description = "OpenSBI fw_dynamic Firmware";
            data = /incbin/("fw_dynamic.bin");
            type = "firmware";
            os = "opensbi";
            arch = "riscv";
            compression = "none";
            load = <0x1 0x0>;
            entry = <0x1 0x0>;
            hash-1 { algo = "crc32"; };
        };
    };
    configurations {
        default = "config_1";
        config_1 {
            description = "opensbi FIT config";
            firmware = "opensbi";
        };
    };
};
```

Copy the body on the host and make FIT. The following source paths are replaced by the actual builder:

```sh
set -e
cp /path/to/opensbi/build-k3/platform/generic/firmware/fw_dynamic.bin candidate/
(cd candidate && mkimage -f fw_dynamic.its fw_dynamic.itb)
dumpimage -l candidate/fw_dynamic.itb
dtc -I dtb -O dts candidate/fw_dynamic.itb -o candidate/fw_dynamic.generated.dts
sha256sum candidate/fw_dynamic.bin candidate/fw_dynamic.itb > candidate.sha256
```

Loading destination `0x100000000`,firmware `opensbi`,CRC. NOR requires that the entire ITB is 393216 bytes and 1048576 bytes in the UFS attachment.

The original OpenSBI is repacked with the same ITS and the same size of the package is checked to identify the match of the extractor. However, the consistency of the file is not proof of actual compatibility.

If you use the measured NOR capacity, you can use the actual machine build procedure. `--firmware-only` FIT can be packaged.
[Steps to packaging only FIT](jupiter2-build-install-test.md#nor-firmware-only)
After the production, re-confirm the capacity and SHA-256 with the actual machine, and then write the following documents only if the predetermined condition is met.

<a id="7-spi-norをfastbootで更新する主手順"></a>

## 7. Main steps to update SPI NOR with fastboot

This chapter is only available if the actual machine has confirmed to be launched with the attached NOR placement. Use Chapter 8 to start UFS.

<a id="71-bootromから書き込み用u-bootをram上に起動する"></a>

### 7.1 BootROM to launch U-Boot for writing on RAM

1. Reset or power while holding down the FDL button.
2. Release FDL and connect the type-C and host PC for the data specified in the guide. Separately secure the required power.
3. UART `ROM: usb download handler` Check.
4. Run the following on the host. [S1][S3]

```sh
set -e
fastboot devices
fastboot stage original/FSBL.bin
fastboot continue
```

After the initialization of the SPL in UART, wait for the USB to be re-recognized and execute the following. When multiple connections, each fastboot command is `-s シリアル番号` Specify.

```sh
set -e
fastboot stage original/u-boot.itb
fastboot continue
```

Make sure that U-Boot on RAM is subjected to fastboot requests. If you stop by a normal prompt, the corresponding bender U-Boot will `fastboot 0` . If the S2 command is not supported, write it.

`stage` is RAM transfer, and at this point there is no operation to replace the EK2 area with U-Boot.

<a id="72-nor配置の選択とopensbiだけの書き込み"></a>

### 7.2 Selecting NOR placement and writing only OpenSBI

Bender K3 `flash mtd` The JSON is used for the selection and setting of the actual machine. The JSON is not used for the purpose of re-division. [S2]

```sh
set -e
fastboot flash mtd original/partition_4M.json
fastboot getvar partition-size:opensbi
```

If the size inquiry is supported `0x60000`(393216). Unresponsive response is not a success in capacity verification. If you can not confirm the MTD placement of the actual machine acquired in advance and the media/placement of U-Boot selected on RAM, stop and consider using Chapter 8 Linux.

```sh
set -e
fastboot flash opensbi candidate/fw_dynamic.itb
```

`OKAY` Check.`uboot`、`fsbl`、`bootinfo`、`env`、`esos`、`mtd` The entire image and EC are not added.`mtd` JSON transfer to the above placement option only.

Fastboot does not assume readback to standard features. If you have the corresponding Linux/U-Boot readout function, it will match before restarting. If not, read back and confirm Chapter 9 after the next startup.

```sh
set -e
fastboot reboot
```

Save UART log from the power supply button.

<a id="8-実機linuxから対象領域だけ更新する代替手順"></a>

## 8. Alternative steps to update only the target area from real-machine Linux

Chapter 4: Identifies the source and target device, and the entire area backup is removed to the host. The following is run on Jupiter2 Linux. `candidate/fw_dynamic.itb` Transfer to the same host and SHA-256. Each block will stop when an error occurs.

<a id="81-spi-norflashcpを使用"></a>

### 8.1 SPI NOR: Use flashcp

`MTD_NAME=mtdN` The N is confirmed to be the real number. The MTD of the actual machine is NOR, and this area is OpenSBI.

```sh
set -e
MTD_NAME=mtdN
test "$(cat /sys/class/mtd/"$MTD_NAME"/name)" = opensbi
test "$(cat /sys/class/mtd/"$MTD_NAME"/type)" = nor
test "$(stat -c %s candidate/fw_dynamic.itb)" -le "$(cat /sys/class/mtd/"$MTD_NAME"/size)"
sudo flashcp -v candidate/fw_dynamic.itb /dev/"$MTD_NAME"
sync
```

MTD can not overwrite like normal filesystem,`dd` to delete and verify not directly written by `flashcp` use. If read-only, check the cause and do not force it off.

<a id="82-gptブロック媒体opensbiパーティションだけ書く"></a>

### 8.2 GPT block media: only opensbi partition

Please note that the following targets are the OpenSBI partitions used on the board. The entire disk and ESP are not specified.

```sh
set -e
OPENSBI_DEV=/dev/disk/by-partlabel/opensbi
test -b "$OPENSBI_DEV"
test "$(stat -c %s candidate/fw_dynamic.itb)" -le "$(sudo blockdev --getsize64 "$OPENSBI_DEV")"
sudo dd if=candidate/fw_dynamic.itb of="$OPENSBI_DEV" bs=64K conv=fsync,notrunc status=progress
sync
```

The above block is executed in Bash.`set -e` stops when the test fails. Do not write the subsequently until the cause is resolved when the error occurs.

<a id="keystone配布用bundleからspi-norを更新する"></a>

## Update SPI NOR from bundle for Keystone distribution

**Second stage. Maintain the new Linux and its startup settings that were confirmed in the first stage and update only OpenSBI+SM.**
The first step is to confirm the conformity of the actual machine of the firmware.
meets the requirements of this document.[Ex-OpenSBI Backup](#capture-opensbi-partition)and check the recovery method.

SPI NOR `mtd5` to the transferred bundle of ITB**How to write Linux directly from real machine**..
This command is not executed on the development PC or U-Boot prompt.
The OpenSBI loader used is the NOR section, and it is assumed that it is confirmed by UART log etc.
For updates `opensbi` U-Boot/EDK2 `uboot` FSBL, ESOS, env, and sections are not changed.

<a id="1-実機にflashcpを用意する"></a>

### 1 Prepare flashcp on the board

Bianbu `flashcp` If not, install mtd-utils on the board OS.

```bash
sudo apt-get update
sudo apt-get install -y mtd-utils
command -v flashcp
```

<a id="2-bundle内のitbと更新対象を確認する"></a>

### 2 Check the ITB and update targets in bundle

Transfer to real machine**`bundle/` After you have logged in**Run Next
`BUNDLE` The following firmware paths are to be the absolute path to another candidate directory
You don't need to copy it. Here you can use the usual bundle you used in the first step.

```bash
set -euo pipefail
BUNDLE=$(pwd -P)
test -f "$BUNDLE/kernelrelease.txt"
test -s "$BUNDLE/firmware/fw_dynamic.itb"
bash "$BUNDLE/tools/verify.sh"
test "$(uname -r)" = "$(cat "$BUNDLE/kernelrelease.txt")"

MTD_NAME=mtd5
cat /proc/mtd
test "$(cat /sys/class/mtd/"$MTD_NAME"/name)" = opensbi
test "$(cat /sys/class/mtd/"$MTD_NAME"/type)" = nor
test "$(cat /sys/class/mtd/"$MTD_NAME"/size)" -eq 393216
python3 "$BUNDLE/tools/check-capacity.py" \
    --image "$BUNDLE/firmware/fw_dynamic.itb" --mtd "$MTD_NAME"
```

What is actually done?**`$BUNDLE/firmware/fw_dynamic.itb`**。
`fw_dynamic.bin`、`bundle.tar.gz` Linux `Image` should not be written to OpenSBI compartment.
If the inspection fails, check the cause without doing any further.

<a id="3-元opensbiのバックアップを指定する"></a>

### 3 Specify the backup of the original OpenSBI

[Creed recording and backup](#capture-opensbi-partition)Created `opensbi-partition-info-日時/` Specify.
If you execute the following, ask the destination,**absolute path of the actual**Enter.
Specify the acquired original backup instead of creating a new empty directory.

```bash
read -r -p 'opensbi-partition-infoディレクトリの絶対パス: ' OPENSBI_INFO
test -d "$OPENSBI_INFO"
BACKUP="$OPENSBI_INFO/opensbi-partition-before.bin"
test -s "$BACKUP"
test "$(stat -c %s "$BACKUP")" -eq 393216
(cd "$OPENSBI_INFO" && sha256sum -c opensbi-partition-before.bin.sha256)
```

**Make sure that the entire directory is copied to the working PC outside the machine.**
FSBL and U-Boot etc. that can recover FDL with original firmware are also prepared on the PC side.
Not only can you read backups, but also check the actual recovery route and write it.

<a id="4-mtd5へ書き込み読み戻す"></a>

### 4 Write back to mtd5

This is the writing of the actual machine to NOR.
Run in the same Bash session that checked the above inspection and backup.

```bash
sudo flashcp -v "$BUNDLE/firmware/fw_dynamic.itb" /dev/"$MTD_NAME"
sync
```

`flashcp` deletes the required erasure block of the target NOR and writes and verifies it.
If the error is not restarted,[Original OpenSBI Recovery Instructions](#restore-stack-opensbi)Contact Us

Once successful, the entire compartment is read back to the file and the length of the ITB is matched with the original image.

```bash
READBACK=$(mktemp "$OPENSBI_INFO/opensbi-after-XXXXXX.bin")
sudo dd if=/dev/"$MTD_NAME" of="$READBACK" bs=64K status=progress
test "$(stat -c %s "$READBACK")" -eq "$(cat /sys/class/mtd/"$MTD_NAME"/size)"
cmp -n "$(stat -c %s "$BUNDLE/firmware/fw_dynamic.itb")" \
    "$BUNDLE/firmware/fw_dynamic.itb" "$READBACK"
sha256sum "$BUNDLE/firmware/fw_dynamic.itb" "$READBACK"
sync
```

`cmp` If the code 0 exit, the ITB part is the same.
The SHA-256 above is not the same because the entire compartment is read back to ITB.
Read File `opensbi-partition-info-日時/` Used as a record after writing.

**If the caller fails to write or collaborate, it will not be restarted.**
[Original OpenSBI Recovery Instructions](#restore-stack-opensbi)Follow the instructions to restore and read the original compartment from Linux.
Linux is running on RAM, but the contents of NOR are used next time it starts,
No resetting incomplete condition.

<a id="5-再起動し同じ新kernelで確認する"></a>

### 5 Reboot and check with the same new kernel

The call and readback match succeeded, and the UART terminal log is saved and restarted.

```bash
sudo reboot
```

In UART, the new OpenSBI unique build information, SM initialization, full hart, timer/IPI are matched.
The same SBI version does not make evidence that you are using new firmware.
Check the latest version of this new kernel when you reach Linux.

```bash
uname -r
# 今回の期待値：6.18.3
```

Normal operation is confirmed with the same kernel as the first stage.[Linux Stack](milkv-jupiter2-stack-install.md#9-実機での基本確認)Contact Us
If you have PMP/admission error or kernel startup failure,
[2nd stage rollback](#restore-stack-opensbi)でRevert to the original OpenSBI。
Recovers the same kernel to the state that operates on existing OpenSBI and investigates the cause of the new OpenSBI side.

<a id="9-読み戻しと動作確認"></a>

## 9. Readback and Checking

Read back the target area from Linux and compare the length of FIT. The following variables are actually the device you wrote.

```sh
set -e
# NOR例。GPTの場合はDEVICEを実際のopensbiブロックデバイスにする。
DEVICE=/dev/mtdN
sudo dd if="$DEVICE" of=opensbi-after.bin bs=64K status=progress
cmp -n "$(stat -c %s candidate/fw_dynamic.itb)" candidate/fw_dynamic.itb opensbi-after.bin
```

If you update on Linux, check the match and restart. If you update fastboot, run Linux again after launching.

Check the new OpenSBI version/specific build display, migration to EMK2, and OS start in UART. Also check CPU start, restart, power disconnect, storage, console, and virtualization and power saving. If you read back and match, you can't prove that the old OpenSBI in another medium has not been launched.

<a id="10-起動しない場合の復旧"></a>

## 10. Recovery when not starting

<a id="nor-fastboot経由"></a>

### NOR Fastboot

Enter BootROM mode again with FDL, and load the same source FSBL and U-Boot to RAM as in Section 7.1. Select the corresponding NOR placement and return the original OpenSBI.

```sh
set -e
fastboot flash mtd original/partition_4M.json
fastboot flash opensbi original/fw_dynamic.itb
fastboot reboot
```

If the original file and the actual machine backup were not matched, use the region backup of the actual machine that was saved first. The way to restore the entire area is to check the size limit and medium of the writing tool.

<a id="linuxが起動する場合"></a>

### Linux

NOR `flashcp -v opensbi-partition-before.bin /dev/実際のmtd番号`,GPT `dd if=opensbi-partition-before.bin of=実際のopensbiパーティション bs=64K conv=fsync,notrunc` return the original area and restart after reading confirmation.

<a id="gpt媒体でlinuxも起動しない場合"></a>

### Linux is not started in GPT media

Launch the recovery Linux that can recognize the same medium from USB, etc., and restore the original partition in the same way as PARTUUID. Make sure that you can read and write UFS from this recovery Linux beforehand. Use JSON for NOR instead of UFS recovery.

If you do not recognize USB with FDL, check the power supply, cable port, and button operation. Change FSBL or eFuse to try recovery.

<a id="restore-stack-opensbi"></a>
<a id="keystone配布用bundleを導入したnorを復旧する"></a>

### Recover NOR with bundle for Keystone distribution

Goal**New Linux + Original OpenSBI Verified in the First Stage**Back to Top
kernel `env_k3.txt` は、OpenSBI ward only。
If you select the old kernel, you can't solve the problem of new OpenSBI.

| When failed | RECRUIT |
| --- | --- |
| Stopped by capacitance inspection, etc., and not yet written | OpenSBI is the same as the new kernel+existing OpenSBI. |
| Linux is running though it failed to write/read/read | Restore the entire recessed original compartment without restarting and confirm the read-back match |
| Don’t reach Linux after restarting | Launched FSBL and U-Boot from FDL and restored the original OpenSBI |
| New Linux is launched but SM and hello fail | Save the log and restore the original OpenSBI if necessary. Do not rerun Enclave on the old firmware |

NOR `mtd5` Example of restoring from Linux.
The number is matched with the name/type/size each time, and the backup saved is the part of the section.

```bash
set -euo pipefail
# TIMESTAMPは区画バックアップで実際に作成したdirectory名の日時に置き換える
OPENSBI_INFO="$PWD/opensbi-partition-info-TIMESTAMP"
MTD_NAME=mtd5
BACKUP="$OPENSBI_INFO/opensbi-partition-before.bin"
test "$(cat /sys/class/mtd/"$MTD_NAME"/name)" = opensbi
test "$(cat /sys/class/mtd/"$MTD_NAME"/type)" = nor
test "$(stat -c %s "$BACKUP")" -eq "$(cat /sys/class/mtd/"$MTD_NAME"/size)"
# 保存時のSHA-256と一致することを確認してから復元する
(cd "$(dirname "$BACKUP")" && sha256sum -c "$(basename "$BACKUP").sha256")
sudo flashcp -v "$BACKUP" /dev/"$MTD_NAME"
READBACK=$(mktemp "$OPENSBI_INFO/opensbi-readback-XXXXXX.bin")
sudo dd if=/dev/"$MTD_NAME" of="$READBACK" bs=64K status=progress
sudo cmp "$BACKUP" "$READBACK"
sync
```

`OPENSBI_INFO` If the destination is different, specify the actual absolute path.
The read file remains in the same directory and can be used for recording the result.
Don't restart until the recovery and reading succeed. Use the recovery environment when an error occurs.
After restarting, check the original OpenSBI identification information and the new kernel start.

FDL procedure when Linux is not launched, and recovery if the in-use compartment is GPT
[Chapter 10 of OpenSBI Substitute Procedures](#10-起動しない場合の復旧)Follow us
Load FSBL/U-Boot to RAM for preserved real machine and use `opensbi` GET ONLY.
`uboot` The FSBL, ESOS, env, and section charts are not updated at once without changing the U-Boot or EDC2.

If you want to completely restore the state before the introduction, after confirming that you start normally with the original OpenSBI,
[Linux startup settings recovery](milkv-jupiter2-stack-install.md#第1段階のrollback)Go back to the original Linux specification.

<a id="11-根拠と実施上の境界"></a>

## 11. Base and boundary on implementation

- [S1] [Fedora：SpacemiT K3 Pico-ITX / Milk-V Jupiter 2](https://fedoraproject.org/wiki/Architectures/RISC-V/SpacemiT/K3-Pico-ITX) — An example of the same board description, RAM load, and fastboot update. The entire document assumes U-Boot operation, so all items are not applied to the UEFI machine.
- [S2] [SpacemiT Developer OpenSBI K3 v4 Posts](https://lists.infradead.org/pipermail/opensbi/2026-September/010600.html) — Fastboot update example for independent FIT, load destination, UART conditions, and OpenSBI. The actual test subject is COM260+ Upstream Linux, not the guarantee of the operation of this Jupiter2+EDK2 combination. This summary summarizes the required information.
- [S3] [U-Boot：SpacemiT K3 Pico-ITX](https://docs.u-boot.org/en/latest/board/spacemit/spacemit-pico-itx.html) — Upstream build and USB RAM start. This document includes OpenSBI `u-boot.itb` This is different from the original FIT configuration. It does not mix the generated product as it is.
- [S4] [Canonical K3 firmware writing script](https://github.com/canonical/spacemit-k3-flash-firmware/blob/main/flash-k3-firmware.sh) NOR `opensbi=fw_dynamic.itb` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `uboot=edk2.itb` ...
- [S5] [K3 Pico-ITX User Guide](https://docs.bit-brick.com/docs/k3_pico/pico_user_guide) — Button, USB connection, UART position.
- Local basis: Provided by users `itb.tar.gz` / `bin.tar.gz`.FIT configuration, placement, size, CRC, FSBL signatures are based on the analysis results of this conversation.

Before writing, the undetermined is the compatibility between the startup medium, the existing firmware version, and the new OpenSBI. When you can not confirm this, you can keep it by generating FIT, static inspection, and backup.
