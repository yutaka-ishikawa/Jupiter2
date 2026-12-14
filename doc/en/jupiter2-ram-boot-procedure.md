**English** | [日本語](../ja/jupiter2-ram-boot-procedure.md)

<a id="milk-v-jupiter2opensbikeystone-smをramブートで確認する手順と実施計画"></a>

# Milk-V Jupiter2: How to check OpenSBI+Keystone SM with RAM boot and implement plan

Updated: 2026-11-21.**Current operation[RAM startup guide that confirms until Linux starts on actual machine](jupiter2-ram-boot-guide.md)See.**

This book will leave a plan to check and a record of the old method to pack the existing seller binary.
The current success path includes FSBL/U-Boot made from fixed reference sources and matching modifications of real ELF/RPMI.
Linux startup success was reported on the seller OpenSBI. Checking Keystone SM/Enclave execution is another stage.
The following unvalidation and stop conditions are recorded at each stage of the survey, and the latest operation and arrival judgment is preferred by the above guide.


<a id="実機で確認されたpmp停止と修正候補"></a>

## PMP stop and correction candidates confirmed by actual machine

OpenSBI+SM is launched in the actual machine log of 2026-11-21, but the 256-byte area of RTI doorbell is
4 I could not express KiB particle size PMP, and I stopped before moving to U-Boot. (KSB-05 5)
[Recording, Correcting, and RAM Retest Procedures](jupiter2-pmp-granularity-issue.md)See.
The candidate is for mailbox 0 to 3 pages for M-mode only.
The actual machine is not activated after the modification, and the first retest is to be left by the U-Boot.

<a id="1-目的と到達点"></a>

## 1. Purpose and Attention

Before rewriting the OpenSBI section of NOR, send the firmware to RAM with USB fastboot from the development PC and check the operation of OpenSBI+Keystone SM and Linux.

First, check the route of RAM startup with the Seller OpenSBI, and then replace the OpenSBI part to the development version. Linux uses the kernel already introduced, and then separates the problem of the startup method and the issue of SM.

This document shows the integration FIT creation tool and the plan to confirm the actual machine. The FSBL/U-Boot compatibility refurbishment, the actual build on the source firmware, and the actual machine operation are not implemented. The command is intended to embody the schedule, and it executes after meeting the start conditions of each stage.

RAM startup does not require the FIT integrated into the opensbi section of 384 KiB. Constraints are the maximum transfer limit, RAM placement, and load time.[Stacking Instructions](milkv-jupiter2-stack-install.md)Follow us

<a id="2-公開資料から分かったこと"></a>

## 2. What to do from public materials

