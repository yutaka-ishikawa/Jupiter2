**English** | [日本語](../ja/jupiter2-reference-ram-boot-tests.md)

<a id="jupiter2参照ram起動-検査と実機テスト手順"></a>

# Jupiter2 Reference RAM Startup: Inspection and Testing Procedures

**Latest operation procedure[RAM Startup Guide](jupiter2-ram-boot-guide.md). . . .**
This document will leave the results and detailed confirmation procedure for each investigation. The final result after Linux startup is verse 16.
The host test has scripts/tests/jupiter2-ram-boot/ and the first comment and the purpose of the test is described in the README.

<a id="1-試験対象と判定の分離"></a>

## 1. Separation of test target and judgment

[Analysis and Build Procedures](jupiter2-reference-ram-boot-development.md)The new FSBL and ESOS integrated FIT are tested in pairs. This purpose is to establish UFS enumeration by the Seller OpenSBI. It does not mix new integration FIT with old FSBL. The success of the host inspection and the actual machine start pass are recorded separately.

Review the version of Pico DT, SPL 's ''' '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '

<a id="2-開発pcの検査"></a>

## 2. PC Inspection

Run in the public repository root.

```bash
python3 -m py_compile scripts/build-jupiter2-reference-ram-boot.py \
  scripts/build-jupiter2-ram-boot-image.py
python3 scripts/tests/jupiter2-ram-boot/test_fit_packaging.py
```

FIT is made with actual dtc/mkimage/dumpimage/lzop, and inspects external data format, all 27 ESOS loadables, duplicates, permanent corruption, reference layout, embedded OpenSBI mismatch after LZO deployment. This is a host packing test, not a pseudo-test for CPU or PMP.

Check the generated product after the build success.

```bash
cd work/jupiter2-ram-boot/reference-vendor/release
sha256sum -c records/FSBL.bin.sha256
sha256sum -c records/ram-boot-vendor.itb.sha256
dumpimage -l images/ram-boot-vendor.itb
cat ../records/build-manifest.json
cat ../records/uboot.config
cat records/manifest.json
```

Make sure that all the loadables of conf_dual are the same order, including the description=k3-pico-itx of conf_11, the beginning of loadables = opensbi, uboot, and the selected conf_dual.`hardware_verified:false` is false after host inspection.

FSBL inspection confirms the size of the magic/version/non-secure setting of the AIHD header and the size of the CRC and SPL payload, CRC and the tail length of the ROM wrapper. It does not authenticate the reliability and compatibility of the signature. It does not confuse the FSBL size limit of USB transfer limit 0x20000000 and ROM.

<a id="3-通常起動の比較ログ"></a>

## 3. Comparison Logs for Normal Startups

Start from full power disconnection without holding FDL. If you can save UART log and stop it with normal U-Boot, execute the following once. Do not save existing OS or startup settings.

```text
version
scsi scan
scsi info
```

If the same UIC_ERROR is normally launched, it will not continue to investigate only RAM integrated FIT. Normally, it will be fixed whether UFS is visible. It will not be handled successfully again by the seller and development version of RAM start failure reported.

<a id="4-販売元opensbiを使う新しい対でram起動"></a>

## 4. Launch RAM for new pairs using the Seller OpenSBI

UART terminal setting[UART Connection Procedure](milkv-jupiter2-uart.md)See and save all the log. PC side is 115200 baud, 8N1, no flow control. The following fastboot operation is done in a separate development PC terminal from the UART terminal.

1. Completely power off Jupiter2 and start with FDL. Connect DRD Type-C to PC with data cable.
2. Check the ROM fastboot on your PC and check the new FSBL logo.

```bash
cd work/jupiter2-ram-boot/reference-vendor/release
mkdir -p logs
sudo fastboot devices
sudo fastboot stage images/FSBL.bin 2>&1 | tee logs/01-stage-fsbl.txt
sudo fastboot continue 2>&1 | tee logs/02-continue-rom.txt
```

3. Check the new SPL version and the recent initialization success in UART. Wait for re-recognizing USB devices and check the transfer limit of SPL.

```bash
sudo fastboot devices
sudo fastboot -s HW4MPK3321280144 getvar max-download-size
sudo fastboot -s HW4MPK3321280144 stage images/ram-boot-vendor.itb \
  2>&1 | tee logs/03-stage-fit.txt
sudo fastboot -s HW4MPK3321280144 continue \
  2>&1 | tee logs/04-continue-spl.txt
```

