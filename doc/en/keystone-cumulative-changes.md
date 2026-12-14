**English** | [日本語](../ja/keystone-cumulative-changes.md)

<a id="eyriekeystone側の累積修正記録"></a>

# Eyrie Keystone

Current malfunction ID and status [Co-operation management ledger](keystone-bug-report.md) See
The past validation status of this document is at the time of its recording.

Updated: 2026-11-09 (Japan time). Targets are Eyrie/runtime, raw loader,
Fix SDK, Keystone Linux driver, Keystone SM.
not the entire transplant code that was included in previous source
After importing, check and modify the contents.

<a id="構成と起動段階"></a>

## Configuration and startup stage

```text
Linux runner / SDK
 → Keystone Linuxドライバ
 → ecall → OpenSBI内のKeystone SM
 → raw loader（まだ物理アドレスで実行）
 → ページテーブルを設定しSATPを切り替える
 → Eyrie runtime（S-mode）
 → enclaveアプリ（U-mode）
 → OCALL / STOP / RESUME / EXIT
 → SDKからDESTROY
```

Eyrie is runtime to support the app in enclave, SM is M-mode side embedded in OpenSBI
processing. The same Keystone side distinguishes which stage of change.

<a id="修正一覧"></a>

## RECRUIT

| RECRUIT | Changes | COMMITTEE |
| --- | --- | --- |
| Eyrie・S-S-E-App/edge・hello-native | No need to support libc for stack protector with freestanding code. | `fc7fe2044` |
| raw loader | Discoupe PIE/GOT dependency stack settings and allow them to run in any EPM configuration. | `f1c0678e5` |
| Eyrie entrance | Fixed a problem that GNU build-id note is placed in the fixed entrance and executes data as an instruction. | `345f9d2bd` |
| SM/OpenSBI | Edit static frame, PC addition, positive Keystone status, and STOP/RESUME return. | `75f5c0377` |
| SM Trace | Displays the progress of ATE/RUN/PMP Sync etc. at the time of build. | `2c7ab9496` |
| SM CREATE/RUN/RESUME/DESTROY | EID full-width inspection, status and resource ownership, PMP failure and recovery treatment are available. | `cc885e6ad` |
| Linux Driver | Maximum buddy order, 64 bit DMA, CMA, and failure and release before FI. | `6c32be5b3` |
| SDK DESTROY | Disable ID after success and prevent double DESTROY by destructor. | `0977df6be` |
| SM TOR PMP | Verify the upper and lower boundary and authority of real CSR by all target hart without regulating TOR. | `59a848b72` |
| Eyrie/raw loader physical memory map | CMA 2 Handles the MiB non-aligned start position on 4 KiB pages. | Simultaneous correction with this record |

This is not handled as "original Keystone bugs".
dependency on tool chain defaults, this issue of OpenSBI transplant code,
Includes a limitation of memory placement that was assumed by the original Eyrie.

<a id="1-freestandingビルドとstack-protector"></a>

## 1. Freestanding Build and stack protector

CATEGORY:`runtime/CMakeLists.txt`、`sdk/src/app/CMakeLists.txt`、
`sdk/src/edge/CMakeLists.txt`、`examples/hello-native/CMakeLists.txt`。

The compiler for Linux is used by default.
Eyrie and native enclave don't support libc or stack-canary
To the freestanding code `-fno-stack-protector` .
It is not a change to disable stack protector of the entire Linux side.

<a id="2-raw-loaderのpiegot再配置"></a>

## 2. Raw loader PIE/GOT/Replacement

CATEGORY:[loader.S](../../keystone/runtime/loader-binary/loader.S)、
[loader.lds](../../keystone/runtime/loader-binary/loader.lds)、
[loader CMake](../../keystone/runtime/loader-binary/CMakeLists.txt),runtime common setting.

raw loader is copied to any physical position of EPM, without the reposition processing by ELF loader.
When the conventional stack address is acquired via GOT, there is no GOT required for raw image,
I could not make the correct stack by referring to the address at the time of linking.

PC-relative `lla` I used PIE/PIC/GP relaxation.
Links `--no-relax` and use the scent of GOT to be empty,
Do not generate raw image containing absolute GOT that is not relocated.

<a id="3-固定入口のbuild-id-note問題"></a>