| RECRUIT | Contents and Related Products |
| --- | --- |
| [Quick Start](https://milkv.io/docs/jupiter2/getting-started/quick-start) | K3 Pico-ITX |
| [K3 Pico-ITX User Guide](https://cdn-resource.spacemit.com/file/product/K3/k3_pico_ug_en.pdf) | V1.4, 2026-11-06. There is a FDL, RST, DRD Type-C connection and writing method in Section 3.1. You can not check the specific procedure of the new OpenSBI RAM test. |
| [SpacemiT Boot Development Guide](https://github.com/spacemit-com/docs-buildroot/blob/main/en/k3_buildroot/device/boot.md) | FSBL, U-Boot, stage, and start the fastboot environment for writing. OpenSBI update is described in flash. |
| [Milk-V Community Posts](https://community.milkv.io/t/jupiter-2-bootrom-and-booting-over-uart/3978/11) | Guide to RAM startup guide for firmware developers. Not official guaranteed steps. |
| [K3 Firmware Hacking and JTAG](https://github.com/ganboing/K3-Docs/blob/master/hacking/README.md) | The procedure to assemble and stage ESOS, including OpenSBI in the revised version U-Boot. The posted log is k3_com260_ifx, and is going to OpenSBI→S-mode U-Boot→G. It is not a record of passing this stack in Jupiter2. |
| [U-Boot](https://github.com/ganboing/u-boot-k3)...[ESOS Synthesizer](https://github.com/ganboing/u-boot-k3/blob/k3-ganboing/scripts/combine-esos.sh) | Candidates for comparison and transplantation. Fixed commit before use and check the difference between the source version. |

The source and binary of the public guide are not used unconditionally, and the differences between the board judgment, initialization of the program, and the startup route of Jupiter2 are checked. The branch of the reference is updated, so the referral commit is recorded at the time of implementation.

<a id="3-今回の実機で確認済みの情報"></a>

## 3. Information confirmed by this actual machine

| RECRUIT | Verified content |
| --- | --- |
| OS | Bianbu 4.0.4, Configuration to Launch U-Boot |
| Solder FSBL/U-Boot | UART display build 2022.10, 2026-04-30 |
| fastboot serial | Check the actual measurement of each stage with fastboot devices on your PC. In BootROM, there is a case where serial is not set. |
| U-Boot board display | spacemit k3 pico itx board |
| OpenStreetMap | mtd5、0x60000＝393216 bytes＝384 KiB |
| New Linux | /boot/Image-6.18.3-keystone. Modules are 6.18.3. |

The contents of the u-boot.itb solder by the dumpimage output provided by the user are as follows:

| TEXT | RECRUIT |
| --- | --- |
| Image 0 | U-Boot, 1326784 bytes, load=0x102000000, no entry display |
| Image 11 | fdt_11＝k3-pico-itx.dtb、60706 bytes |
| conf_11 | description＝k3-pico-itx、FDT＝fdt_11、loadables＝uboot |
| Default | conf_3＝k3_deb1 |
| OpenSBI | Not included |
| ESOS | Not included |

conf_11 is a candidate for the actual model display. However, since FSBL may select a configuration from EEPROM, etc., it does not change the default conf_3 immediately for the reason. Check the actual selected configuration with UART and source.

<a id="4-起動構成とram転送の意味"></a>

## 4. Meaning of startup configuration and RAM transfer

```text
BootROM：FDLでUSBダウンロード待機
  ↓ stage FSBL.bin → continue
FSBL（U-Boot SPL）：DDR初期化、FITの受信・展開、OpenSBIへの引渡し
  ↓ stage ram-boot-vendor.itb または ram-boot-keystone.itb → continue
RAM上の統合FIT
  ├── OpenSBI（販売元版、次に開発版＋SM）
  ├── S-modeで動くU-Boot
  ├── Jupiter2用DTB
  └── 対応するESOS等の追加ファームウェア
  ↓ OpenSBI → U-Boot → Linux
```

stage is a transfer to RAM, and it does not mean booting alone. FSBL cosplay is a next step start using the receiving FIT. On the other hand, it is not possible to stage fw_dynamic.itb from the beginning to fastboot of the boot, and cosplay is also suitable for the delivery process to the new OpenSBI.

OpenSBI requires DTB, the address and execution mode of the U-Boot to execute. It does not estimate the transfer of a single ITB, go to an optional address, and replace it with fastboot boot.

ram-boot-*.itb[build-jupiter2-ram-boot-image.py](../../scripts/build-jupiter2-ram-boot-image.py)''' is the integrated FIT. It is a separate from the existing bundle/firmware/fw_dynamic.itb, and it is not generated with build-jupiter2-install-image.py for installation. RAM scripts do not compile or transfer firmware.

<a id="5-開発pcでの準備と成果物の配置"></a>

## 5. Preparation and placement of results on the development PC

**The build-jupiter2-ram-boot-image.py of this document is executed on the development PC. It is not executed on the Jupiter2 actual machine.** public repository, hardware/jupiter2/vendor, and the source is also the directory on the development PC.

| RECRUIT | Where to execute |
| --- | --- |
| Build firmware, FIT generation, and confirm the product with dumpimage and sha256sum | Development PC Terminal |
| fastboot devices／stage／continue／getvar | The terminal of the development PC. Communication with the Jupiter2 real machine via USB. |
| U-Boot version/printenv/setenv, Linux activation and operation confirmation | Jupiter2. U-Boot operation is input from UART terminal of development PC. |

The generated script itself does not require connection to the actual machine. However, the maximum transfer limit specified as the argument and the value of the execution area are checked in advance. After the generation, the image is transferred from the development PC in Chapter 8 and it is started with the actual machine.

Example of Ubuntu/De-Series PC. No need to copy the PC tool to the actual machine.

```bash
sudo apt update
sudo apt install fastboot u-boot-tools device-tree-compiler lzop git \
  build-essential python3 bc bison flex libssl-dev dpkg-dev picocom
mkdir -p work/jupiter2-ram-boot/{original,source,build,records,logs}
```

This page is for transfer and analysis and general build dependence. It is used for cross compiler, sampling library, and FSBL packaging tools, and it is added by defining the value of the SDK commit to adopt in Chapter 6. It is not possible to reproduce the source FSBL by general compiler alone.

```text
work/jupiter2-ram-boot/
├── original/     販売元FSBL.bin、u-boot.itb、OpenSBI、ESOS、入手元の記録
├── source/       固定コミットのソース
├── build/        販売元版と開発版を分けたビルド出力
├── vendor-release/    スクリプトが作る販売元版（images/とrecords/）
├── keystone-release/  スクリプトが作るSM版（images/とrecords/）
├── records/      SHA-256、FIT一覧、DT情報、コンパイラー版、差分、判定結果
└── logs/         各段階のUARTログとPC側fastbootログ
```

The original name, URL, version, and date of acquisition are left to be used to specify the file's SHA-256. The source FSBL and U-Boot are not included in the existing Keystone bundle. OpenSBI and ESOS are prepared from the distribution corresponding to the original source configuration.

For analysis, you can extract the file from the source u-boot.itb. This is only the file operation on the PC. It is not complete by extracting these.

```bash
cd work/jupiter2-ram-boot
dumpimage -l original/u-boot.itb > records/vendor-uboot-fit.txt
dumpimage -T flat_dt -p 0 -o build/vendor-u-boot.bin original/u-boot.itb
dumpimage -T flat_dt -p 11 -o build/k3-pico-itx.dtb original/u-boot.itb
```

fw_dynamic.bin is a candidate for the execution binary stored in the integrated FIT, fw_dynamic.elf is saved as a symbol arrangement analysis. It is not scheduled to send ELF with fastboot. The single fw_dynamic.itb is saved as a result for NOR.

<a id="51-4つの入力引数ファイルの入手抽出と配置先"></a>

### 5.1 4 input arguments: get/extract files and place destinations

The following four arguments are the arguments to specify the file on the development PC. The file is not automatically downloaded to the path written in the command.

<a id="--fsbl販売元のfsblbinを用意する"></a>

#### --fsbl: Prepare FSBL.bin from the seller

This time, we use the source FSBL.bin for the actual machine which confirms the initialization of the program by transferring from FDL to RAM. The source is the source OS/firmware distribution package that extracted the file. The distribution is placed in factory/FSBL.bin etc., but check the actual location.

Copy the development PC to hardware/jupiter2/vendor/FSBL.bin and specify the distribution package name, version, get URL, SHA-256. It is not replaced by FSBL for another board or FSBL for just the reason. If FSBL is found to be necessary for RAM startup, use the build output that is determined in Chapter 6.

<a id="--uboot-itb販売元のu-bootitbを用意する"></a>

#### --uboot-itb: Prepare the u-boot.itb of the seller

After this time, I used u-boot.itb in the distribution package of the seller, which confirms the start of U-Boot. Copy to hardware/jupiter2/vendor/u-boot.itb of the development PC.

The dumpimage list provided includes the U-Boot body and multiple DTBs in this FIT, and conf_11 refers to k3-pico-itx. The script passes the entire FIT. You do not need to extract the U-Boot body to BIN in advance. However, the seller binary conforms to the S-mode launch via OpenSBI in Chapter 6.

<a id="--configuration-conf_11u-bootitbの構成一覧から名前を読み取る"></a>

#### --configuration conf_11: Read the name from the list of configurations of u-boot.itb

conf_11 is not extracted from the actual machine,**--a configuration node name stored in FIT passed to uboot-itb**. Run the following on the development PC.

```bash
# 開発PCのターミナルで、publicリポジトリのルートから実行する
dumpimage -l hardware/jupiter2/vendor/u-boot.itb
```

The list of the seller FIT provided this time was shown below.

```text
 Image 11 (fdt_11)
  Description:  k3-pico-itx.dtb
  ...
 Configuration 10 (conf_11)
  Description:  k3-pico-itx
  Kernel:       unavailable
  FDT:          fdt_11
  Loadables:    uboot
```

1. The list of Configuration items, the description searches for k3-pico-itx items corresponding to the actual board. This time, the model display of UART was also spacemit k3 pico itx board.
2. Configuration 10 (conf_11)**conf_11 in brackets**--configuration. 10 is a list number and is not a value specified as an argument.
3. Make sure that the FDT of the same item refers to fdt_11, and the description of the Image is k3-pico-itx.dtb, and Loadables refers to uboot.
4. Specify the description of the configuration itself to --board. This is why the combination is --configuration conf_11 --board k3-pico-itx.

**Image 11, Configuration 10, Configuration name conf_11, DTB image name fdt_11 are separate identifiers. Use the name in parentheses without guessing the name of the configuration from the number.** In the FIT version, you can see the configuration name and number, so check the u-boot.itb you actually type each time. Even if default is conf_3, you should not choose conf_3 for that reason. If you do not find the appropriate description, check the input FIT and board compatibility and proceed.

<a id="--esos-itb同じ販売元構成に対応するesositbを用意する"></a>

#### --esos-itb: Prepare esos.itb corresponding to the same source configuration

Copy the source OS/firmware distribution package to hardware/jupiter2/vendor/esos.itb on the development PC. If ESOS is distributed in a separate package, extract the version corresponding to the seller SDK/OS. Do not use the download URL of the separate version in the public guide unconditionally.

Run the following on the development PC and check the configuration name and loadables of ESOS. This seller ESOS is a common conf_dual configuration for all boards, not by board.

```bash
dumpimage -l hardware/jupiter2/vendor/esos.itb
```

The list of the 2026-04-30 version provided this time is the following configuration.

```text
Default Configuration: 'conf_dual'
Configuration 0 (conf_dual)
  Description: ESOS Dual Core Configuration
  Loadables: rcpu-data-null
             ...
             rcpu0-dtb-pico-itx
             rcpu1-dtb-pico-itx
             ...
             rcpu0-fw
             rcpu1-fw
```

For**--esos-configuration conf_dual**Specify the configuration name of the ESOS side, which is independent of -configuration conf_11. -board k3-pico-itx continues to be used for U-Boot inspections and does not change to ESOS.

This configuration has 27 loadables, and many are LZO compression. The script takes all 27 pieces including DTBs other than Pico-itx in the original order, and holds compression data and compression attributes. Do not draw DTBs randomly. Install lzop on the development PC to expand with the host lzop to find the size of the placement test.[SPL](https://github.com/spacemit-com/uboot-2022.10/blob/k3-br-v1.0.y/board/spacemit/k3/spl.c)The name of the original is also preserved for remoteproc/data processing by image name. It is necessary to respond to LZO deployment and ESOS initialization in real machine FSBL, and it is not confirmed only by succeeding in FIT generation.

In the other version, check the board fitment in the actual list and specify the configuration name. Only if you omit -esos-configuration, you will find the configuration that matches the --board exactly as usual. You will not automatically select conf_dual for the reason of default or only configuration.

<a id="--opensbi-bin配布fw_dynamicitbからfw_dynamicbinを抽出する"></a>

#### --opensbi-bin: extract fw_dynamic.bin from fw_dynamic.itb

The seller may not distribute fw_dynamic.bin alone. Develop fw_dynamic.itb of the distributor distribution package to hardware/jupiter2/vendor/fw_dynamic.itb of the PC, and extract the OpenSBI in the procedure of "when the seller distributes only fw_dynamic.itb" in Section 7.1.

Specify the extracted source/jupiter2/vendor/fw_dynamic.bin to -opensbi-bin. Change this argument to OpenSBI+SM fw_dynamic.bin built in this repository only when creating a SM version. It is not the input ITB name or ELF specification.

<a id="6-段階aソース差分と互換性を確認する"></a>

## 6. Phase A: Checking compatibility with source differences

This stage is done on the development PC. The result is a list of differences, adoption commits, build conditions, and RAM placement table.

1. Check the origin and base points of the S-S-S-S-S-S-S-S-S-S-S-S-Boot and fix each commit.
2. Compare the SPL’s fastboot reception, FIT deployment, and OpenSBI startup process. Use the FSBL for the first time in April or determine whether the FSBL is required. The FSBL is also a refurbishment version, so the compatibility of the original version is not confirmed.
3. Check how to handle OpenSBI as loadables, such as FIT firmware, U-Boot, and fw_dynamic_info, DTB, and the next step address delivery.
4. Check the setting of S-mode, board selection, normal startup and write-only fastboot of U-Boot.
5. Check the configuration, load destination, startup and initialization of ESOS boards, and interface with OpenSBI. The premise of the description matching of the public synthetic scripts is not applicable to this conf_dual type. In this script, specify the --esos-configuration conf_dual and make sure that all loadables are added to the integrated FIT.
6. Check the load/entry, size, DTB, deployment buffer, OpenSBI execution area, and duplicate SM booking area for each image. The top of the OpenSBI candidate is 0x100000000, the source U-Boot load is 0x102000000, but priority the source and the actual link result.
7. Check automatic storage of information, environment variables, EEPROMs, etc., and confirm how to stop by RAM test build. Leave the change location as difference.

The log before the actual machine has the following NOR writing by the seller U-Boot.

```text
save DDR training info
write 38912 byte to spinor @offset 65536
```

**Even if you use stage, the software you launched automatically saves to NOR. To make a trial that does not change NOR, you can stop this auto-save route in advance.** You can not judge whether you have written in the past by using the stage command.

Condition: You can explain the configuration for Jupiter2, the required additional firmware, the delivery method, the RAM placement, the transfer limit, and the automatic storage stop method. If not confirmed, proceed to the actual machine transfer and leave the result to record.

<a id="7-段階b販売元opensbiで統合fitを作成検査する"></a>

## 7. Stage B: Create and inspect the integrated FIT with the Seller OpenSBI

First, make a combination of the corresponding seller OpenSBI+U-Boot+DTB+ESOS, not including SM. The necessary modifications are limited to the difference of stage A.

The link specification of the public guide make k3_defconfig all and OpenSBI is reference information, and it is not the final step of this repository. Especially, the location of fw_dynamic.bin is confirmed by actual build output. The exact build command, the required FSBL packaging processing, and the adoption tool version are added to this chapter after step A is completed.

<a id="71-スクリプトに渡す入力"></a>

### 7.1 Input to the script

Run from the root of the repository. The required is the next four files that you have built. The name in the original is manually placed from the distribution that you have confirmed the response.

| OPTION | Input |
| --- | --- |
| --fsbl | 選定済みFSBL.bin.Each copy is not changed to compatible, packaging and packaging settings. |
| --uboot-itb | FIT for the seller, including U-Boot+DTB. This configuration is for the loadables U-Boot as in conf_11. If there is a need for the S-mode startup, the built FIT. |
| --esos-itb | The corresponding ESOS FIT. This time, we will specify -esos-configuration conf_dual. We will use one configuration that the description matches perfectly with -board only when omitted. |
| --opensbi-bin | 生のfw_dynamic.bin. BIN extracted from fw_dynamic.itb from the seller, then pass the BIN of the development version + SM. ELF and ITB itself are not passed. |

--configuration conf_11 and --board k3-pico-itx. Stop if the description of the U-Boot configuration is not matched. The output only leaves the selected configuration, and the default is the same configuration. The original FIT is not changed.

The ESOS is used to import all loadables after the test and maintain the original image name and order. The SPL is used to specify the rcpu0-fw/rcpu1-fw/rcpu-data-null, etc., so the ESOS does not rename. If the output is collided with the name of OpenSBI, it will stop. If the os is not set to U-Boot, u-boot will be set, and the entry will not be set to the original binary mode.

The scope of the response is the input value of FIT, Uncompressed U-Boot/DTB, Uncompressed or LZO (lzop), CRC32/SHA-1/SHA-256/SHA-384/SHA-512. It can be both inline data and ex. It stops the finished output if it is not specified in unknown format, sampling unmatched, or ESOS configuration.

<a id="販売元がfw_dynamicitbだけを配布している場合"></a>

### If the seller distributes only fw_dynamic.itb

**You do not need to get the source fw_dynamic.bin separately. You can extract and use OpenSBI BIN from the distributed fw_dynamic.itb.** All of the following are file operations on the development PC, and do not transfer or write to the actual machine.

First, place the corresponding fw_dynamic.itb as hardware/jupiter2/vendor/fw_dynamic.itb and check the contents in the root of the repository.

```bash
dumpimage -l hardware/jupiter2/vendor/fw_dynamic.itb
```

If Image 0 is OpenSBI's firmware, and Compression is uncompressed, retrieve the stored data.**-p 0 means Image 0.** If the actual OpenSBI is another Image number, specify the number. You can not specify the contents or number by the name of fw_dynamic.itb.

```bash
# 開発PCのターミナルで、publicリポジトリのルートから実行する
dumpimage -T flat_dt -p 0 \
  -o hardware/jupiter2/vendor/fw_dynamic.bin \
  hardware/jupiter2/vendor/fw_dynamic.itb
```

-T flat_dt defines the container format of FIT, and -o specify the destination of raw BIN extracted. It is not just a change operation. Image load/entry is also checked in the list, and this script is compatible with OpenSBI load destination (default 0x100000000). In different cases, it is recommended to review the placement in stage A and specify the address that is checked in -opensbi-load if necessary. If compressed, do not use this extraction example as it is, check the deployment method.

After extracting, the original ITB is also left, and both SHA-256 is saved with the record of the source.

```bash
mkdir -p work/jupiter2-ram-boot/records
sha256sum \
  hardware/jupiter2/vendor/fw_dynamic.itb \
  hardware/jupiter2/vendor/fw_dynamic.bin \
  > work/jupiter2-ram-boot/records/vendor-opensbi-files.sha256
```

-opensbi-bin is a fw_dynamic.bin created by this extraction. -opensbi-reserve-bytes cannot be determined only by BIN size. If you get the corresponding source of the seller, ELF/map, check the placement information etc... It is not handled by only extracting BIN from ITB but not checking the execution area.

<a id="72-転送上限とopensbi実行時領域を確認する"></a>

### 7.2 Check the transfer limit and OpenSBI execution area

Always pass two values to the script. No NOR capacity 393216 is used as the transfer limit.

- --max-download-bytes：**SPL Stage**The capacity of the fastboot reception buffer. Matches with the FSBL settings to be used. After starting the FSBL selected in Section 8.2, it may be possible to check the following getvar from the PC. It is distinguished from the BootsROM stage value. If it is not obtained, check from the source settings of the FSBL.
- --opensbi-reserve-bytes: The size from the load of OpenSBI to the end of the required execution area. It is determined by stage A, including ELF placement, BSS, heap, scr...

<a id="fdl起動からsplの受信容量を問い合わせるまで"></a>

#### From FDL start to SPL reception

**Start the actual machine with the FDL button, transfer and start FSBL to RAM, and then contact the capacity from the development PC. Perform before u-boot.itb.** In this confirmation, the FSBL.bin is not necessary for the integration FIT.

1. Open UART terminal on the development PC and save the actual machine's log.
2. If the actual machine is out of power, press the FDL button and turn on the power, and then release the FDL. If it is already powered, press the RST and release the FDL.
3. Connect the DRD Type-C port and the development PC with the data communication USB cable. The power supply to the actual machine is supplied separately.
4. **From the root of the public repository in the development PC terminal**Run Next

```bash
sudo fastboot devices
sudo fastboot stage hardware/jupiter2/vendor/FSBL.bin
sudo fastboot continue
```

The first fastboot devices make sure that the device is recognized. At this point, the bootROM is fastboot, and the SPL is still looking for. The stage of FSBL.bin is transferred to RAM and flash command is not used.

5. Check the U-Boot SPL startup and initialization completion of the program in UART. Wait until USB is re-recognized, and run the following on the development PC.

```bash
sudo fastboot devices
```

In this actual model, the following is displayed. The HW4MPK3321280144 of the uterus is serial. In another actual model, the serial displayed on the actual model is used.

```text
HW4MPK3321280144    fastboot
```

6. In the development PC, specify the serial to -s and query. It is not necessary to save to variables with read, and it is good to specify directly.

```bash
sudo fastboot -s HW4MPK3321280144 getvar max-download-size
```

The results of the inquiry on this actual machine are: 0x20000000 (536870912 bytes=512 MiB).

```text
max-download-size: 0x20000000
```

-max-download-bytes 0x20000000 is specified for this image generation script. If you change FSBL, please contact again and confirm that it is the FSBL phase value used.

**FDL is a fastboot of U-Boot after bootROM and FSBL is launched.** getvar is a contact for the capacity and is not an operation to retrieve the firmware. If an unresponsive error occurs, it is not substitute for other stages and check the receiving capacity from the source settings of FSBL.

If you just finish the process, save the log and turn off the power and start normally without holding FDL. If you do not change the permanent area, you will see the original starting path. You can check the condition of Chapter 6 for automatic storage of FSBL itself.

<a id="opensbi実行時領域実機の通常起動ログから確認する"></a>

#### OpenSBI executing area: check from the actual machine's normal startup log

-opensbi-reserve-bytes**OpenSBI launch log that is actually working**check. This is another value from the maximum transfer size obtained by fastboot getvar. It is not determined from the file size of Linux or the amount of free memory.

1. Open UART terminal on the development PC and save the log from the power on button to the file.
2. **Normally start the actual machine without holding FDL.** This will take the log of the current installed Seller OpenSBI. If you are restarting on Linux already running, start saving UART first.
3. OpenSBI banner, version, Build time, Platform Name and save the following items. Logs are added to the development PC work/jupiter2-ram-boot/logs.

```text
Firmware Base
Firmware Size
Firmware RW Offset
Firmware RW Size
Firmware Heap Offset
Firmware Heap Size
Firmware Scratch Size
```

4. **Check whether the OpenSBI of the log is the same build and the same actual machine configuration as the seller OpenSBI to enter the FIT for RAM.** Normally the launch log is the information of the version in NOR, and it does not prove the size of another distribution ITB or development version + SM. If the response cannot be confirmed, check the corresponding source / ELF/map and handle it not with the MiB confirmed.
5. Check how far the Firmware Size is included in the corresponding OpenSBI implementation. In the referenced Seller implementation, the fw_size containing the code data and BSS, and the HART stack/scr, and heap are displayed. Only the Heap hash is adopted, or the Scr, Size is simply not added once. If there is a SM-specific separate reservation area, check it separately.

Reference implementation:[Counting the domain at startup (fw_base.S)](https://github.com/spacemit-com/opensbi/blob/k3-br-v1.0.y/firmware/fw_base.S)、[sbi_init.c](https://github.com/spacemit-com/opensbi/blob/k3-br-v1.0.y/lib/sbi/sbi_init.c). If the vocational version is different, check the source of the version.

For example, the following calculation is shown in UART.**638 KB is an example of calculation, not the actual machine's measured value.**

```text
Firmware Base               : 0x100000000
Firmware Size               : 638 KB
```

The KB display of this implementation is a integer divided by 1024, and it is cut off the decimal part. 638×1024 is not the exact limit of the required amount, and it takes 1 KiB more caps as follows, and cuts up to 4 KiB units to compare. The following is done on the development PC. Change FIRMWARE_SIZE_KIB to the actual UART display.

```bash
python3 - <<'PY'
# UARTのFirmware SizeのKB表示。638は例なので実測値へ変更する。
FIRMWARE_SIZE_KIB = 638
# 手順書の候補値：1 MiB。これが計算した上限以上か調べる。
RESERVE_BYTES = 0x00100000
upper_bytes = (FIRMWARE_SIZE_KIB + 1) * 1024
required_bytes = (upper_bytes + 4095) // 4096 * 4096
print(f"表示から求めた保守的上限: {required_bytes} bytes ({required_bytes:#x})")
print(f"指定する実行時領域: {RESERVE_BYTES} bytes ({RESERVE_BYTES:#x})")
print("サイズ条件: OK" if RESERVE_BYTES >= required_bytes else "サイズ条件: 不足・要変更")
PY
```

The maximum number requested from the display is 655360 bytes (0xa0000), and is placed in the candidate value of the MiB. However, this is the same build size. The scope to be securing from the load is checked and adopted in Chapter 6. The Firmware Base is also compatible with the OpenSBI load destination of the FIT.

If the banner or firmware size is not available, you may not be able to get all the information before launching with dmesg on Linux. Check the setting of UART log and suppress the startup log, and check the corresponding source ELF/map if necessary. Do not replace the file length of BIN because it is not displayed.

The development version + SM does not use the measured value of the source version. Before starting the first RAM, the source of the candidate build and the amount required from ELF/map are calculated and the same UART item is collected and matched after the RAM is launched. Please check the execution area of the SM version that is not yet running from the seller OpenSBI that is currently running.

In the following example, the number is assigned to the shell variable directly. The number of thruths or decimals starting with 0x can be specified. The maximum transfer is actual metering, and the OpenSBI execution area is unconfirmed temporary value. Until the execution area is confirmed, the actual machine is not started.

<a id="73-販売元opensbiを含むイメージを生成する"></a>

### 7.3 Create image with the source OpenSBI

```bash
# 開発PCのターミナルで、publicリポジトリのルートから実行する
# SPLが実機で報告した最大転送サイズ：0x20000000＝512 MiB
SPL_DOWNLOAD_BYTES=0x20000000
# 販売元OpenSBIの実行時領域：0x00100000＝1 MiB（仮置き・未確認）
# BSS・heap・scratch等を含む必要量を確認し、不足する場合は変更する。
VENDOR_SBI_RESERVE_BYTES=0x00100000

python3 scripts/build-jupiter2-ram-boot-image.py \
  --fsbl hardware/jupiter2/vendor/FSBL.bin \
  --uboot-itb hardware/jupiter2/vendor/u-boot.itb \
  --esos-itb hardware/jupiter2/vendor/esos.itb \
  --opensbi-bin hardware/jupiter2/vendor/fw_dynamic.bin \
  --configuration conf_11 \
  --esos-configuration conf_dual \
  --board k3-pico-itx \
  --variant vendor \
  --opensbi-reserve-bytes "$VENDOR_SBI_RESERVE_BYTES" \
  --max-download-bytes "$SPL_DOWNLOAD_BYTES" \
  --output work/jupiter2-ram-boot/vendor-release
```

**The success of this command generates a copy of the following integration image and FSBL. The transfer, flash, and restart to the actual machine are not performed.** --output is specified as a directory that is not created. Use an alias when playing because it does not overwrite the existing output.

```text
work/jupiter2-ram-boot/vendor-release/
├── images/
│   ├── FSBL.bin
│   └── ram-boot-vendor.itb
└── records/
    ├── manifest.json
    ├── fit-list.txt
    ├── mkimage.txt
    ├── ram-boot.its
    ├── payload-*.bin
    ├── FSBL.bin.sha256
    └── ram-boot-vendor.itb.sha256
```

manifest.json defines input file name, SHA-256, payload, board, configuration, ESOS configuration name, description, selection, original loadables list, compression post size, post-development size, inspection target load area, specified limit, tool version, and unverified item. The absolute path and actual machine serial are not included. ram-boot.its and payload-*.bin are only two files in images that are sent to the actual machine.

```bash
cd work/jupiter2-ram-boot/vendor-release
sha256sum -c records/FSBL.bin.sha256
sha256sum -c records/ram-boot-vendor.itb.sha256
cat records/fit-list.txt
```

The script will define duplicates for the scope of the development of each load image (LZO actually expands) and the specified OpenSBI execution area. Reload the final FIT, check the matching between the full payload and the original data, and the SPL transfer limit. However, the ESOS remoteproc does not prove to be the BSS dynamic area such as ELF, DTB auto placement, transfer buffer, U-Boot, SM reservation area, FSBL compatibility, ESOS startup, and NOR auto-save. The manifest_verifiedware is false.

The host can be re-run. Use mkimage, dumpimage, and dtc. This is a file generation test, not a SBI or PMP operation test.

```bash
python3 scripts/tests/jupiter2-ram-boot/test_fit_packaging.py
```


<a id="74-数値とファイル名を直接指定する実行例"></a>

### 7.4 Example of executing the number and file name directly

The following is an example that contains all arguments without using interactive input or shell variables.**Both the original and SM versions run from the root of the public repository on the development PC at the terminal of the development PC. It is not a command to execute on the Jupiter2 actual machine.**

**The transfer limit 0x20000000(512 MiB) uses the value reported by this actual machine. On the other hand, the OpenSBI execution area 0x00 ounce (1 MiB) is still a description value and is not confirmed. The entire OpenSBI execution area is within 1 MiB, and it is used in Chapter 6 and 7.7.2, or it is actually changed to the required size.** The maximum transfer size and the success of FIT generation are not the ones that prove the success of the RAM placement or the actual machine launch.

| arrow | The value specified in this example | s |
| --- | --- | --- |
| --max-download-bytes | 0x20000000 | 536870912 bytes=512 MiB. The maximum transfer size reported by this actual machine. |
| --opensbi-reserve-bytes | 0x00100000 | 1048576 bytes=1 MiB. The execution area to ensure from the load of OpenSBI. |
| --configuration | conf_11 | This U-Boot FIT is compatible with k3-pico-itx. |
| --esos-configuration | conf_dual | ESOS FIT |
| --board | k3-pico-itx | The value required for U-Boot configuration description. ESOS is specified separately. |

<a id="販売元opensbi版"></a>

#### Solder OpenSBI

First, place the source file that confirms the response to original. OpenSBI puts the public fw_dynamic.itb and creates fw_dynamic.bin in the extraction procedure of section 7.1.

```text
hardware/jupiter2/vendor/
├── FSBL.bin
├── u-boot.itb
├── esos.itb
├── fw_dynamic.itb    配布された元ITB
└── fw_dynamic.bin    元ITBから抽出して作成するBIN
```

fw_dynamic.bin is the raw BIN of the Seller OpenSBI, prepared in the extraction above. It is not renamed fw_dynamic.itb. It is also recorded separately from the source of the file and SHA-256.

```bash
# 開発PCのターミナルで、publicリポジトリのルートから実行する
python3 scripts/build-jupiter2-ram-boot-image.py \
  --fsbl hardware/jupiter2/vendor/FSBL.bin \
  --uboot-itb hardware/jupiter2/vendor/u-boot.itb \
  --esos-itb hardware/jupiter2/vendor/esos.itb \
  --opensbi-bin hardware/jupiter2/vendor/fw_dynamic.bin \
  --configuration conf_11 \
  --esos-configuration conf_dual \
  --board k3-pico-itx \
  --variant vendor \
  --opensbi-reserve-bytes 0x00100000 \
  --max-download-bytes 0x20000000 \
  --output work/jupiter2-ram-boot/vendor-release
```

**success, work/jupiter2-ram-boot/vendor-nick/images/ram-boot-vendor.itb is created.** FSBL.bin is copied in the same images and the test result is output in the records. If the output destination is already open, it will stop, so if you are playing, change the -output to a new name such as the vendor- .-02.

The following is the confirmation after the generation from the repository root:

```bash
dumpimage -l work/jupiter2-ram-boot/vendor-release/images/ram-boot-vendor.itb
(
  cd work/jupiter2-ram-boot/vendor-release
  sha256sum -c records/FSBL.bin.sha256
  sha256sum -c records/ram-boot-vendor.itb.sha256
)
```

<a id="開発したopensbism版"></a>

#### OpenSBI+SM version

This is an example of changing the OpenSBI only to the development version of the standard builder.**Example of the number of SM version when all execution area is within 1 MiB**and do not use the value of the original version unconditionally.

```bash
# 開発PCのターミナルで、publicリポジトリのルートから実行する
python3 scripts/build-jupiter2-ram-boot-image.py \
  --fsbl hardware/jupiter2/vendor/FSBL.bin \
  --uboot-itb hardware/jupiter2/vendor/u-boot.itb \
  --esos-itb hardware/jupiter2/vendor/esos.itb \
  --opensbi-bin .build-k3/firmware/build-opensbi-k3-keystone/platform/generic/firmware/fw_dynamic.bin \
  --configuration conf_11 \
  --esos-configuration conf_dual \
  --board k3-pico-itx \
  --variant keystone \
  --opensbi-reserve-bytes 0x00100000 \
  --max-download-bytes 0x20000000 \
  --output work/jupiter2-ram-boot/keystone-release
```

When succeeding, work/jupiter2-ram-boot/keystone-sampling/images/ram-boot-keystone.itb is created. At this point, only image generation and inspection on PC, and transfer and launch to actual aircraft is done in separate steps in Chapter 8 and Chapter 9.

<a id="8-段階c販売元opensbiをram起動する"></a>

## 8. Stage C: Launch the RAM of the Seller OpenSBI

<a id="81-開始前"></a>

### 8.1 Before Starting

Stage A and B pass. UART[UART Connection Procedure](milkv-jupiter2-uart.md)Opens and starts logging. The current state and backup of the actual machine are[Chapter 5 of Stack Instructions](milkv-jupiter2-stack-install.md#5-実機の現状記録とバックアップ)Follow us

**After creating a backup, copy the entire directory to your PC.**

When you start Linux, you can write your OS to the usual file system. The purpose of the RAM test is to check the firmware without permanent update, and it is different from the full unprinted test for all storage.

<a id="82-fdlとfsbl"></a>

### 8.2 FDL and FSBL

1. Press FDL while saving UART log and hold the RST short and release the FDL.
2. Connect DRD Type-C with PC with USB cable for data communication.
3. Run the following on PC. The following relative path is the working directory of the generated work/jupiter2-ram-boot/vendor- .

```bash
sudo fastboot devices
sudo fastboot stage images/FSBL.bin
sudo fastboot continue
```

BootROM stage serial is not set. Do not connect multiple fastboot devices. In UART, confirm the start of FSBL and initialization of the program, and execute fastboot devices again on PC. Just wait for a fixed number of seconds and do not proceed next.

<a id="83-統合fit"></a>

### 8.3 FIT

Check and enter the serial of the re-recognized real machine with fastboot devices. Device specific number is not listed in this document.

```bash
sudo fastboot devices
read -r -p 'fastboot devicesで確認したserial: ' FASTBOOT_SERIAL
sudo fastboot -s "$FASTBOOT_SERIAL" stage images/ram-boot-vendor.itb
sudo fastboot -s "$FASTBOOT_SERIAL" continue
```

The public example is oem speed:super-speed, but this procedure is not required. Because the operation of the OEM environment variable was not supported in this binary, it does not guess the effectiveness of another OEM command.

Check the launch of the UART version, OpenSBI version, startup display, Next Address, Next Mode=S-mode, U-Boot. Stop autoboot from UART before going to Linux and check the version and startup settings.

```text
version
printenv bootcmd knl_name ramdisk_name dtb_dir
```

If U-Boot is in the fastboot wait for write, it will not be passed, and the log will be saved and the stage A will be displayed.

<a id="84-linuxの起動と合格条件"></a>

### 8.4 Linux launch and pass conditions

After confirming the existing normal start in the seller OpenSBI, specify the newly deployed kernel temporarily and confirm it. Pre-confirm the presence of initrd and the compatibility of DTB. The example is:

```text
setenv knl_name Image-6.18.3-keystone
setenv ramdisk_name initrd.img-6.18.3
setenv dtb_dir spacemit/6.18.3-generic
printenv knl_name ramdisk_name dtb_dir
```

dtb_dir is an example of continuing to use existing DTB, and it does not guess the DTB directory from the module name 6.18.3. The DTB for U-Boot and the DTB for Linux are specified separately. The response to reloading initrd and bootcmd env_k3.txt is[Chapter 6 and 7 of the Stack Instructions](milkv-jupiter2-stack-install.md#6-新linuxとアプリを追加配置する)check. After determining the startup path that bootcmd is not overwritten by reloading, start Linux.

This test does not edit env_k3.txt and does not run saveenv.

The conditions of the pass are not included in the S-mode U-Boot via the Seller OpenSBI, DTB, Linux login, expected uname -r, the required CPU online state, the storage network operation, and automatic NOR storage. Record normal startup records without transferring the external public example 16 HART etc. to the actual aircraft's expected value. The seller OpenSBI does not require the Enclave operation.

<a id="9-段階d開発したopensbismへ差し替える"></a>

## 9. Stage D: Switch to OpenSBI+SM developed

After passing the stage C,

1. Repositivity[Chapter 3 of Stack Instructions](milkv-jupiter2-stack-install.md#3-開発ホストで候補をビルドする)Create OpenSBI+SM and save BIN, ELF, configuration and build records.
2. Initialize real K3, collaborate with SBI and ESOS, and check the difference between the original version of the SM PMP and reservation area. The build success of QEMU setting is not the basis of actual compatibility.
3. Use the same U-Boot, DTB, ESOS and FSBL as Stage B to create keystone- s/images/ram-boot-keystone.itb by re-examineing the RAM placement, including the modified OpenSBI execution area.
4. The same FDL procedure as step C is done from the beginning and the last transfer FIT is changed to ram-boot-keystone.itb. It is not used to add OpenSBI to the booted U-Boot.
5. Identify, initialize, and migrate to S-mode with OpenSBI. Launch the same new Linux and install kernel log, CPU, network, etc. on the source version.
6. Run two types of hello, which are included after checking the exact driver, runtime, and app. Use the deployed bundle as a working directory using sudo bash tools/run-hello.sh. If it fails, leave the log and stop.
7. Performs necessary verification. Do not pass Enclave behavior only by compiling on hosts, generating FITs, and displaying banners on OpenSBI.

<a id="開発版smの生成例"></a>

### Example of development + SM generation

Run in the root of the repository. SPL_DOWNLOAD_BYTES uses the values confirmed in clause 7.3. The path to OpenSBI BIN is an example of the standard build destination, and the actual output destination is specified if the change occurs.

```bash
read -r -p '確認済みSM版OpenSBI実行時領域(bytes): ' KEYSTONE_SBI_RESERVE_BYTES

python3 scripts/build-jupiter2-ram-boot-image.py \
  --fsbl hardware/jupiter2/vendor/FSBL.bin \
  --uboot-itb hardware/jupiter2/vendor/u-boot.itb \
  --esos-itb hardware/jupiter2/vendor/esos.itb \
  --opensbi-bin .build-k3/firmware/build-opensbi-k3-keystone/platform/generic/firmware/fw_dynamic.bin \
  --configuration conf_11 \
  --esos-configuration conf_dual \
  --board k3-pico-itx \
  --variant keystone \
  --opensbi-reserve-bytes "$KEYSTONE_SBI_RESERVE_BYTES" \
  --max-download-bytes "$SPL_DOWNLOAD_BYTES" \
  --output work/jupiter2-ram-boot/keystone-release
```

The output configuration is the same as the source version of the product, and the FIT name is ram-boot-keystone.itb. The working directory for the first step is keystone-oriented. Resuming FSBL from stage, the integrated FIT is set to images/ram-boot-keystone.itb. The original and SM version of manifest also confirms that the input SHA-256 other than OpenSBI is matched.

<a id="10-失敗時の停止復帰方法"></a>

## 10. How to stop and return when failing

| Failed Stage | RECRUIT |
| --- | --- |
| PC build and FIT inspection | No transfer to the actual machine, and then specify the difference between input and input. |
| BootROM does not have USB | Check USB recognition for power supply, FDL operation, DRD port, data cable, PC. |
| Failed to initialize the program with FSBL | Save the log and turn off the power, and return to the FSBL. Do not try setting of the board separately. |
| FIT Integration and OpenSBI | Prepare the saved FIT. Check the destination, selection configuration, ESOS, and delivery information. |
| Stop/fastboot standby with U-Boot | Let’s see the mode and start of U-Boot in step A. Don’t try to solve it with NOR update. |
| Linux not started | Check the log with the temporary specified kernel, initrd, and Linux DTB. In SM version, first compare it back to the integration FIT of the Seller OpenSBI. |
| SM/Enclave fails | Stops the new Enclave execution and returns the Seller OpenSBI integration FIT or normal startup after saving the log. |

If UART does not respond, save the log and power it. If you turn on the power normally without holding FDL, you can use the original startup path if you do not change the standing firmware and startup setting. If you do not wait for USB download, check the state of the FDL button.

This is a return to destroy the test contents on RAM, not the data written to NOR. If the automatic storage is observed, the location is identified. It is not handled to return the information etc. that is written only by the original OpenSBI compartment backup. Recovery when permanent change is required is another[Chapter 10 of Stack Instructions](milkv-jupiter2-stack-install.md#10-復旧と正式採用)Follow us

This document does not include editing fastboot flash, erase, saveenv, sf write, flashcp, and env_k3.txt.

<a id="11-各段階で残す記録と次の作業"></a>

## 11. Records and work left at each stage

| TEAM | Review | Next Related Terms |
| --- | --- | --- |
| A: Compatibility Study | Fixed commit, source difference, configuration selection, FSBL acquisition, RAM placement, automatic preservation stop method | Changes and conditions required for startup |
| B: FIT for Sale | SHA-256, FIT, image extraction comparison of build records, input and output | Check the correct board configuration and full image reference, placement, and transfer limit |
| C: Launch of the original RAM | PC log, all UART log, Linux status, difference between normal startup | RAM start path is working before re-switching to new OpenSBI |
| D：OpenSBI＋SM | Same recording and SM initialization, hello, etc. | Check the basic functions of the actual machine and the required Enclave operation |

UFS communication failure is reported by launching the original version and development version of RAM. Next, make the modified version of FSBL and U-Boot in pairs
[Analysis and development procedure of reference implementation](jupiter2-reference-ram-boot-development.md), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
[Test Procedure](jupiter2-reference-ram-boot-tests.md)Follow us
Do not mix the output of the packager of the book using the existing seller FSBL and the reference builder to build new pairs.
The success of UFS enumeration and non-writing to NOR are not verified.