Check that the new SPL reports the maximum size of the FIT and then stage. If the upper limit is different from the previous 0x20000000, the manifest is also re-evaluated. If the serial is changed, use the device's actual survey.`waiting for ...` Ctrl+C and UART to see which stage is currently.

4. UART does not load or start ESOS remoteproc, the launch display of the Seller OpenSBI, and the U-Boot version `=>` Check. If the log does not show the start of ESOS, it will not be judged that it has been started only without warning, and check it with FSBL hucks and additional log.

See fixed sources `run_fastboot_command()` Stop auto-calling. This new pair assumes that you will send co-e to U-Boot again like the source version of April. If you get a USB fastboot device and a UART prompt, you will proceed. You will find the key to the additional co-e if UART is expressing a fastboot wait and enumerated to device.

5. Run the following in UART. Make sure that bootcmd is empty and bootdelay is -1.

```text
version
printenv bootcmd bootdelay
scsi scan
scsi info
```

UFS's capacity, bender, and device are displayed, and if UIC_ERROR, descriptionor failure, or UTP timeout is not available, the UFS enumeration will be passed. If the first time is failed, it will not be repeated and all log will be saved and stopped. It will not be included in the EFI startup or Linux startup.

<a id="5-keystone版との比較"></a>

## 5. Keystone Version

After the stage 4 of the original version succeeds, the Keystone version is generated to another output. The same applies to the source fixed commit, test setting, and ESOS input, and the difference is the content of OpenSBI and the required execution reservation area. FSBL is not limited to the byte match because the same setting is in the build time. The difference is calculated.

Full power disconnection and new FSBL in the same order from FDL `ram-boot-keystone.itb`. PMP initialization, CSR confirmation, SM initialization succeeded, and U-Boot UFS enumeration result is the same as the original version of the sales. Linux/Enclave trial does not proceed to Linux until the RTI page usage condition for Linux is met separately.[PMP Survey](jupiter2-pmp-granularity-issue.md), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,[RAM activation procedure](jupiter2-ram-boot-procedure.md)inherit the judgment of the

<a id="6-失敗時の復帰と記録"></a>

## 6. Return and record at failure

Fix the initialization of the program, ESOS start, OpenSBI, and UFS. The flash/erase/saveenv/sf write is not executed. Normally, turn off the power and start the FDL without pushing it, and start the original NOR.`save DDR training info` s `write ... to spinor` If the application is handled, it is not written test, but check the backup with that location. It is not handled by the original OpenSBI compartment only, but the other compartment change is not returned.

Leave the input SHA-256, source commit, configuration, all UART log, PC fastboot log, power failure, arrival stage, error first line in each test. After UFS failure is reproduced, the result is added to KSB-063, and then the FSBL remoteproc start, product_name, ESOS version, clock PHY initialization is normally disabled.

<a id="7-今回のホスト検証記録"></a>

## 7. Host Verification Record

2026-11-21 confirmed the following:

| RECRUIT | Results and Range |
| --- | --- |
| Python syntax | Passed by both scripts |
| Recursion Test with Real FIT Tool | 23 passes. Use formatted trial data including reference layout |
| Getting and preparing fixed sources | Get a fixed SHA from local git and generate a differential and manifest. Rerun to an existing output is rejected |
| Final Kconfig Contract | Kconfig of fixed source and passed inspection. The configuration compiler test is host GCC, not the build result of RSC-V code. |
| FSBL format | Creates a SPL data for the formulation test to the actual build_binary_file.py of the fixed source, and checks the header, CRC, and length. |
| Build all GCCs for K3 | Unimplemented. No cross-GCC corresponding to this environment |
| ESOS・Sampling・RPMI・UFS | Unverified. Perform stage 3 or later on with the user actual machine |
| QEMU guest integration | Not implemented. Not handle host inspections with gest PASS |

SPL/ESOS for format testing is not a startup firmware, but not transfer to the actual machine.

<a id="8-参照fsblでの停止と診断版の再試験ksb-065"></a>

## 8. Stopping and retesting of diagnostic version with reference FSBL (KSB-06)