## 3. Fixed inlet build-id note problem

CATEGORY:[entry.S](../../keystone/runtime/sys/entry.S)、
[runtime.ld.S](../../keystone/runtime/runtime.ld.S)。

Eyrie inlet passing from SM/raw loader `0xffffffffc0000000`。
GNU build-id When note is placed on the entrance, execute the first data of note as an instruction.
For guests `mepc=0xffffffffc0000000`、`mcause=2`、`mtval=4` . . .

Set the start code to a dedicated section and place it at the beginning with the linker script.
Set the value of ENTRY and placement and destroy unnecessary notes.
RECRUIT [Cause of stopping inlet](keystone-eyrie-entry-build-id.md) See

<a id="4-opensbiとのtrap-framestatusタイマー経路"></a>

## 4. OpenSBI : static frame, status, timer path

CATEGORY:[sm-sbi-opensbi.c](../../keystone/sm/src/sm-sbi-opensbi.c)、
[sbi_trap_hack.c](../../keystone/sm/src/sbi_trap_hack.c)。

RUN/RESUME/STOP/EXIT simply replaces the frame of the destination, not the original ecall process.
Do not renew PC or a0/a1 after replacement, and
Handles positive status of Keystone as compatible ABI.
Fixed interrupt STOP PC adjustment to avoid double-adding of host frame.

The K3 timer policy on the relevant OpenSBI side has adjusted the consistency of SSTC and M-mode timer delivery.
These are all cases of all hart and real timer interruptions, which are the changes in the transplant connection part
It does not mean that it has been verified by real guests.

<a id="5-eid状態pmp失敗時の処理"></a>

## 5. EID, state, PMP failure processing

CATEGORY:[enclave.c](../../keystone/sm/src/enclave.c)、
[sm-sbi.c](../../keystone/sm/src/sm-sbi.c)。

DESTROY transfers only allowed state to the state of discarded in the same lock.
If PMP is unavailable, it will not return the memory as a reusable one.
RUN/RESUME replaces the context after PMP setting is established, and recovers and
tuned the state/thread count. If it is not restored, it will not be returned to Linux in an unclear state.
EID is checked in the entire width of the pass before cutting into 32 bit.

RECRUIT [SBI 2002/2003](keystone-sbi-2002-2003-fixes.md) See
The past simulated tests and results are removed and not used to the current QEMU test PASS.

<a id="6-linuxドライバの大容量epm確保"></a>

## 6. Secures large-capacity EPM for Linux drivers

CATEGORY:[keystone-page.c](../../keystone/linux-keystone-driver/keystone-page.c)、
[keystone.c](../../keystone/linux-keystone-driver/keystone.c)、
[keystone-ioctl.c](../../keystone/linux-keystone-driver/keystone-ioctl.c)。

EPM is a physical continuous area passed to SM.
MAX_PAGE_ORDER is the maximum value for Linux 6.8 or later, so the comparison was modified to inclusive.
K3 RAM is 4 GiB or higher, so the specification of DMA mask and DMA32 has been discoated.
Large capacity `dma_alloc_pages()` Secure your CMA pages and handle CPU PA and DMA
Manage it separately. Clear the structure and release state after initialization failure.
EID=-1 before FISIZE is stored in unsigned type, so it is handled by explicit comparison.

512 MiB CMA reservation is required on the startup script side.
Details and Update Procedures [Large capacity EPM](keystone-large-epm.md) See

<a id="7-sdkの明示的destroy"></a>

## 7. Express DESTROY of the SDK

CATEGORY:[KeystoneDevice.cpp](../../keystone/sdk/src/host/KeystoneDevice.cpp)。

In the integrated test, check the return value of DESTROY, not to leave the destructor.
After success, set the ID of the SDK to -1 and then the destructor will make the same DESTROY ioctl
Don't issue again. Keep ID if it fails.
To reflect this change in the test, you need to rebuild the SDK.

<a id="8-cma領域に対するtor-pmp"></a>

## 8. TOR PMP for CMA

CATEGORY:[pmp.c](../../keystone/sm/src/pmp.c)。

The CMA area with the addition of the program to 256 MiB is not the idemic size of 2 and cannot be expressed in a single NAPOT.
Because the original readback validation of all hart settings was explicitly rejected by TOR,
''' ''' '' '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '

