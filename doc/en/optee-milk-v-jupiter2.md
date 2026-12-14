**English** | [日本語](../ja/optee-milk-v-jupiter2.md)

<a id="milk-v-jupiter2でop-teeを動かすための手順"></a>

# Milk-V Jupiter2

Date of Visit: 2026-11-10

<a id="対象と検証状況"></a>

## Target and Verification Status

SpacemiT K3 **Milk-V Jupiter2 SBC (Pico-ITX)**.Jupiter(K1/M1), Jupiter2 NX, Jupiter2 Dev Kit are distinguished.

This document is based on the source and hardware material of the public SDK. It is not valid for the actual machine to build, write, and start. It shows how to get SDK, confirm configuration, build, and verify after startup.**The Jupiter2-specific SPI NOR/UFS is not supported, so it is not possible to complete the actual machine update only with this document.** Resolve unconfirmation items in Section 6 and update them.

<a id="1-必要な変更"></a>

## 1. Changes Required

When installing from the normal version of firmware, you need to update to boot firmware for OP-TEE. It does not work by adding packages to Linux.

The public SDK combines the following:

| TEXT | RECRUIT |
| --- | --- |
| OP-TEE FSBL/SPL | `optee.itb` Initial bootloader to load |
| OpenSBI | Firmware required for TEE execution and isolation on M-mode side |
| OP-TEE U-Boot・DTB | TEE domain, device tree processing, startup settings |
| `optee.itb` | FIT image of OP-TEE |
| Linux・DTB | Sharing memory settings with Linux TEE drivers |
| libteec, tee-supplicant, TA, test app | TA Calls and Verifications from Linux |

SDK `k3_sec.config`:`CONFIG_SPACEMIT_SECURE_BOARD=y` SPI partition placement is also different from the normal version.`tee.bin` I don't use the method to write only.

<a id="2-ハードウェアと準備"></a>

## 2. Hardware and Preparation

**Jupiter2 SBC does not have SD/microSD slots.** The base is for SD to be launched on this board even if the SDK can generate SD image. USB card readers do not alter the boot ROM SD interface.

The storage of the Milk-V official specification is onboard UFS and M.2 NVMe. The Mik-V official Quick Start refers to the SpacemiT K3 Pico-ITX user guide. The method of OS introduction of the guide is written by Titan/fastboot via USB Type-C.

Include:

- Linux x86_64 build PC. Git, Google `repo` Make, available Docker environment.
- Fastboot environment that fits the writing tool Titan or S-series on the PC side.
- USB Type-C cable for data transfer, board power supply.
- USB-TTL adapter for serial log acquisition. See the material of the target substrate for voltage and TX/RX/GND.
- Current firmware, startup environment, backup and recovery images of the UFS data you need.

Normal Linux USB/NVMe boot and initial boot firmware update are another operation. Even if you change the boot manager of UEFI, it is not compatible with OP-TEE compatible firmware.

<a id="3-sdkを取得する"></a>

## 3. Get SDK

Run in a new working directory.

```bash
mkdir k3-optee
cd k3-optee

repo init \
  -u https://github.com/spacemit-com/manifests.git \
  -b main \
  -m k3-br-v1.0.y.xml
```

The remote of the public manifest is GitHub SSH format. If you do not use SSH authentication, change only the remote of the acquired manifest to the HTTPS.

```bash
sed -i 's|git@github.com:spacemit-com|https://github.com/spacemit-com|' \
  .repo/manifests/k3-br-v1.0.y.xml

repo sync -j8
repo manifest -r -o manifest-pinned.xml
```

`manifest-pinned.xml` saves to recreate.`k3-br-v1.0.y` is a branch that is updated and the content changes depending on the time of acquisition.

This manifest is `bsp-src/linux-6.18`、`bsp-src/opensbi`、`bsp-src/uboot-2022.10`、`bsp-src/optee_os` Include. Each component is obtained from the same manifest and is not mixed with another series of binary.

<a id="4-構成を確認してビルドする"></a>

## 4. Check and build configuration

Check the SDK root.

```bash
grep -E 'BR2_(TARGET_OPTEE_OS|PACKAGE_OPTEE|PACKAGE_SECURE_FIRMWARE|TARGET_UBOOT_NEEDS_OPTEE)' \
  buildroot-ext/configs/spacemit_k3_defconfig

cat bsp-src/uboot-2022.10/configs/k3_sec.config
```