SPL 2022.10-g4c294a06-dirty(2026-11-21 11:56:38 +0900) of the user real machine,
: : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : :
The following log started. There is no OpenSBI display.

```text
k3-rproc rcpu@1: try start rproc-1 failed
unknown boot device: 13
load failed: uboot=-1 esos=-1
```

13 is BOOT_DEVICE_BOARD of fixed source. The second line is not a case of RAM startup on the additional FIT loader.
The return value is ignored by the old code. It is not determined to be the cause of stopping.
core 1's Sync Response Waiting failure is also successful, so the ESOS is not normal
You can move to OpenSBI. ESOS, Groonga, DT setting, ELF placement, and shared data
The cache visibility, etc. are not yet determined to cause response failure.

The diagnostic version is used to transfer patches/jupiter2-reference-ram-boot-dia.p. to a fixed source.
Returns RCPU Synchronization timeout as an error and stops with SPL. The deployment failure is not omitted silently.
RAM integration FIT omitted additional FIT reads and required inspection of loaded U-Boot metadata and entry.
Displays the configured startup address and response status of each core, and the entry/src/DTB/hart of OpenSBI when succeeding.
SHA-256 of the patch applied to build-manifest.json.

This is a version that narrows down the cause without hiding the startup failure, and it does not handle the failed core 1 itself.
However, it is not a change that is not changed to the destination by omitting RCPU reset order, response confirmation, and PMP protection.

Rebuild the new output using variables that have been confirmed and set up so far on the public route of the development PC.

```bash
git pull --ff-only
: "${VENDOR_SBI_RESERVE_BYTES:?確認済み販売元OpenSBI実行時領域を設定する}"
: "${SPL_DOWNLOAD_BYTES:?確認済みSPL転送上限を設定する}"
: "${CROSS_COMPILE:?K3クロスコンパイラーのprefixを設定する}"
OUT="$PWD/work/jupiter2-ram-boot/reference-vendor-diag-$(date +%Y%m%d-%H%M%S)"

python3 scripts/build-jupiter2-reference-ram-boot.py \
  --opensbi-bin hardware/jupiter2/vendor/fw_dynamic.bin \
  --esos-itb hardware/jupiter2/vendor/esos.itb \
  --esos-configuration conf_dual \
  --variant vendor \
  --opensbi-reserve-bytes "$VENDOR_SBI_RESERVE_BYTES" \
  --max-download-bytes "$SPL_DOWNLOAD_BYTES" \
  --cross-compile "$CROSS_COMPILE" \
  --output "$OUT"
```

After the build succeeded, we will see this pair with the same fully power disconnection and FDL as stage 4.

```bash
cd "$OUT/release"
sudo fastboot devices
sudo fastboot stage images/FSBL.bin
sudo fastboot continue
# UARTでDDR完了、devicesでSPL再認識を確認してから次へ進む。
sudo fastboot devices
sudo fastboot -s HW4MPK3321280144 getvar max-download-size
# 報告された上限がFITサイズ以上であることを確認する。
stat -c '%s bytes' images/ram-boot-vendor.itb
sudo fastboot -s HW4MPK3321280144 stage images/ram-boot-vendor.itb
sudo fastboot -s HW4MPK3321280144 continue
```

Retest Determination:

- core 1 `handshake timeout`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`stop before OpenSBI` If the intended failure is stopped.
  `start core=... entry=...` Save all UART log from and not go to UFS test.
- Both cores `handshake acknowledged` However, it does not guarantee the normality of all ESOS functions.
  OpenSBI, RPMI, and U-Boot log.
- `[RAMBOOT] OpenSBI entry=... next=... dtb=... hart=...` but finally, I reached the last minute.
  This display is not judged that it is entered inside OpenSBI.
- old `unknown boot device: 13` if there is no new diagnostic display or
  Check the latest version of the transferred FSBL/FIT and manifest.

The patch application and host packing test of the diagnostic version are checked in the development environment.
The actual operation of the actual machine after the modification, QEMU integration is not verified, and check it in this retest.

<a id="9-core-0応答core-1-timeout後のelf照合"></a>

## 9. core 0 response, ELF matching after core 1 timeout