TOR's up and down pmpaddr, upper-side permissions, mode, and lower-side OFF status were confirmed from real CSR.
Maintains the generation of UNSET, failure/sfence, and target hart.
RECRUIT [TOR PMP Causes and Fixes](keystone-tor-pmp.md) See

In this subsequent log, we are going to raw loader after TESATE.
However, it is not a success until 256 MiB version of the app, OCALL, and DESTROY.

<a id="9-今回cma開始位置とeyrieの2-mibページ制約"></a>

## 9. This time: CMA start position and Eyrie’s 2 MiB page limitation

CATEGORY:[mm/mm.c](../../keystone/runtime/mm/mm.c) , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`__map_with_reserved_page_table_64()` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `map_with_reserved_page_table()`。
The same source is embedded into the library for raw loader and for Eyrie runtime.

<a id="観測と原因"></a>

### Observation and Cause

```text
EPM allocated: 268656640 bytes at 104f00000 (DMA/CMA)
assertion failed at .../mm/mm.c:275
FAIL guest: SDK=0 exit=18446744073709551615 callbacks=0 failed=0
```

The 275 line of the old code was a linear inspection of the physical start position to the selected leaf page size.
2 MiB leaf selected if the range exceeds MiB, but the CMA start position 0x104f00000
2 MiB boundary is 1 MiB boundary. CMA is not always guaranteed 2 MiB alignment.

The failed stage is where the raw loader creates a map for the runtime of the whole EPM.
Eyrie’s normal boot and U-mode apps have not yet reached OCALL.
`SDK=0` is not the app success, just by showing that the call path has successfully returned.
exit all bits from the `sbi_exit_enclave(-1)` Result
callbacks=0 is also the same as that.

<a id="修正後のマッピング"></a>

### Mapping after modification

- Both physical and virtual are aligned to the 2 MiB boundary, and the remaining size is 2 MiB or higher, use 2 MiB leaf.
- 4 KiB leaf is used for other purposes. The number of end edges is mapped to the extent of the EPM.
- Use the reserved page to secure additional portions from SPA.
- Consider that PA conversion is different in dynamic tables on static tables and direct maps.
- Check the limitations of 4 KiB alignment, overflow, and L1 window within 1 GiB.

This non-aligned EPM is about 256 MiB, so you need 129 L3 tables.
1 piece is reserved, and 128 pages = 512 KiB is used from free memory.
loader is used to reflect the page consumed to free_base_final, so it is possible to use runtime free allocator.
Don’t pass memory again for page table.

It is not a change to make a wrong 2 MiB leaf by removing the ASAKUSA.
4 Keep the usual case of 2 MiB alignment, which can be mapped correctly with KiB.
1 The extension to EPM and multiple L1 window exceeding GiB is not eligible for this time.

<a id="実ゲストで確認した範囲"></a>

## Scope of confirmed by real guests

| RECRUIT | RECRUIT |
| --- | --- |
| 8 round trips of traditional hello execution and 2 MiB setting edgecall | User reports |
| 4 Secure MiB EPM buddy | User's real guest logging success. |
| 256 MiB Class EPM CMA | User's real guest logging success. |
| TOR fixes the 256 MiB version to the mm.c of raw loader | Check this log. |
| 256 MiB OCALL/DESTROY after the revision of KiB fallback | Not confirmed. |
| All unspecified trials, direct reference rejection of PMP, full hart and real timer | Not confirmed. |

This table corresponds to the user's screen report and current code.
Do not change the compilation link success or previous simulated trial to all functional PASS of the actual guest.
Current test configuration [QEMU Integrated Test](../../verifications/README.md) See

<a id="今回の開発環境での確認"></a>

## Checking this development environment

- Cross-build of the modified version of Eyrie/raw loader for hello/hello-native.
- 2 Regenerate the edgecall package of MiB/256 MiB configuration and successfully inspected the integrity.
- 2 tests for runtime inlet placement and 4 tests for raw loader inlets were successfully completed.
  These are the inspection of link placement and entrance instruction, and do not substitute the integration with OpenSBI/SM.
- 256 MiB package has not been confirmed.

<a id="今回の修正を反映する手順"></a>

## How to fix this fix

Rebuild Eyrie and loader in the host repository root and enter the test package.

