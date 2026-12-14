**English** | [日本語](../ja/jupiter2-qemu-hardware-test-gaps.md)

<a id="jupiter2実機試験から判明したqemuの不足と追加検証"></a>

# Jupiter2: A lack of QEMU and additional verification found in actual aircraft testing

Updated: November 21, 2026. The condition that the actual machine test is used for the QEMU model and the test condition is added.
QEMU's current model `virt` This is a partial model based on the board.
This limitation[Real-time compatibility survey](../../hardware/jupiter2/jupiter2-hardware-compatibility.md)But I was recording,
Keystone has been missing to take the actual machine conditions required for verification to the recursive test (KSB).

<a id="1-今回の問題をqemuで検出できなかった理由"></a>

## 1. Why QEMU cannot detect this problem

} else { `scripts/run-k3.sh` all Hart has the same CPU setting.

```text
rva23s64,k3-pmacfg=true,pmp=true,num-pmp-regions=16,pmp-granularity=16
```

GET HERE `pmp-granularity=16` 16. Tube **byte**, it is different from the actual machine 4 KiB.
OpenSBI Log `log2gran=12` means 4096 bytes.

The actual machine is 16 PMP with X100 and 32 PMP with A100.
Therefore, the incompleteness of transplant code that "reject if the number of pieces is not 16" was not eligible for the test.
QEMU does not mean that 32 PMP can not be handled. There were no 32 Harts in the specified test configuration.
QEMU’s simple sampling/booking memory configuration does not match the number of root PMP rules or locking arrangements of the actual machine.
QEMU's PASS is the result of its input configuration and was not proof of conformity to the actual machine configuration.

<a id="2-不足一覧と優先順位"></a>

## 2. Shorts and Priority

| Default | Conditions found on actual machines | Required | Current Status |
| --- | --- | --- | --- |
| P0 | X100=16、A100=32 PMP（KSB-071） | Hart reproduces the number of PMPs, and performs all Hart startup and Enclave Sync while mixing | `mixed-pmp` Add options |
| P0 | PMP Particle Size 4 KiB. 256 bytes of RPMI doorbell area can not be expressed (KSB-05 5) | Determine the denial of small areas and the protection of page units by 4096 bytes of mixed profiles | Fixed particle size of mixed profile. Fix fixture is not implemented |
| P0 | 13 roots, 3 Keystone free. | Added test to enter actual aircraft equivalent dinosaur rules, order, and lock | The current QEMU has not been equal to the actual machine. Unmounted |
| P0 | OS/UTM slot communicator conflicts with actual plane fallback (KSB-061/062) | Recursion test with real SM for few slot, wide area fallback, sharing region release and re-allocation | KSB : 2 types of hello were successfully completed by mixed Linux guest. No negative test of slot shortage, sharing release, and actual machine reservation conditions was carried out. |
| P1 | PMPA series implementation width 38 bits | Added CSR model and test to match the actual measurement of WARL top bit and range boundary. | This mixed real-time measurement is 54 bits. |
| P1 | PMP16~31 | Validate the impact of the PMPA logo 15 by the TOR lock of PMP16, especially the additional range of OFF/Lock/Efforts | Implemented all number tests on SM/OpenSBI. QEMU diagnostic mechanism for negative conditions is not implemented |
| P1 | Linux Direct Mailbox and M-only Page Ownership Competition (KSB-070) | Real-world DT input including M-only pages, direct access rejection, and SBI validation | alias Linux DTB is implemented. There is no same mailbox model in QEMU. |
| P1 | ESOS and AP side RPMI queue/slot/ slot setting unmatched to stop startup (KSB-0 ) | Tests communication with live servers, queue mismatches and response timeout. Shorts only with DT static inspection | DT matching inspection is implemented when creating a package. QEMU actual machine ESOS/RCPU model is not implemented |
| P1 | Different CPUs Orientation/CSR, PMP Synchronous IPI, Sstc/M-timer, HSM State Transition | X100/A100 identifiers are added to the specification and actual measurement. | This time, only the number of PMPs and particle size. There is no reproduction of the differences in the A100 and all CSR. |
| P2 | FDL/SPL/integrated FIT/ESOS entry/handshake unmatched (KSB-065~064) | Input inspection of the startup chain and actual UART test. All SoC mimics are developed separately. | FSBL/FIT preparation process has been completed. QEMU does not execute FSBL/ESOS |
| P2 | UFS initialization failure and normal start after matching correction (KSB-063) | Check with real machine UFS/RCPU/clock/power cooperation | QEMU virtio disk is used for the replacement test of UFS. |
| P2 | NOR OpenSBI 384 KiB | Final ITB capacitance inspection is required in the distribution process | Handles with existing capacity inspection and package creation. Cannot be found in QEMU startup |

All mailbox/RPMI/ESOS/UFS issues are not "QEMU bugs".
The lack of validation that the test of the function that does not exist in the model was missing.
We do not handle actual DMA, PMA, cache, secure startup, random number, and attestation quality.
The result of the error is not confirmed, such as remoteproc resource processing error of the Linux log, and it is not bulky with PMP startup failure.

<a id="3-今回追加したqemuプロファイル"></a>

## 3. QEMU profile added this time

16 existing configurations were left as default and added mixed profiles for comparison.

| RECRUIT | Hart0〜7 | Hart8〜15 | PMP Particle Size |
| --- | --- | --- | --- |
| `uniform16`(Default) | 16 pieces | 16 pieces | 16 bytes of existing settings |
| `mixed` | 16 pieces | 32 pieces | 4096 bytes with all Harts |

Hart different before realizing CPU `num-pmp-regions` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `pmp-granularity` Configure
QEMU PMP CSR implementation is used. SBI result and SM function are not replaced with Mock.
CPU model remains rva23s64 on both sides, and it does not change to reprogram the actual machine such as X100/A100 or the implementation ID.

```bash
# 開発PC、publicリポジトリのルート。変更したQEMUもビルドする。
make qemu
make firmware

# 同じカーネル・rootfs・修正版firmwareで比較する。
# install/keystoneへ配置する方法は既存のビルド・配置手順を参照する。
FW=.build-k3/firmware/build-opensbi-k3-keystone/platform/generic/firmware/fw_dynamic.bin
bash scripts/run-k3.sh --image keystone --bios "$FW" --pmp-profile uniform16
bash scripts/run-k3.sh --image keystone --bios "$FW" --pmp-profile mixed
```

QEMU Direct startup specification `-M jupiter2,mixed-pmp=on`。
The uncensored QEMU does not have this property, so it does not use the binary before updating.
SM Build side `KEYSTONE_PMP_PROFILE=mixed` 16/32 sets
`KEYSTONE_PMP_PROFILE=qemu16` is a diagnostic build that limits the evidence test of SM to 16 pieces.
Do not use QEMU startup and SM build settings.

<a id="4-追加すべき回帰試験"></a>

## 4. Additional recursive testing

1. The same modified version of firmware is launched in a mixed configuration with 16 CPUs, and the two types of hello are confirmed.
2. Attach the slate/RUN/DESTROY to the slate/RUN/DESTROY of Hart3 and Hart8 of the mixed configuration, and check the PMP reflection, readback, and sampling of all Hart.
3. Add the sampling fixture equivalent to the actual machine, and execute it with 13 reservations, 3 free, locked rules, and wide area fallback.
4. Please make sure that you have a dedicated diagnostic route to set the initial state of the additional PMP range to actual CSR, and you will not go to S-mode or GroongaATE.
5. Verify the path to refusal and return of small, slot shortage, share slot release, UTM/EPM placement unaffected, Sync timeout, idle, and hotp.
6. The test results of the FDL/ESOS/RPMI/UFS are recorded separately for the actual machine, and the results of the QEMU test are not mixed.

The new test script is placed in the test directory and is placed in the comment on the purpose, target profile, and location.
The above items are not implemented only by the procedure.
RECRUIT[Mixed PMP correction plan and results](jupiter2-heterogeneous-pmp-plan.md)RECORD


<a id="5-qemu設定の検査スクリプト"></a>

## 5. QEMU configuration test script

```bash
python3 scripts/tests/jupiter2-ram-boot/check_qemu_pmp_profile.py \
  --qemu install/keystone/bin/qemu-system-riscv64
```

Start with QEMU stop and read the actual settings of all CPUs from QMP.
Check the number and particle size of PMP in both profiles and do not replace OpenSBI/SM execution tests.
The purpose and validation limit are also described at the beginning of the script.


<a id="6-今回の実測結果"></a>

## 6. Result of this survey

QEMU build and QMP configuration inspection of both profiles were successfully completed.
More `run_pmp_hsm_smoke.py` In the real OpenSBI/SM, all 16 Hart root readback and SBI HSM S-mode reach were successfully achieved in both configurations.
The generated and UART log are saved under the specified output.

The QEMU root number was 7, 9 free, and 54 bit wide.
The test to reproduce 13 real-world roots, 3 free and 38 bits is necessary.
The success of the dedicated S-mode guest is not a Linux/S-based run-all or Enclave isota PASS.


<a id="7-実linuxsdkeyriesampleまでの回帰試験を追加"></a>

## 7. Added recursive test to real Linux/S-based/Eyrie/sample.

KSB-Series3 has performed the same sample as actual machine with real Linux guest.
QEMU and Groonga+0x529c load access fault and ending 139 were reproduced before the modification.
After fixing, all 8 PMP configurations x Linux CPU sampling x hello/natives were successfully finished.
[Input hash, correction point, UART result](jupiter2-utm-host-access-issue.md#6-実qemuでのsample回帰試験結果)See.
This means that all sample suites and fixtures are not implemented.

<a id="8-実機dtbを基準にqemuの再現範囲を調べる"></a>

## 8. Check the range of QEMU reproduction based on actual machine DTB

<a id="実機の起動dtbを取得する"></a>

### Getting the real-machine startup DTB

Save FDT on Linux of Jupiter2 actual machine.

```bash
sudo cat /sys/firmware/fdt > running.dtb
uname -r
sha256sum running.dtb
```

PC Development `hardware/jupiter2/captures/<採取ID>/running.dtb` Copy to.
How to attach and save the collection ID [Real-Time Data Directory](../../hardware/jupiter2/README.md) See
Records the DTB name selected by the startup method, Linux and OpenSBI version, RAM installed, and U-Boot.
`/sys/firmware/fdt` If not available, U-Boot actually read
Copy the DTB file. "Get from Linux" or "Get from Linux" the source.
Specify "U-Boot input file" and distinguish between the fixup by the bootloader.
The original loader [RAM Startup Guide](jupiter2-ram-boot-guide.md) See

Before proceeding with QEMU, `hardware/jupiter2/` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
Make sure that the reference material indicates the same board and startup configuration.
Check items [Consolidation with the actual machine used](../../hardware/jupiter2/README.md#使用する実機との照合) See.

<a id="同じ検査プロファイルでqemuのdtbを得る"></a>

### Get QEMU DTB with the same inspection profile

The following is an example of 16 hart, 2 GiB, WTM RNG valid and uniform 16 PMP frames for OP-TEE dojo tests.
Run directly under the repository of the development PC. To confirm DTB `device-tree-compiler` necessary.

```bash
CAPTURE_ID=20261124-01  # 実際の採取IDに置き換える
BOARD="$PWD/hardware/jupiter2/captures/$CAPTURE_ID"
WORK="$PWD/.build-k3/dtb-compare/$CAPTURE_ID"
mkdir -p "$WORK"
QEMU="$PWD/install/keystone/bin/qemu-system-riscv64"
"$QEMU" --version
"$QEMU" \
  -M "jupiter2,wtm-rng=on,dumpdtb=$WORK/qemu-base.dtb" \
  -cpu rva23s64,k3-pmacfg=true,pmp=true,num-pmp-regions=16,pmp-granularity=16 \
  -smp 16 -m 2G -bios none -display none

sha256sum "$BOARD/running.dtb" "$WORK/qemu-base.dtb"
dtc -I dtb -O dts -s -o "$WORK/running.dts" "$BOARD/running.dtb"
dtc -I dtb -O dts -s -o "$WORK/qemu-base.dts" "$WORK/qemu-base.dtb"
fdtget -l "$BOARD/running.dtb" /cpus
fdtget -l "$WORK/qemu-base.dtb" /cpus
diff -u "$WORK/running.dts" "$WORK/qemu-base.dts"
```

`diff` The end value 1 represents the difference. Phandle matches with the referenced node.
If you compare DTB and QEMU's DTB when Linux is launched,
`/chosen` Record the differences added during startup stages, such as initrd and reservation memory.
Final with additional configuration for MPXY and OP-TEE comparison `boot.dtb` Check it out.

| Inspection | Contents to be aligned |
| --- | --- |
| CPU/PMP | Connect with a valid hart ID, radar, and interrupt controller. The number of PMPs and particle size are not judged by DTB only, and the QMP setting and the actual machine OpenSBI UART result are matched. |
| RAM・Booking | `/memory` each section,`/reserved-memory` FDT booking list, OP-TEE Core, shared area, and startup DTB range. Record actual machine and QEMU RAM capacity difference. |
| Interrupting / Periodontics | UART, IMSIC/AP, Timer, WTM, eFuse, PMU, UFS, etc. `compatible`、`reg` Interrupt and clock connection. `ranges` converts to physical address. |
| Attachment | End DTB OpenSBI domain, start address, OP-TEE private/shared memory privilege, MPXY channel and hart support. |

"DT description matches", "difference from test profile" and "difference of QEMU model" for each target
Fixed the effect of "unconfirmation" and "start / test". DT matching and device operation confirmation
Record separately.

<a id="実機dtbを土台にqemu起動を試す"></a>

### QEMU is started on the basis of the actual machine DTB

After comparing, the CPU, memory, interrupt, serial, provided by QEMU in a copy of the actual DTB
Make sure to match the startup disk. If the test is not implemented in QEMU,
Unverified and recorded tests that depend on the device. Set the OpenSBI domain in the copy,
[DTB-generating procedure](jupiter2-optee-ftpm-porting-plan.md)With reservation memory according to
Added MPXY configuration `run-k3.sh --dtb` Pass to. With the sampling of the DTB used
Save UART, CPU enumeration, OP-TEE launch, Keystone test result in QEMU-derived DTB
Defining the standard startup. Hold the copy of the actual DTB original and QEMU.

<a id="2026-11-24のビルドとdtb照合"></a>

### Build 2026-11-24 and DTB collation

Current Source `riscv64-softmmu` In the build directory
`ninja -C .build-k3/qemu qemu-system-riscv64` Run QEMU 11.1.3.
This host defines the path of Meson’s Python module and requires static Glib
`libsysprof-capture-4.a` added to the link. Defend the symbol to suppress the space.

`qemu.conf` 16 hart・2 GiB・Uniform 16 PMP frame `dumpdtb` execute
`hardware/jupiter2/captures/20261108-075700/running.dtb` . . .
16 hart, 24 MHz, timebase, RAM start address, CLINT, S-mode IMSIC,
S-mode AP The address and region size of the map and UART matched.
`compatible` QEMU `riscv-virtio`, Real machine `spacemit,k3-pico-itx`。
The RTI shared memory node of the actual machine is not in the QEMU generation DTB.
32,736 MiB, equivalent to the actual machine, failed to secure the host memory.
The validation range is not started by Linux guests due to differential build and DTB generation and collation.