The results of the test version are handshake acknowledged, core 1 is timeout, and core 0 is timeout.
ESOS rcpu1-fw failed: -110. The size of the sludge is 260096 core, and the core 1 is 284080 bytes.
This is a confirmation of failure, not the success of ESOS/RPMI/UFS.
The same payload address is reusing the freed Malloc area and is not immediately abnormal.

entry=0 The diastic code %llx and SPL sampling printf compatibility (KSB-066). modified to %lx, but
I don't rewrite the setting by determining that it is zero. First I checked the actual ELF on the host and I did not retransfer at this stage.

fixed source archive/riscv/dts/k3_spl.dts core 0 fw_boot_entry=0x100200000,
core 1 is 0x100800000. Meanwhile, rcpu1-fw of previous ESOS list is FIT load/entry=0x100804000.
FIT entry is not defined as the entry inside the ELF.

Run on the public route of the development PC. In this known ESOS list, Image 26 is compressed with rcpu1-fw.
If the dumpimage list is different, it will be matched with the number and compression method.

```bash
CHECK="work/jupiter2-ram-boot/records/esos-entry-$(date +%Y%m%d-%H%M%S)"
mkdir -p "$CHECK"
dumpimage -l hardware/jupiter2/vendor/esos.itb > "$CHECK/esos-list.txt"
cat "$CHECK/esos-list.txt"
# Image 26がrcpu1-fw、Compressionがlzoであることを確認して次を実行する。
dumpimage -T flat_dt -p 26 -o "$CHECK/rcpu1-fw.lzo" \
  hardware/jupiter2/vendor/esos.itb
lzop -d -c "$CHECK/rcpu1-fw.lzo" > "$CHECK/rcpu1-fw.elf"
readelf -h -lW "$CHECK/rcpu1-fw.elf" | tee "$CHECK/rcpu1-readelf.txt"
```

Save the Entry address point and each LOAD VirtAddr/PhysAddr/FileSiz/MemSiz/Flags.
If the ELF entry is 0x100804000, it is unmatched with 0x100800000 of fixed SPL DT.
In that case, make DT correction candidates after matching the actual placement and startup conditions of PT_LOAD.
If the match is not correct, check the different causes such as contracts and visibility of the activation and shared memory with the ESOS version.
I ignore timeout and do not go to OpenSBI.

<a id="10-実elfで確定した起動先不一致と修正後の試験ksb-067"></a>

## 10. Test after the actual ELF failed to start and modified (KSB-067)

ユーザー提供rcpu1-fw.elf(284080 bytes) was inspected by readelf and builder.
SHA-256 edbd-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d-d

| RECRUIT | Check |
| --- | --- |
| ELF format | ELF64 little-endian RISC-V EXEC |
| ELF entry | 0x100804000 |
| ACTIVE LOAD | PhysAddr=VirtAddr=0x100804000、FileSiz=MemSiz=0x44000、RWE |
| resource_table | PhysAddr=VirtAddr=0x100e00000、FileSiz=MemSiz=0x100、RW |
| See SPL DT core 1 to start | 0x100800000(16 KiB in code) |

The segment to load 0x100800000 to 0x100803fff is not in this ELF.
The driver loads ELF to p_paddr, but the start address is obtained from SPL DT.
The starter was not matched with this combination. The core 1 response success after the modification and UFS start is still unconfirmed.

Builder expands ESOS FIT rcpu0-fw/rcpu1-fw and has the entry of RSC-V ELF64
Check that the executable PT_LOAD value in the file is identical to the virtual physical address.
The entry is reflected in each SPL DT and the same value is also included in the SPL DTB after the build.
Make sure that the DTB is included in the FSBL. The value is fixed to 0x100804000.
No ESOS body changes, no omissions for RCPU responses, no NOR writing.

Get update on the development PC and execute the build command in Section 8 with a new output.
For example, build the OUT with the same argument:

```bash
git pull --ff-only
OUT="$PWD/work/jupiter2-ram-boot/reference-vendor-entry-$(date +%Y%m%d-%H%M%S)"
```

After the build success, check the following.

```bash
cat "$OUT/records/rcpu-elf.json"
fdtget -t x "$OUT/records/spl.dtb" /soc/rcpu@1 fw_boot_entry
```