```bash
git pull
bash scripts/build-install-keystone.sh --only sdk
make -C verifications guest
```

Run a new package of shared repositries in the active guest.

```bash
cd /mnt/host/verifications
bash run-all.sh
```

If you only modify this mm.c, you do not need to rebuild kernel, Linux driver, OpenSBI, rootfs.
If you have not used the firmware before TOR modification, please update it and start QEMU.
The existing hello.ke series is not replaced automatically with old Eyrie/loader.
Copy new packages to guests as needed.
If you change the build destination of the SDK/Eyrie, you can also match the test KEYSTONE_BUILD_DIR.

<a id="sbi-3001-3方式の実装と検証環境"></a>

## SBI 3001: 3 implementation and verification environment

Added Zkr, Jupiter2 WTM CPU MMIO, and counter sampling for other models.
Eyrie’s status/value isolation, getrandom’s end count, non-aligned argument validation, AT_RANDOM and
page Changed the random number acquisition failure Propagation of swap.
Build, launch options, and validation codes for real guests
QEMU matrix is added. Check the implemented SM initialization and unimplemented
The difference between enclave integration execution [RECORD](keystone-sbi-3001-implementation.md) See

<a id="ルートmakefileと既存rootfsの更新"></a>

## Update route Makefile and existing rootfs

`make` / `make install` QEMU, Normal and random 3 methods of firmware, Linux, S.A. / Eyrie,
Build drivers, verification, and samples, and also build drivers, examples, and
Add the entrance to disable guest tools. rootfs updates temporary copies and after inspection
replace. Ex-data retention, substitute, execution permission, failure retention, and lock inspection during use
I have confirmed the actual ext4 image. I have confirmed the SDK and helloworld build via Makefile.
The entire work environment does not have complete kernel traits `make install` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
Please note that guests are not allowed to start the service after updating.[Operation method](make-build-install.md) See

<a id="makefileのbuildinstall分離"></a>

## Build/install separation of Makefile

Change the sintering bunch system,`make` は build、`make install` is a built-in work
Configures only. Bulk processing is `make build-install` . .
QEMU, OpenSBI/SM, Eyrie, Keystone, Verifications, etc.
Contact Us `install-*` Add. In OpenSBI/SM and Eyrie/sample
Ensure that the final PREFIX is not made and the temporary PREFIX is used for the firmware, SDK/runtime, and sample.
I confirmed install. It is different from the overall Linux/Guest Integration.
Specifications and dependencies [Make operation method](make-build-install.md) See

<a id="乱数matrixのfail診断表示"></a>

## FAIL diagnosis display of random number matrix

Change the processing that was only displayed FAIL, and the reason for failure, log path, and serial log terminal to the terminal
Show guest exit code, SM backend/status, AT_RANDOM complete
Records the result and timeouts distinguish between waiting for prompt and command.
Supports CRCRLF and bash-/sh- format prompts.
5 non-consolidated trials of logging are confirmed. The cause of stoppage of all reported FAIL is
Not specified until the actual guest log is confirmed.

<a id="sdk-string-primitiveの自己再帰防止"></a>

## SDK string primitive self-recursive prevention

OCALL prev store page fault and 128 KiB stack sub-end exceed in the real guest log of matrix
Reported. In the reverse assemble of real SDK, check the self-call generation of memset/strlen by GCC and confirm the
Fixed freestanding setting and GCC loop optimization setting for eapp library.
Added archive machine language check when SDK build. Unrecursive after fixing,
Rebuild the SDK and validation package has been confirmed. The QEMU reporter has not yet retested.
[Stop and Re-run Procedures](keystone-sdk-string-recursion.md) See

<a id="sbi-3003の調査実装計画"></a>

## SBI 3003

Received all PASS from the user.
Check that the included OpenSBI does not have a sealing API and the 'F/HMAC/SHA3/signed library',
We have created a plan to reuse existing SHA3-512 and SHA3 Ed25519 system signatures.
We use the same priority as the dispatcher, access, and detergent of OpenSBI.
Implement key provider, EPM/PA inspection, Eyrie input and output processing, and dedicated verification in real QEMU phase.
3003 is not enabled in this change.[Detailed Plan](keystone-sbi-3003-plan.md) See

<a id="sbi-30023003の同時実装計画"></a>