The defconfig on the survey has the following configuration:

```text
BR2_TARGET_OPTEE_OS=y
BR2_TARGET_OPTEE_OS_PLATFORM="k3"
BR2_TARGET_OPTEE_OS_CORE_IMAGES="tee.bin"
BR2_PACKAGE_OPTEE_EXAMPLES=y
BR2_PACKAGE_OPTEE_TEST=y
BR2_PACKAGE_SECURE_FIRMWARE=y
BR2_TARGET_UBOOT_NEEDS_OPTEE_TEE=y
BR2_TARGET_UBOOT_NEEDS_OPTEE_TEE_BIN=y
```

Here `PLATFORM=k3` SpacemiT RSC-V transplant. For TI K3 `k3-am62x` Do not use the procedure.`local.mk` OP-TEE `bsp-src/optee_os` To overwrite the defconfig version string, do not judge it as the upstream version.

```bash
make k3-build
```

The public top level Makefile applies K3 defconfig in a normal new environment and builds it in a Docker build environment. If it fails, check the first error. Distinguished dependency, registry reach, disk space issues and source disassembly.

<a id="5-生成物を確認する"></a>

## 5. Check the product

```bash
ls -lh output/k3/images/sec/
ls -lh output/k3/images/*-sec.zip
```

| RECRUIT | s |
| --- | --- |
| `sec/tee.bin` | OP-TEE |
| `sec/optee.itb` | OP-TEE format |
| `sec/u-boot.itb` | `k3_sec.config` U-Boot |
| `sec/FSBL.bin` | Initial bootloader generated by OP-TEE configuration |
| `sec/env.bin` | Environmental data of OP-TEE configuration |
| `sec/uboot/*.dtb` | U-Boot DTB of secure configuration |
| `*-sec.zip` | Secure configuration firmware, shared OS files, partition definition |
| `*-sec-sdcard.img` | SDK for SD board. Not used in Jupiter2 SBC. |

`secure-firmware.mk` Normally after U-Boot builds the secure configuration, and the generated `images/sec/` GET TO `prepare_img.sh` ZIP of the secure configuration is generated separately. It is not possible to use the ZIP version.

Select the target ZIP and examine the contents. The following file name is replaced with the actual generation name.

```bash
unzip -l output/k3/images/Buildroot-k3-TIMESTAMP-sec.zip
```

`optee.itb`、`u-boot.itb`、`env.bin`、`factory/FSBL.bin`、`fw_dynamic.itb`、`partition_*.json` Include.**ZIP generation success does not guarantee writable and startup success to Jupiter2.**

<a id="6-実機へ書き込む前に確定すること"></a>

## 6. Make sure to write to the actual machine

Currently, the following response is not confirmed in Jupiter2. It is a residual work to confirm the writing command.

| RECRUIT | Determination destination and required results |
| --- | --- |
| Substrate revision and boot media | Current startup log, board material. FSBL/OpenSBI/U-Boot is either SPI NOR or UFS |
| SPI NOR/UFS | Determine the secure configuration SPL and the actual machine start path |
| Object partition definition | `flash_config/sec/partition_*.json` Determine the capacity and existing placement of the target media |
| Titan Settings | ZIP `fastboot.yaml` and whether the selected board or media is aligned |
| DTB Selection for Pico-ITX | Determine the actual aircraft revision of U-Boot board detection, DTB generated, and Jupiter2 |
| How to recover | Ensures the standard firmware and rewrite method and enables FDL to detect from PC |

SPI `k3_sec.config` Offset and block media `partition_universal.json` offset is different. Do not flush the latter value to SPI flash. Any fastboot partition name or `sf write` Do not execute by guessing the address.

After the Jupiter2-specific response has been confirmed, write the corresponding secure package with Titan/fastboot, check the normal end and turn on the power. Also, the handling of the normal version of the environment variable remains in the update procedure.

<a id="書き込みモードへ入る操作"></a>

### Input to write mode

The following operations can be checked by the K3 Pico-ITX guide:

1. Press and hold the FDL button on the power off.
2. Connect the power supply and release the FDL.
3. Connect the DRD Type-C port (No. 18 in the guide figure) to PC with data-enabled cable.
4. Check device recognition with Titan or Fastboot.

If power is supplied, the RST is shortened and the FDL is released. DRD Type-C is not a power supply input, so use another power input. Identify the actual product by the guide's connector diagram.