0x100804000, the original source_dt_entry_ value of this core 1 is 0x100800000,
ELF maker matches above and fdtget `1 804000` Click the button to display.
core 0 uses the original entry of the included ELF.
Transfer the FIT pairs with the newly created FSBL in the order of clause 8 from the full power disconnection and FDL.

UART confirms the entry=0x100804000 and handshake acknowledged of core 1.
After both core success, the OpenSBI startup display and the U-Boot prompt will appear and proceed to the UFS test.
If you are using the same entry, you can save all the log and stop it, and check other initialization conditions.

Host validation: confirms the analysis of user-real ELF, changes to actual fixed DTS, and denying of unmatched DT collation by actual dtc.
3 additional items are generated by RSC-V ELF on LLVM and then ELF→DTB is checked.
Perform 23 existing FIT tests.

```bash
# 追加試験にはRISC-V対応clang/ld.lldとdtcが必要。
python3 scripts/tests/jupiter2-ram-boot/test_elf_rpmi_contract.py
python3 scripts/tests/jupiter2-ram-boot/test_fit_packaging.py
```

K3 GCC full build, real machine retest, QEMU guest integration is not implemented.

<a id="11-両rcpu応答後opensbi表示前で停止ksb-068"></a>

## 11. Stop before OpenSBI display after both RCPU response (KSB-06)

'core 0 entry=0x100200000', core 1 entry=0x100804000'
Both handsake acknowledged. The KSB-066 and KSB-067 were modified.
The last display is shown below, and there is no banner on OpenSBI.

```text
[RAMBOOT] combined FIT: skip persistent extra FIT loads
[RAMBOOT] OpenSBI entry=0x100000000 next=0x102000000 dtb=102153cf0 hart=0
```

This is a display just before the call to OpenSBI function. Or you are waiting for the initialization, or
I don't know if I don't output only console.
RCPU startup response is not confirmed by all functions of RPMI. It is not proceeded to U-Boot/UFS test.

Next, we will analyze the radar/images/ram-boot-vendor.itb that we actually transferred.
This FIT includes OpenSBI, U-Boot DTB, ESOS and arrangements and debug.
Check the start code and link of OpenSBI, the consular/RPMI/CPU setting of DT, and the consistency of the delivery ABI.
If the DT is matched after the fixup by SPL, it is not handled, and additional collection is performed if necessary.
At this stage, do not guess the cause and release PMP, change the cache setting and repeat the retest.

<a id="12-実fitで確認したrpmi共有領域の不一致ksb-069"></a>

## 12. Failure of the RPMI shared area confirmed by real FIT (KSB-0)

User provided ram-boot-vendor.itb is 2191805 bytes.
SHA-256: cf820239195bc9f3dc825b7247e891ae0b59663c5d45e644bea294f999e58d95。
OpenSBI is 270552 bytes, SHA-256:
33072ac8216a74981ed36785a7d515f3c3cadcab3cef8d775972c28e2b9e6a9c。
I checked and deployed FIT method and confirmed the start command and DTB of RSC-V.

| RECRUIT | RPMI status | Sharing Area |
| --- | --- | --- |
| OpenSBI/U-Boot | okay | 0x100e00000 to 4 queue |
| ESOS core 0 for Pico | okay | 0x100800000, overall 0x4000 |
| ESOS core 1 for Pico | disabled | 0x100e00000, overall 0x4000 |

The active server is core 0, and the AP side referenced the different domains than that server.
0x100e00000 is also the core 1 resource_table LOAD.
Each queue is 0x1000, slot is 0x100, core 0 mailbox3 is 0xcac90c00, channel 0.
The base of doorbell is matched with the AP side.
This combination has been confirmed, but it is not yet supported because of the only source of OpenSBI output, the success of the post-fix.
DTs passing to OpenSBI also distinguish the SPL fixup.

The modified builder deploys the rcpu0-dtb-pico-itx and rcpu1-dtb-pico-itx of the selected ESOS,
Find a valid RPMI server, including the parent node. If you do not decide to one, stop.
check the shared area, queue/slot size, mailbox phandle/provider/channel,
Add rpmi_shmem_mbox board override to k3-pico-itx.dts.
The ESOS status and binary itself are not changed.
Extract DTB selected by conf_11 of the final U-Boot FIT and inspect the same queue/slot/doorbell.