## SBI 3002/3003

We investigate the possibility of reuse of 3002 existing Keystone report generation, SDK verifier and OpenSBI,
Common key provider, SM measurement, device→SM certificate, EPM/PA copy, workspace,
We have created a plan to precede runtime/verifier input inspection.
3002 VA/PA unmatched, pre-inspection copy, 2048 bytes copy to report 1352 bytes
The 3003 individual plans have been updated to the common predecessorial order.
[Simultaneous implementation plan](keystone-sbi-3002-3003-joint-plan.md) See this change only for documents.

<a id="keystone関連不具合報告書の継続管理"></a>

## Keystone related bug report commendation management

self-recursion, report copy, known SM/S, driver/transplant problem of memset/strlen
[Bulletin](keystone-bug-report.md) . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
AGRENTS.md has been added to the rules that distinguish real guest observations and source verification and update them when they are found and modified.
This change is the report and operation rules, and does not include any revision of the 3002/3003 code that has not been modified.

<a id="sbi-30023003の共通基盤とqemu開発用実装"></a>

## SBI 3002/3003

Common provider, immutable text/rodata measurement, device→SM certificate, PPM copy,
bound workspace, KDF/signature, Eyrie/S, and verifier inspections are implemented.
Normally the profile remains unavailable, and another firmware `--crypto qemu-dev` Select
KSB-002/ 001/ 004/006/023 is modified, KSB CV is only fixed for new routes of K3 and the old general purpose helper remains.
We have registered and modified the 8 bit counter sampling with the maximum length of sampling.

QEMU cold boot matches SM measurement independent values, device→SM signature, 2 startup identity match,
Check the certificate refusal and unavailable initialization. All the guest packages with S.A.E.rie are built.
All the new SBI test and new codes from Linux/enclave are unexecutable.
[RECORD](keystone-sbi-3002-3003-implementation.md) , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
[Verification procedure](../../verifications/crypto/README.md) See

<a id="native-eapp用verifier-archiveの分離"></a>

## Isolation of verifier archive for native eapp

Because the crypto verification that I added this time was used to hosted verifier archive,
__stack_chk_guard/__stack_chk_fail has been unresolved in the user environment (KSB-02).
Fixed to build a separate archive of C-citos and keep the host's protection settings.
Check build and archive/ELF reference inspection in force stack protector setting.

<a id="native-crt入口の追加ksb-026"></a>

## Adding Native CRT entrance (KSB-026)

gp is uninitialized with the native eapp directly into main, and the global variable reference relative to gp is
Fixed a bug that page faults to negative VA. Keystone_eapp_start of SDK
Initialize and call to main, and pass to EAPP_RETURN if main is returned.
App with existing libc does not change. Update the link of hello-native and all-native verification,
Added entry/gp calculation check for ELF. In QEMU user-mode inlet CPU probe
Check the failure of the former main directly entry and the success of the new entrance. The new system guest has not been retested.

<a id="sbi-3004-stopの要求検査abiと専用verification"></a>

## SBI 3004 STOP RECORDING AND ABI AND PARTICIPATION

