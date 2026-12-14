**English** | [日本語](../ja/jupiter2-ram-boot-guide.md)

<a id="milk-v-jupiter2ramへ転送してlinuxを起動する手順"></a>

# Milk-V Jupiter2: How to transfer to RAM and start Linux

[Build Procedures for Real Machine](jupiter2-build-install-test.md#ram-boot-images)s
`FSBL.bin` After generating the integrated FIT, check the launch of the actual machine with this guide.
Use two files generated from the same build.
In the past, the original OpenSBI configuration confirmed manual transfer from USB and Linux launch on UFS.

<a id="ram-boot-start"></a>
<a id="起動手順の開始位置"></a>

## Start position of the start procedure

[Section 4.1 of the Propeller](../../README.md#41-同梱fitでbianbuをusb-ram起動する)If you come from,
UART and USB DRD Type-C connected PC `REL` Take over.
Attached PC configurations are already collated and deployed `release/` If you want to transfer directly from your PC for build `$OUT_RAM_BOOT/release/` . .
If you continue with another shell,`REL` . . . `release/` Set the absolute path of the
USB transfer PCs can use the included auxiliary scripts and manual commands.

```bash
FIT=ram-boot-keystone.itb
```

If you are testing with the seller OpenSBI `FIT=ram-boot-vendor.itb` ..
In the optional procedure to use scripts in the repository,`JUPITER2_ROOT` Set the absolute path of the repository root to.
First, check the file in the first section below and transfer FSBL and FIT to USB in the first section.
When U-Boot prompt is displayed in UART, start Linux in Section 4 to 5.

Parts terminal and UART terminal for PC operation. `boot-linux.cmd` UART U-Boot
Read the firmware to RAM and read the Linux kernel, initrd, and DTB from UFS.
This procedure is `fastboot flash`、`fastboot erase`、`saveenv` . . . . . . . .

<a id="1-uartusb接続と生成物の確認"></a>

## 1. UART/USB connection and confirmation of the product

[UART Connection Procedure](milkv-jupiter2-uart.md)According to PC side, 115200 baud, 8N1, no flow control.
Save all UART log. USB fastboot connects the DRD Type-C of Jupiter2 to PC with data cable.

Check the product on your PC.

```bash
cd "$REL"
sha256sum -c records/FSBL.bin.sha256
sha256sum -c "records/$FIT.sha256"
sha256sum -c records/host-tools.sha256
```

The image and actual machine are handled by manifest, fixed source difference, and this inspection record.
Do not apply to the combination of FSBL for the general another board or the other version of ESOS.

<a id="2-fsblをramへ転送するpc"></a>

## 2. Transfer FSBL to RAM (PC)

NEXT**Development PC Terminal**input directly. Do not run on UART terminal.
The working directory is specified at the beginning `$REL` . .
Completely disconnect Jupiter2 and press FDL button to start and release it.
Connect DRD Type-C to PC with data cable and wait for downloading ROM.

```bash
cd "$REL"
sha256sum -c records/FSBL.bin.sha256
sudo fastboot devices
```

Checksum is OK, so make sure that only one ROM fastboot device is displayed.
When downloading ROM, the serial number field is `????????????` and sometimes it is displayed.

```text
????????????	fastboot
```

If you do not see this, check FDL operation, DRD port, data cable, PC USB recognition.

FSBL logo.

```bash
sudo fastboot stage images/FSBL.bin
```

FSBL is executed when stage is successful.

```bash
sudo fastboot continue
```

Check your training and memory verify pass on UART.
After waiting for the USB device of ROM disappears and re-recognizing as SPL, proceed to the 3rd section.
If stage or program initialization fails, the log is saved to perform subsequent transfers.

<a id="3-統合fitをramへ転送するpc"></a>

## 3. Transfer Integrated FIT to RAM (PC)

Continue to**Development PC Terminal**executing.
This SPL serial is HW4MPK3321280144. In other actual machines, specify the actual metering of device.

```bash
cd "$REL"
sudo fastboot devices
sudo fastboot -s HW4MPK3321280144 getvar max-download-size
stat -c '%s bytes' "images/$FIT"
sha256sum -c "records/$FIT.sha256"
```

The maximum number of the transfer limit is 0x20000000(536870912 bytes, 512 MiB).
**Check the checksum is OK and forward the maximum reported in the stat size or higher.**
If you do not get the upper limit, the serial is not displayed, and the FIT is not fit, you will not go next.

```bash
sudo fastboot -s HW4MPK3321280144 stage "images/$FIT"
```

Once stage is successful, execute the integrated FIT.

```bash
sudo fastboot -s HW4MPK3321280144 continue
```

Watch UART after USB disappears. New pairs do not assume additional co-e to U-Boot.
Check the following with UART.

1. Both cores handshake acknowledged.
2. After passing to OpenSBI, U-Boot reached =>.
3. The input and output of U-Boot is serial.

After running Linux with Keystone SM, the app test is[Keystone App Testing Procedure](jupiter2-keystone-app-test.md)See.

This operation does not send flash/erase. It only uses USB command to save the firmware internally.
The builder does not guarantee the information of the program, and has disabled the FSBL update.
If you have written display in UART, you can also record the operation.
The PC log of the manual operation is left with the log storage function of the terminal. UART log is also saved separately.
Automatic operation assistance scripts that leave PC log are introduced in Section 6

<a id="coexistence-linux-boot"></a>
<a id="4-ufsと起動ファイルを確認するuart"></a>

## 4. Check UFS and startup files (UART)

USB transfer in the first section is complete and U-Boot is completed to UART `=>` When you see it, go ahead.
In the standard Keystone+OP-TEE configuration, check the Linux Image, initrd for fTPM and IMA, and DTB for Linux corresponding to the included FIT.
[Guide to Introduction of Real Machine](jupiter2-hardware-install.md#4-initramfsの設定と起動ファイルの配置)

NEXT**U-Boot Prompt for UART terminals (=>)**Enter directly to
Not running on Bash on the development PC.

```text
scsi scan
scsi info
```

Please note that the device name and capacity cannot be obtained and the description failure or UTP timeout is not available.
If it fails, it will save the log without repeating the slice.
After successful, check the partition and startup file.

```text
part list scsi 0
ls scsi 0:2 /
ls scsi 0:2 /spacemit/6.18.3-generic/
```

This model is YMTC YMUS8B5TH1A1C1, 119.1 GB, 0:1=ESP, 0: 2=bootfs, 0: 3=rootfs.
In the example of the standard configuration, you can use the bootfs `/Image-6.18.3-keystone`、`/initrd.img-6.18.3-ftpm-ima`、
`/spacemit/6.18.3-generic/k3-pico-itx-keystone-optee.dtb` Check
Partition Type: EFI is not specified in G-mount.
In the actual machine, it is matched with the part list and the file list.
Keystone・OP-TEE FIT `k3-pico-itx-keystone-optee.dtb` . . . . .
Check. Keystone only `k3-pico-itx-keystone.dtb` ..
This U-Boot ls specify a directory. The file-only read is confirmed by the success of the fifth section load.
If Image, initrd, DTB is pulled, go to Section 5. If you do not have enough, please place it on Linux.
Please start USB RAM with the same FSBL and FIT.
[Linux, initrd, and DTB](milkv-jupiter2-stack-install.md#6-新linuxとアプリを追加配置する)

<a id="5-linuxを一時起動するuartでコマンドを直接入力"></a>

## 5. Run Linux (directly input commands in UART)

NEXT**U-Boot Prompt for UART terminals (=>)**This is an example of this actual machine.
No need to execute command generation script on PC.
FIT for the FIT**5.1 and 5.2**Run and then proceed to 5.3.
If you are going from Section 4.1 of the 'Rate Me', use the standard configuration 5.1.

<a id="51-keystoneop-teeftpmima標準構成"></a>

### 5.1 Keystone+OP-TEE+fTPM+IMA (Standard Configuration)

Image for early fTPM registration and fTPM TA `tee-supplicant` Place initrd in the embedded.
Supports the same FIT `microsoft,ftpm` Specify the DTB for Linux.
[Initrd generation for early registration](jupiter2-ftpm-ima-bianbu.md#2-bianbuのinitramfsに早期起動処理を追加する) ·
[Linux DTB for Consolidation](jupiter2-build-install-test.md#optee-fit-build)

```text
setenv fdtfile k3-pico-itx-keystone-optee.dtb
setenv ramdisk_name initrd.img-6.18.3-ftpm-ima
setenv ima_args ima_ftpm=1 ima_hash=sha256
```

<a id="52-keystoneのみ"></a>

### 5.2 Keystone only

If you start with Keystone only FIT, use DTB for normal initrd and Keystone.
[Linux DTB for Keystone](milkv-jupiter2-stack-install.md#linux用dtbを配置する)

```text
setenv fdtfile k3-pico-itx-keystone.dtb
setenv ramdisk_name initrd.img-6.18.3
setenv ima_args
```

<a id="53-共通のlinux起動手順"></a>

### 5.3 Common Linux Startup Procedures

The following example shows the values that match the actual machine. `load scsi 0:2 ...` .. **`scsi 0:2`** , ,
`setenv bootargs` .. **`root=PARTUUID=73708e51-d3a9-4b6f-ab55-894cd1d8b4a0`** . .

| Configure | How to get and save |
| --- | --- |
| `load scsi 0:2 ...` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `scsi 0:2` | This is a bootfs specified by U-Boot.`0:2` is the second partition of SCSI device 0. This example is in Section 4 `scsi scan`、`part list scsi 0`、`ls scsi 0:2 /` This is the result of checking the image and initrd section. The result is left in the UART log that is saved on a USB transfer PC. `boot-mount.txt` : `/boot` The mount source is recorded. |
| `root=PARTUUID=...` | Linux `/` Specify the rootfs partition to be mounted as.In actual Linux `findmnt -no SOURCE /` Devices obtained from (e.g. `/dev/sda3`) corresponding lines `lsblk` Search by output. The result of collection is `root-mount.txt` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `partitions.txt` Saves to existing startup arguments `root=PARTUUID=...` If you have `cmdline.txt` but not. rootfs is `scsi 0:3` U-Boot `scsi scan` NEXT `part uuid scsi 0:3` But I'm sorry. |

For example:`findmnt -no SOURCE /` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `/dev/sda3` If you return
`lsblk -o PATH,PARTUUID,PARTLABEL,MOUNTPOINTS` Same as output `PATH` の行:`PARTUUID` Use column values.

```text
PATH           PARTUUID                             PARTLABEL MOUNTPOINTS
/dev/sda3      73708e51-d3a9-4b6f-ab55-894cd1d8b4a0 rootfs    /
```

If the arrow is collected in the arrow 2.2 of the arrow and is completed in arrow 2.4,`boot-mount.txt`、`root-mount.txt`、
`partitions.txt`、`cmdline.txt` already developed PC `hardware/jupiter2/captures/<採取ID>/` ..
In this stage, we will refer to the saved files.
[Result of the actual machine information collection of the sampling machine (Section 2.2)](../../README.md#22-導入前の実機情報を採取)

3 if the actual machine is different from the example `load` All bootfs specifications and `bootargs` update the rootfs PARTUUID.
**Check the success of each load, then proceed to next, and do not execute booti if it fails.**

```text
scsi scan
scsi info

setenv kernel_addr_r 0x140000000
setenv ramdisk_addr 0x130000000
setenv fdt_addr_r 0x138000000

setenv knl_name Image-6.18.3-keystone
setenv dtb_dir spacemit/6.18.3-generic

load scsi 0:2 ${kernel_addr_r} /${knl_name}

load scsi 0:2 ${ramdisk_addr} /${ramdisk_name}
setenv initrd_size ${filesize}

load scsi 0:2 ${fdt_addr_r} /${dtb_dir}/${fdtfile}

printenv kernel_addr_r ramdisk_addr initrd_size fdt_addr_r
printenv knl_name ramdisk_name dtb_dir fdtfile

setenv bootargs console=ttyS0,115200 earlycon=sbi root=PARTUUID=73708e51-d3a9-4b6f-ab55-894cd1d8b4a0 rootwait rw loglevel=8 ${ima_args}
```

If the FIT is included with Keystone and OP-TEE, execute the following after the DTB load has been successfully executed.
`/firmware/optee` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `compatible = "linaro,optee-tz"` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `mboxes`、
`/tpm` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `compatible = "microsoft,ftpm"` Check.

```text
fdt addr ${fdt_addr_r}
fdt print /firmware/optee
fdt print /tpm
printenv bootargs
```

Keystone only configuration `printenv bootargs` Run. Before starting Linux, check:

- Image, initrd, DTB `load` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`printenv` The file name matches the selected configuration.`initrd_size` is not read initrd `filesize` . .
- `bootargs` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `root=PARTUUID=...` but the rootfs partition has been confirmed above.
- In the standard configuration (Keystone+OP-TEE+fTPM+IMA),`bootargs` } else { `ima_ftpm=1` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `ima_hash=sha256` DTB `/firmware/optee` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `/tpm` Please check the above.

When you confirm `booti` Run Linux.

```text
booti ${kernel_addr_r} ${ramdisk_addr}:${initrd_size} ${fdt_addr_r}
```

save filesize to initrd_size on the load value of initrd. The filesize is updated with DTB load.
Since fdtfile is explicitly set, it is avoided by the error that only loads the directory as undefined.
This value is set to setenv directly, so you don't need to load/import of env_k3.txt.
**If you load env_k3.txt to 0x140000000 after kernel read, it overwrites the kernel head.**
Edit env_k3.txt and saveenv.

The load destination used is kernel=0x140000000, initrd=0x130000000, DTB=0x138000000.
U-Boot of fixed reference source is the kernel destination from the RAM base and Image text_offset that excluded the top 32 MiB.
This is usually 2 MiB offset 0x102200000, not the position to override the top execution area of ESOS.

Run on Linux after you go to the login screen.

```bash
uname -r
cat /proc/cmdline
cat /sys/devices/system/cpu/online
```

In the bundle configuration `0-15` OP-TEE driver initialization and
`/dev/tee*` check the generation of Keystone and OP-TEE.
[Keystone and OP-TEE testing on Linux](milkv-jupiter2-stack-install.md#実機linux上でkeystoneとop-teeをテストする)

Linux launch in the Seller OpenSBI was confirmed in the preliminary test.
Even if the image name is -keystone, kernel release is determined by build setting (this example is 6.18.3).
Start with the Seller OpenSBI and succeed in SM/Enclave.
Driver and hello test after Linux is launched in SM version[Keystone App Testing Procedure](jupiter2-keystone-app-test.md#6-ドライバーとhello二種を試験する実機linux)See.

<a id="6-操作補助スクリプトの紹介任意"></a>

## 6. Introduction of operation assistance script (optional)

Section 2 to Section 4 can be executed by directly entering the above command.
Tools/ram-boot.py is included to assist the same FSBL/FIT transfer.
The auxiliary script checks the image checksum, the number of ROM devices, SPL serial, and the transfer limit, and saves the PC log to logs/.
User shall confirm the arrival and the UFS confirmation in Section 4 of UART.

When using the new sampling:

```bash
python3 tools/ram-boot.py --phase fsbl --dry-run
python3 tools/ram-boot.py --phase fsbl --sudo
```

After confirming the completion of the program and the USB re-recognizing of SPL in UART:

```bash
python3 tools/ram-boot.py --phase fit --serial HW4MPK3321280144 --dry-run
python3 tools/ram-boot.py --phase fit --serial HW4MPK3321280144 --sudo
```

--dry-run simply inspects the image and displays the scheduled command, and does not execute the USB operation.

<a id="uart用linux起動コマンドの生成任意"></a>

### Create Linux startup command for UART (optional)

The command of Section 5 can be entered directly. If necessary, execute the following in the command line of the development PC.
You can generate text with the stop function when the same load fails. Linux does not start only with this PC operation.

```bash
python3 tools/ram-boot.py --phase linux \
  --kernel /Image-6.18.3-keystone \
  --initrd /initrd.img-6.18.3-ftpm-ima \
  --dtb /spacemit/6.18.3-generic/k3-pico-itx-keystone-optee.dtb \
  --root-partuuid 73708e51-d3a9-4b6f-ab55-894cd1d8b4a0 \
  --boot-partition 2 --output tools/boot-linux.cmd
cat tools/boot-linux.cmd
```

Specify the DTB name for the standard OP-TEE, and the generated `bootargs` } else { `ima_ftpm=1 ima_hash=sha256` . . .
In the configuration of Keystone only, change the initrd and DTB of the above example to the combination of Keystone in Section 5.
Check the generated time zone and paste it to U-Boot of UART. Do not run on Bash of PC.

<a id="既存releaseをそのまま使う場合"></a>

### When using existing sampling as it is

There is no tools/ on the previous version. You can use the updated Jupiter2 operation script without rebuilding.
Set the uterus to the absolute path of the existing uterus and run it on the development PC.

```bash
python3 "$JUPITER2_ROOT/scripts/run-jupiter2-ram-boot.py" \
  --release "$REL" --phase fsbl --sudo
python3 "$JUPITER2_ROOT/scripts/run-jupiter2-ram-boot.py" \
  --release "$REL" --phase fit --serial HW4MPK3321280144 --sudo
```

Check the completion of the second section and SPL re-recognizing while not bending two.
The same script can also be generated by the --phase command line.
The existing pod is reference builder, and requires record/manifest.json and image checksum.

<a id="7-失敗時と記録"></a>

## 7. Failure and Recording

If the PC fails, do not execute the following stage/coward. Store logs/ and records/.
In the failure of the UART side, the log from the start is saved as well as the last display.
Normally, if you start without the FDL by disconnecting the power, you can use the original startup route.
This is a RAM test destruction, not an operation to restore the changed permanent data.

| Stop position | Recording and Response |
| --- | --- |
| USB Unrecotyped | FDL/DRD/Cable, check the results of devices |
| sampling failure | Check input FSBL and log without advanced in another board setting |
| RCPU timeout | ELF entry and recordrcpu-elf.jsonCheck the consistency of SPL DT |
| OpenSBI output | Record/rpmi-contract.json and save real FIT |
| UFS Error | Save the scan without iterating |
| File loading failure | Check bootfs number, file name, and DTB. The generated text is not going to booti. |
| kernel panic/root mount failure | Check all the log, root PARTUUID, kernel/modules/initrd from booti |

<a id="8-ホスト試験と調査記録"></a>

## 8. Host Tests and Survey Records

The host recursive test is aggregated into a dedicated directory. The format test image created by the test is not transferred to the actual machine.

```bash
cd "$JUPITER2_ROOT"
# 完全なホスト試験には、通常依存に加えRISC-V対応LLVMが必要。
sudo apt-get install clang lld
bash scripts/tests/jupiter2-ram-boot/run-host-tests.sh
```

Check the FIT/ELF/DT generation/matching test and the Dry-run syntax of the operation script.
No USB or CPU/SBI/PMP. No actual machine transfer with new operation assistance tool.

Detailed research history[Development and Analysis](jupiter2-reference-ram-boot-development.md)、
[Step-by-Step Real-Time Recording and Test Procedures](jupiter2-reference-ram-boot-tests.md)、
[Disability Book](keystone-bug-report.md)See.

<a id="9-起動後にkeystoneとop-teeを試験する"></a>

## 9. Test Keystone and OP-TEE after startup

If you start with Keystone/OP-TEE bundled FIT, install it on Linux. `tools/run-hello.sh` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
OP-TEE TA. Pico-ITX `hello` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `hello-native` OP-TEE driver initialization
I confirm.[Keystone and OP-TEE testing on Linux](milkv-jupiter2-stack-install.md#実機linux上でkeystoneとop-teeをテストする)

<a id="販売元opensbiから始めるkeystone単独試験"></a>

### Keystone alone test starting with the Seller OpenSBI

Another step is that SM/Enclave is running when Linux was launched on the Seller OpenSBI.
DTB for Linux provided has a direct controller in the M-only mailbox page of SM.
[How to place DTB for Linux](milkv-jupiter2-stack-install.md#linux用dtbを配置する)alias DTB and
Check DT changes in the original version, then switch to SM-in OpenSBI and start the same Linux.
Then, verify driver, hello.ke, hello-native.ke in order.
Do not replace the original DTB or env_k3.txt, and do not proceed with PMP protection.