This operation is a way to move to write mode, not to specify the destination of the OP-TEE firmware.

<a id="7-起動後の動作確認"></a>

## 7. Checking operation after startup

Set the serial to 115200 baud and save the log from the power supply button. Check the log for OpenSBI, OP-TEE, U-Boot, and Linux. The order and the word depend on the SDK implementation.

Run on Linux.

```bash
uname -a
cat /proc/device-tree/model
dmesg | grep -Ei 'optee|tee|sbi'
ls -l /dev/tee*
pgrep -a tee-supplicant
command -v optee_example_hello_world
command -v xtest
```

`tee-supplicant` If not started, first check the OS service startup method. Manual verification executes the following with the necessary authority. Do not start double with the existing process.

```bash
tee-supplicant &
```

Then execute the TA call and test.

```bash
optee_example_hello_world
xtest
```

The condition of the pass must be confirmed that the initialization of OP-TEE is confirmed, that the Linux TEE device is available, and the Hello World TA call is successful.`xtest` The failure and skip are recorded individually and not confusing with all successes. The operation confirmation is not completed only if the device file exists.

| SYMPTOM | Main points |
| --- | --- |
| No OP-TEE startup log | FSBL/SPL, boot firmware, in separate media `optee.itb` Road Path |
| Linux is launched `/dev/tee*` No | Driver, compatible DTB, OpenSBI, secure U-Boot combination |
| Don't open TA | tee-supplicant, TA placement, libteec, TA development kit |
| Failed to initialize shared memory or domain | Determines whether the same SDK is generated or the PMP/IOPMP configuration matches the reservation memory |

<a id="8-評価用設定と製品用設定"></a>

## 8. Evaluation and Product Settings

K3 OP-TEE setting at the time of investigation `CFG_K3_HUK_ALLOW_UNFUSED=y` If you do not set eFuse, you can use the public development HUK. Even if you operate on the board, it is not possible to mean that you can protect the product-specific private key.

Verify the operation of OP-TEE and enable Secure Boot separately. This procedure does not write eFuse. When commercialization, it is designed separately for HK, TA signing key, encryption driver setting, storage protection, and boot verification.

<a id="参考資料"></a>

## RECRUIT

- [Milk-V Jupiter2](https://milkv.io/jupiter2)
- [Milk-V Jupiter2 Quick Start](https://milkv.io/docs/jupiter2/getting-started/quick-start)
- [K3 Pico-ITX User Guide (PDF)](https://cdn-resource.spacemit.com/file/product/K3/k3_pico_ug_en.pdf) — 2.3.2 Flashing Interface、3.1 OS Installation、3.2 Serial Debugging
- [HTML version of the guide](https://docs.bit-brick.com/docs/k3_pico/pico_user_guide)
- [K3 CoM260 OP-TEE compatible signage](https://www.spacemit.com/community/development-kit/k3-com260) — It does not mean the same board as Jupiter2
- [SDK manifest](https://github.com/spacemit-com/manifests/blob/main/k3-br-v1.0.y.xml)
- [Makefile for build](https://github.com/spacemit-com/scripts/blob/k3-br-v1.0.y/Makefile)
- [K3 Buildroot defconfig](https://github.com/spacemit-com/buildroot-ext/blob/k3-br-v1.0.y/configs/spacemit_k3_defconfig)
- [Specifying Local Sources](https://github.com/spacemit-com/buildroot-ext/blob/k3-br-v1.0.y/local.mk)
- [Secure-firmware](https://github.com/spacemit-com/buildroot-ext/blob/k3-br-v1.0.y/package/secure-firmware/secure-firmware.mk)
- [Secure image package processing](https://github.com/spacemit-com/buildroot-ext/blob/k3-br-v1.0.y/board/spacemit/k3/prepare_img.sh)
- [U-Boot secure configuration](https://github.com/spacemit-com/uboot-2022.10/blob/k3-br-v1.0.y/configs/k3_sec.config)
- [Secure configuration block media partition definition](https://github.com/spacemit-com/buildroot-ext/blob/k3-br-v1.0.y/board/spacemit/k3/flash_config/sec/partition_universal.json)
- [OP-TEE K3 setting](https://github.com/spacemit-com/optee_os/blob/k3-br-v1.0.y/core/arch/riscv/plat-k3/conf.mk)

The link is updated. The commits you used will be saved with the fixed manifest in Section 3.