Implement Commit:[9b7285ae5](https://github.com/yutaka-ishikawa/public/commit/9b7285ae5)。
Added pre-denied fraud request, 0 initialization of host a1, and a1 input/output declaration of Eyrie asm.
The SDK observer observes the actual STOP status and directly between yield, OCALL, and timer configuration sections
Async STOP/RESUME `verifications/sbi-3004` Added to.
3004 rejection from S-mode is added to existing kernel tests and incorporated into all suites.
Check build of SM/OpenSBI/S-S-Package/kernel object.
.ko link is not confirmed. It is different from all past PASS.
[RECORD](keystone-sbi-3004-implementation.md)、
[Test](../../verifications/sbi-3004/README.md)KSB-027

<a id="sbi-3004-timer区間0回の修正"></a>

## SBI 3004 Timer 0 times fixed

The user log was directly yield, and it was only 0 times between timer sections.
QEMU generic Apply Sstc suppression to DT (KSB-02, 4-byte align to SM static vector),
Added the KSB-030 . The handler was used to mtvec before alignment.
Real QEMU Minimal S-mode : Groonga + Real SM/Eyrie/enclave, pre-fixed interrupt 0, after modification M_TIMER→STOP→
RESUME → EXIT → DESTROY and Suspend 1 are confirmed. It is distinguished from the rerun of all Linux suites.
Undefined due to the intermittent MDD5 unmatched (KSB-029) during deployment, shared package to guest local
Added snapshot and checksum inspection and deployment measures.
[RECORD](keystone-sbi-3004-implementation.md) , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
[RECORD](../../verifications/sbi-3004/evidence/timer-preemption.md) See

<a id="linux-sstcsm-m_timerの共存"></a>

## Linux Sstc/SM M_TIMER

Implement Commit:[bff3e8dcb](https://github.com/yutaka-ishikawa/public/commit/bff3e8dcb)。

Resume Linux timer with RUN/RESUME
Set the independent MTIMER and restore the host's timecmp, STCE, MTIE, and pending status with STOP/EXIT.
Reuse the common processing of existing OpenSBI timer device, scr, and TIME.
SM execution time is 10ms, and it is not canceled by enclave timer cancellation.
QEMU `--sstc on|off` Added validation profile. Sstc read confirmation and Linux sleep/
The guest timer has been replaced and the 3004 test has been 11 OCALL.
Check on/off repetition and host expiration on the minimum real SM/Eyrie route.
Linux All Suite is not executed and actual operation is not confirmed.[Design and Procedure](keystone-sstc-coexistence.md) See

<a id="共存対応後の全verification-passユーザー報告"></a>

## All valid PASS after coexistence

2026-11-09、`bff3e8dcb` Received a report with all current validity PASS after the Sstc coexistence.
Updated the STOP test of all Linux-only suites and 11 OCALL to the user successfully confirmed.
The command/log is not attached this time and is not executed on/off both profiles.
No real-world or competitive coverage test.[Transplantation](keystone-porting-plan.md)See

<a id="明示offログの調査展開reader修正と実linux-onoff確認"></a>

## Explanation of off log investigation and deployment of reader and real Linux on/off confirmation

Remove the makeself process short-reader that occurs after snapshot with a dedicated reader (KSB-029).
Maintains inspection of length, checksum, and gzip. Added firmware pre-examin and boot information display.
On/off each 3 boot all suites and random number 7 cases on new cloud Linux, all the additional features of the trace=0 version are PASS.
SM timer itself has not changed this time, since it does not reproduce 0 times after cancellation of the supply environment
Leave simplfact matching to KSB-031.[Search](keystone-verification-off-log-followup.md)。

<a id="修正後のユーザー再実行結果2026-11-09"></a>

## User Re-execution Results after Corrected(2026-11-09)

`bb84fa987`, after the response `--all --sstc off` Receive all PASS from the user for the reconfirmation procedure.
The failure in the current environment is not recurring, and it is removed from the waiting item of the porting work.
The cause of the failure of the past timer and the simplification of the simplification of the simplification of the timer remains as a undetermined history.
It does not mean the completion of the actual machine, all hart fixed execution, and the completion of the competing cover verification.

<a id="fid-4000のk3統合2026-11-09"></a>

## FID 4000 K3 Integration (2026-11-09)

Added backing fixed registration, query, and release to SDK/driver/SM.
Use ''' versioned extension '' 2006' to maintain the old '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '''''''''''''''''''''''' '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
Eyrie’s existing multimem query ABI maintained and added a verification value to send to real SM to dedicated runtime.
Normally, the PAGING of runtime is not enabled. Details are
[Implementing and Defining Specifications](keystone-fid-4000-plan.md)、
[Source Verification](../../verifications/sbi-4000/source-review.md)、
[Result](../../verifications/sbi-4000/results.md)See
KSB-032〜034. The S-series' existing host resource life issue was recorded as KSB-035.

<a id="upstream-examplesのsamples統合2026-11-09"></a>

## Upstream sample sample integration (2026-11-09)

hello, hello-native, attestation, and tests were integrated into the Makefile of samples directly below the repository.
The original keystone/examples is preserved. Eyrie uses a dedicated script to define 2 profiles and make the app with Make.
Attestor is compatible with external metadata and regular report length. The old tests have CRT, expected end value, and heap.
RECRUIT[Source difference](keystone-examples-integration.md)、[RECRUIT](../../samples/README.md)。