hosts will detect the mismatch of the received real DT and select the valid server,
Fixed Pico DTS with override added cpp/dtc
DT preprocess is a host inspection that generates a definition from the fixed source .config,
K3 GCC is not complete. Include 3 additional RPIs, run 6 ELF/DT host tests and 23 FIT tests.

```bash
python3 scripts/tests/jupiter2-ram-boot/test_elf_rpmi_contract.py
python3 scripts/tests/jupiter2-ram-boot/test_fit_packaging.py
```

Update the public route of the development PC and execute the same build command in Section 8 with a new output.
No arguments are required for this modification. For example, add OUT.

```bash
git pull --ff-only
OUT="$PWD/work/jupiter2-ram-boot/reference-vendor-rpmi-$(date +%Y%m%d-%H%M%S)"
```

After success, check the following.

```bash
cat "$OUT/records/rpmi-contract.json"
fdtget -t x "$OUT/records/opensbi-uboot.dtb" \
  /soc/rpmi-shmem-mbox@cac90c00 reg
```

In this input, active_core=0, shmem_base_n=0x100800000.
reg corresponds to the following 20 cells:

```text
1 800000 0 1000   1 801000 0 1000
1 802000 0 1000   1 803000 0 1000
0 cac90c00 0 100
```

Transfer the integrated FIT with FSBL, which was created this time, with the same complete power disconnection and FDL procedure as Section 8
After both cores handshake acknowledged, check the OpenSBI banner and U-Boot prompt.
After both are out, go to UFS enumeration. If it is outputless, all UART log and this manifest are saved and stopped.
QEMU guest integration is not verified.

<a id="13-rpmi整合修正後のu-boot到達とufs列挙"></a>

## 13. U-Boot and UFS Enumeration after RPMI Conformity Correction

2026-11-21 U-Boot 2022.10-g4c294a06-dirty with real machine
(Nov 21 2026 13:06:35 +0900) was launched and reached UART=>.
Model is spacemit k3 pico itx board, env is nowhere, input and output is serial.
Determines that the RAM start path after modification has been delivered from OpenSBI to U-Boot.
All the log including the OpenSBI banner is not reported, and it is not handled with the success of all SBI/RPMI functions.

Next, run the following once in the UART U-Boot prompt.

```text
scsi scan
scsi info
```

UFS device name and capacity are displayed, and UIC_ERROR/descriptor failure/UTP timeout is not available
Pass the stage of UFS enumeration. If the error occurs, save the log and add it to KSB-063.
I'm still not included in the Linux or Keystone Enclave.
Next, read the partition and the startup file and check it according to the existing Bianbu startup method.
EFI/G-series of reference articles are not applied to Bianbu startup.

dp cannot get HPD signal/display devices not found
Not preventing the UART prompt from reaching. This is not handled as UFS error.
The loading environment from nowhere is the result of the test setting, and it is not read the persistent env when it starts.

<a id="14-修正後のufs列挙成功とパーティション確認"></a>

## 14. Fixed UFS Enumeration Success and Partition Verification

2026-11-21 Both scsi scan and scsi info were successfully on the actual aircraft.

```text
Device 0: (0:0) Vendor: YMTC Prod.: YMUS8B5TH1A1C1 Rev: 0303
Type: Hard Disk
Capacity: 122056.0 MB = 119.1 GB (31246336 x 4096)
```

There is a display of gear 3, lane 2, FAST MODE, and rate 2, and there is no description failure or UTP timeout in this log.
Pass the UFS enumeration stage of the new reference RAM startup configuration using the seller OpenSBI.
The result is not only file read, Linux startup, Keystone version operation.

Next, execute the following in UART U-Boot and save the partition list.

```text
part list scsi 0
```

Check the partition and file system to put the boot file from this list,
Check the env_k3.txt, kernel, initrd, and DTB of the partition.
Do not execute boot command by guessing partition number or root= of Linux.
To set up the existing Bianbu startup, please specify it temporarily in UART and check the Linux start with the seller OpenSBI,
Go to the comparison of the development version only OpenSBI.

<a id="15-実機bootfsからlinuxを一時起動する"></a>

## 15. Launch Linux from bootfs

The GPT list of the user real machine is scsi 0, the bootfs, and scsi 0, the rootfs.
rootfs PARTUUID is '08e51-d3a9-4b6f-ab55-894cd1d8b4a0'.
This is the actual machine unique. It does not flush to other real machines.
Partition Type: EFI is a GPT format display, not a G-start proof.
bootfs env_k3.txt to RAM and check the following files and values.

| RECRUIT | This value |
| --- | --- |
| Kernel | /Image-6.18.3-keystone、44638208 bytes |
| initrd | /initrd.img-6.18.3、41886729 bytes |
| Linux DTB | /spacemit/6.18.3-generic/k3-pico-itx.dtb、148441 bytes |
| kernel_addr_r | 0x140000000 |
| ramdisk_addr | 0x130000000 |
| fdt_addr_r | 0x138000000 |

Since fdtfile was not defined, it is actually specified pico-itx.dtb.
The commonargs does not have root= only splash, so this test will show UART and rootfs.
The following is done in UART's U-Boot. Check the bytes read success of each load and fail to proceed next.

```text
setenv fdtfile k3-pico-itx.dtb
load scsi 0:2 ${kernel_addr_r} /${knl_name}
load scsi 0:2 ${ramdisk_addr} /${ramdisk_name}
setenv initrd_size ${filesize}
load scsi 0:2 ${fdt_addr_r} /${dtb_dir}/${fdtfile}
printenv kernel_addr_r ramdisk_addr initrd_size fdt_addr_r
```

filesize is updated every time the load succeeds. The size of the initrd is saved before the DTB load.

```text
setenv bootargs console=ttyS0,115200 earlycon=sbi root=PARTUUID=73708e51-d3a9-4b6f-ab55-894cd1d8b4a0 rootwait rw loglevel=8
booti ${kernel_addr_r} ${ramdisk_addr}:${initrd_size} ${fdt_addr_r}
```

env_k3.txt and persistence env are not changed.
The non-SPL dram_init() of the fixed reference source is set to gd->ram_base by eliminating the top 32 MiB.
booti_setup() of the lib/image.c is placed on the base with the text_offset of Linux Image.
Normal 2 MiB offset is 0x102200000, not the configuration to define the ESOS execution area at the beginning.
Saves the 'image' display of the startup log. Also, if the initrd and DTB are displayed, the log is left.

The checkpoint is Linux startup log, rootfs mount, and login prompt. After launch, check uname -r.
The kernel value is 6.18.3, and only -keystone of Image does not determine the value of uname.
Checking the Linux launch by the seller OpenSBI is divided from the success of Keystone SM/Enclave.
When the mount fails, panic, and root, the first error is saved.
Linux launch is still waiting for actual results.

<a id="16-linux起動成功とスクリプト整理"></a>

## 16. Linux startup success and scripting

Linux startup success reported from the user to 2026-11-21. This manual startup was
RAM is started, and the reference FSBL/U-Boot/ESOS is modified with the seller OpenSBI.
Image-6.18.3-keystone, initrd.img-6.18.3, on UFS bootfs
spacemit/6.18.3-generic/k3-pico-itx.dtb
uname -r output and Keystone SM/Enclave execution result have not yet been obtained.

The DTB load failure in the middle was because the directory was specified as the fdtfile undefined.
The reproduction tool explicitly sets the fdtfile, and saves initrd_size before DTB load,
Create UART text that goes to booti only when each load succeeds.
The PC side transfer is also divided into FSBL and SPL/FIT and checksum and SPL transfer limits.
These are scripts that perform operations, distinguish them from the host recursive test.

Host testing was consolidated to the following:

```text
scripts/tests/jupiter2-ram-boot/
├── README.md
├── run-host-tests.sh
├── test_fit_packaging.py
├── test_elf_rpmi_contract.py
└── test_host_operations.py
```

I stated that I will not verify what to do in each first comment, where to do, or operate the actual machine.
The test image is not transferred to the actual machine. The new operation tool USB execution is not confirmed.
The success of the actual machine is the report of the user's manual operation, the passing of the host recursion is divided as a result of the execution of the development environment.

```bash
bash scripts/tests/jupiter2-ram-boot/run-host-tests.sh
```

After confirming the necessary tools, perform 23 actual FIT tests, 6 ELF/RPMI DT tests, and 8 host tests for the operation tools.
Use the Dry-run, which does not touch USB, and the actual FIT tool, bash -n, etc.
CPU/SBI/PMP
