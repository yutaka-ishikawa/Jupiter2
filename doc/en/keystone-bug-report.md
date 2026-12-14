**English** | [日本語](../ja/keystone-bug-report.md)

<a id="keystone関連不具合報告書継続管理台帳"></a>

# Keystone related bug report and co-management ledger

Registration and update date:2026-11-09(Japan time)<br>
First Edition: This Reposit `c6aa79100` Check and record the following S, 4, Eyrie, SM, driver and port connection.
The date of the discovery of the past is not newly guessed, and the date of the creation of the book will be the date of the following ID.

<a id="取り扱いと状態"></a>

## Handling and Status

Keystone related is a classification of the target system, and all the responsibility and
It is not a meaning to determin. Distinguished source, build environment, K3/OpenSBI transplant, and periminary tools.
Do not report items that do not match up with the upper current current.
This is a report in the repository, not submitted to the upstream issue tracker.

- **Revised**:Fix code is in this repository. It is not limited to the actual machine verification of all conditions.
- **Partial modification**:Some of the subjects have been modified, but remains in the old route.
- **Uncensored**:I checked the problem with the source, but the fix is not implemented.
- **RECRUIT**: Contracts and constraints. Not to handle any bugs that have been determined by itself.
- The method of confirming is distinguished from "real guest observation", "generating machine language", "source confirmation", and "user report".

All PASS reports from the user are received. All PASS reports are pre-installed.
The new 3002/3003 success route and abnormal system are not tested.
New implementation is normally not supported in the profile, and is effective in the explicit qemu-dev profile. All conditions of PMP failure injection, conflict, and actual machine are also included.
Not stipulated from all PASS reports. The past host simulated trial is removed and not used for evidence of current test.

<a id="一覧"></a>

## RECRUIT

| ID | RECRUIT | Main targets and origins | Condition |
| --- | --- | --- | --- |
| KSB-001 | self recursive memset/strlen | SDK/Toolchain dependencies | Revised |
| KSB-002 | Copy 1352-byte report 2048 bytes, copy even if failed | Eyrie Intake Code | Revised |
| KSB-003 | Pre-long inspection and copy result inspection shortage of attestation input | Eyrie Intake Code | Revised |
| KSB-004 | lack of inspection of output size and copy result | Eyrie Intake Code | Revised |
| KSB-005 | SM inspection and variable length working area of sealing argument | SM-input code | Partial modification |
| KSB-006 | reportInput length before validation, data_len lack of inspection | SDK verifier | Revised |
| KSB-007 | random status, getrandom success count, sigs, etc. | Eyrie Intake Code | Revised |
| KSB-008 | freestanding code stack protector dependencies | build/transplant environment dependencies | Revised |
| KSB-009 | Raw loader PIE/GOT/Replacement dependencies | Loader/Transplant environment dependencies | Revised |
| KSB-010 | Eyrie fixed inlet build-id note | Eyrie/The same premise for known upstream | Revised |
| KSB-011 | CMA Start PA 2 MiB Arrangement | Eyrie/placement constraints | Revised |
| KSB-012 | Double DESTROY after explicit DESTROY | SDK Importing Code | Revised |
| KSB-013 | MAX_PAGE_ORDER | Driver/Linux version compatible | Revised |
| KSB-014 | 4 GiB ultra RAM to 32 bit DMA constrained | Driver/K3 transplantation | Revised |
| KSB-015 | FISIZE pre-EID=-1 unsigned judgment | Driver Intake Code | Revised |
| KSB-016 | 64 bit EID slitting | SM porting code | Revised |
| KSB-017 | DESTROY : Free of PMP failure | SM porting code | Revised |
| KSB-018 | RUN/RESUME | SM/OpenSBI transplantation | Revised |
| KSB-019 | Double frame/status/PC update | SM/OpenSBI transplantation | Revised |
| KSB-020 | TOR PMP readback inspection rejected | K3 PMP Transplant | Revised |
| KSB-021 | HSM Stop and shutdown | K3/OpenSBI Integration | Revised |
| KSB-022 | Carray driver table is not updated with config change | OpenSBI build integration | Revised |
| KSB-023 | reportUninitialized at the end of unuse data | SM-input code | Revised |
| KSB-024 | 8 bit loop counter w | SM Crypto Library | Revised |
| KSB-025 | link the verifier to naative eapp and unresolved the canary reference | Verification Integration | Revised |
| KSB-026 | Performs mitigated commands with gp uninitialization in the native entrance | SDK/native build integration | Revised |
| KSB-027 | STOP Condition Change/Unuse a1 Identification before Request Inspection | SM-input/OpenSBI transplantation contract | Revised |
| KSB-028 | QEMU does not apply M_TIMER policy platform sampling | OpenSBI Transplant | Revised |
| KSB-029 | Short sampling of makeself read checksum error detection and cutting | External development tool/test path | Revised |
| KSB-030 | ''' ''' '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' | SM/OpenSBI Link Transplantation | Revised |
| KSB-031 | Suspended after timer cancellation with past Sstc off 0 | Current is all PASS and past cause not confirmed | Required (History only) |
| KSB-032 | multimem enabled and error handling | SM plugin/K3 build integration | QEMU PASS |
| KSB-033 | Driver IDR after FISIZE failure | Linux driver | QEMU PASS |
| KSB-034 | PMP when returning to host for new backing | Unpublished draft of this work | QEMU Repetitive PASS |
| KSB-035 | SDK host resource lack | Existing SDK and Source Verification | Not fixed, not recalled 4000 pages |
| KSB-036 | Uninitialize untrusted example | Upstream Sample Intake Source | QEMU PASS (original version) |
| KSB-037 | tests 0 even if the sampling fails, unmatched retval search destination | Upstream examples/tests | QEMU PASS (original version) |
| KSB-038 | ''' ''' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' ''' '' ''' '' '''' ''''''' ''''''' '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''' | depend on host account permission | QEMU PASS |
| KSB-039 | New common sampling does not ship Linux syscall OCALL | BOOKING | QEMU PASS |
| KSB-040 | attestor's own 2048-byte forwarding/status unchecked | ↑ PAGE TOP | QEMU PASS (original version) |
| KSB-042 | RESUME after EXIT allowed re-initiation | EXIT transition to STOPPED that can resume | Add EXITED and check re-revocation and DESTROY with 16 hart QEMU |
| KSB-043 | DESTROY becomes unrecoverable due to the temporal conflict of PMP updates | K3 Transplantation HSM/PMP admission | QEMU |
| KSB-044 | 'PMP rollback' does not inspect the result of '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' | SM 's 's 's 's 's 's 's 's 's 's 's 's 's 's ''s ''' ''' ''' ''' ''' ''' ''' ''' ''' ''' '''' ''' ''''''''' ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''' | Pre-demonstration by source confirmation and failure injection |
| KSB-045 | The number of pages instead of the MPXY shared memory bytes | OpenSBI Intake Code, Upstream Corrected | Fixed `d32afa86c`)・Real guest not verified |
| KSB-046 | u32 overflow of MPXY attribute range | OpenSBI Intake Code, Upstream Corrected | Uncensored/Sauce Verification, Unvalidated Guest |
| KSB-047 | PMU counter index | OpenSBI Intake Code, Upstream Corrected | Uncensored/Sauce Verification, Unvalidated Guest |
| KSB-048 | PMU event info size multiplication overflow | OpenSBI Intake Code, Upstream Corrected | Uncensored/Sauce Verification, Unvalidated Guest |
| KSB-049 | DBTR Tear Range Overflow and React-end Denial | OpenSBI Intake Code, Upstream Corrected | Uncensored/Sauce Verification, Unvalidated Guest |
| KSB-050 | RPMI shared queue minimum capacity inspection shortage | OpenSBI transport | Uncensored, DT-dependent, Unvalidated Guest |
| KSB-051 | RPMI queue_id=count | OpenSBI transport | Uncensored/Sauce Verification, Unvalidated Guest |
| KSB-052 | SBI extension name string exceeding capacity | OpenSBI Common Processing and Upstream Corrected | Uncensored, Extended Columns, Capacity Dependent, Unvalidated Guest |
| KSB-053 | Updated the target hart start-up context before denying HSM | OpenSBI Common Processing and K3 admission integration | Uncensored/Sauce Verification, Unvalidated Guest |
| KSB-054 | domain subset | OpenSBI old path and upstream correction | Uncensored/Sauce Verification, Unvalidated Guest |
| KSB-055 | RPMI CPPC request field order before upstream modification | OpenSBI wire ABI/Regular compatibility | Candidates・K3 server align waiting |
| KSB-056 | PMU FW counterSearch index | OpenSBI Intake Code, Upstream Corrected | Uncensored/Sauce Verification, Unvalidated Guest |
| KSB-057 | RAM FIT creation is not possible to handle ESOS configuration and LZO | The Repository of the Real Machine | Only fixed and host inspection |
| KSB-058 | Jupiter2 RPMI Dismatched in small area and 4 KiB PMP particle size stops | K3/OpenSBI domain registration and Keystone integration | KSB-059 stops the particle inspection pass by confirming the actual machine |
| KSB-059 | Exceeds 16 in real machine root PMP 14 + Keystone minimum 3 | K3 real machine and current slot allocation limit | X100 root placement and SM initialization are confirmed, A100 is stopped by KSB |
| KSB-060 | boot preflight also refuses RCPU protection with regular root lock | K3 root PMP and later admission contract | X100 confirms the validation of the regular lock, A100 stops at KSB : 2 |
| KSB-061 | You can also cancel the reservation of other users when sharing bottom PMP slot release | SM PMP region allocator | Candidates, SM-compiled, unverified |
| KSB-062 | K3 OS/UTM slot switch to allow OS memory | K3 PMP fallback and Enclave switch | Candidates, SM-compiled, unverified |
| KSB-063 | UFS power mode/descriptor communication fails after RAM startup | Jupiter2 RAM start-up / U-Boot UFS | Check UFS and Linux launch after reference configuration and ESOS matching |
| KSB-064 | ref ESOS binding script description matching and conf_dual unmatched | When applying the third party K3 procedure to this input | Avoidance implementation by integrated constraints and explicit configurations, and host inspection |
| KSB-065 | FSBL successfully handles ESOS start failure and RAM additional FIT is also misrepresented | Reference U-Boot and Seller ESOS Integration | core 1Response wait failuresFind real-machine observation and diagnostics |
| KSB-066 | RCPU entry of the diagnostic version is displayed as 0 in SPL | This repository diagnostic patch and static printf | Check the actual machine for display correction |
| KSB-067 | Reference SPL DT core 1 starter is unmatched with the seller ESOS ELF entry | Integration of fixed reference FSBL and this seller ESOS | Fixed both core responses to be confirmed and stopped in KSB-068 |
| KSB-068 | After both RCPU responses, the last display before the OpenSBI delivery is not output | RAM startup and Seller OpenSBI/DT integration | KSB-069Resolved U-Boot |
| KSB-069 | DT RPMI queue for OpenSBI is unmatched with the ESOS enabled server included | Reference U-Boot DT and Seller ESOS Integration | Check U-Boot, UFS, and Linux launch after matching correction |
| KSB-070 | Linux DT enables direct controller in SM M-only mailbox page | Bianbu Linux DT and K3 SM | DTB : Determination of unmatched agreements and alias DTB : Limited revision candidates |
| KSB-071 | 16 PMPs of X100/A100 are fixed | K3 Keystone root placement and PMP proof management | Two successful candidates for mixed-use and QEMU real Linux, hello actually stops at KSB-Series3 |
| KSB-072 | QEMU recision test does not include the actual machine's mixed PMP, particle size, and sampling conditions | Jupiter2 partial model and test range limitation | Mixed PMP/4 KiB option implementation, real machine equivalent sampling unmounted |
| KSB-073 | 16 CPU start, two hello host pods stop by load access fault | K3 Independent UTM Allocation and Host PMP Reconstruction | SM fix・Real QEMU old version of the fault reproduction, modification version hello two kinds of 8 times PASS, real machine retest wait |
| KSB-074 | OPTEED's call source, message length, and shortage of inspection of the switch result | OpenSBI Insertion Code and K3 Keystone Switching Guard Connection | Fixed `4b0f75220`) Real guest MPXY is not verified |
| KSB-075 | Override the Sstc timer time period by changing domains | OpenSBI domain context `stimecmp` No | Cancel the test change and not confirm the impact of the same time |
| KSB-076 | K3 Keystone initial PMP setting stops at OP-TEE pre-launch | PMP inspection and placement of K3 transplant assume Linux affiliation at startup | K3 Check the 16 hart initialization of OP-TEE and the main hart Linux delivery in QEMU |
| KSB-078 | Linux cannot start the sub-hart after OP-TEE pre-start | Existing domain end requires internal HSM stop, K3 is not fully stop | Implement the internal stop of the first handing and check the start of Linux 16 CPU with K3 QEMU |
| KSB-079 | Keystone DESTROY can not be retryed in PMP update conflict with OP-TEE | Mixing of other trials and existing DESTROYING isota | K3 QEMU `-EAGAIN` Retry, Disposal, TA response after close |
| KSB-080 | 16 CPU Parallel TA Tests of OP-TEE Timeout with PMP Detail Log | Output all PMP placement area to UART each time by switching the OpenSBI | Reduces the output of the execution and confirms the concurrent TA response with K3 QEMU |
| KSB-081 | Keystone RPC return fails during delay DESTROY | MPXY routes do not retry PMP booking conflicts and Linux will continue to process responses | Retry MPXY requests on Linux and confirm TA response with K3 QEMU close conflict |
| KSB-082 | Stopped by external interrupt during the Enclave run of the guest | M-mode IPI via IMSIC does not process trap for Enclave | K3 QEMU to process Linux RFENCE and confirm completion of TA and Enclave |
| KSB-083 | The guest stops at the OP-TEE vice-hart initialization | Stop the side hart when the HSM is launched | Fixed to retry the acquisition and confirm the force conflict and iteration start with K3 QEMU |
| KSB-084 | QEMU fTPM module registration timeout | OP-TEE running hart is removed from the destination of SBI software IPI for Linux | Fixed to hold IPI to Linux. 16 hart QEMU succeeded in the same room test with fTPM |
| KSB-085 | All hart PMP updates fail at Parallel ATE/DESTROY | hart stops at local switched gate competition. Even fixed number of times, early strikes | Checking the PMP status and waiting for the program |
| KSB-086 | Enclave 's ''' '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' | PMP : Waiting for the program and waiting for RFENCE | Processing local RFENCEs in the wait for the program. The 16 hart simultaneous execution test after the correction passes 5 times |
| KSB-087 | NV_Write succeeds when fTPM failure | NV rewrite failure is not transmitted to TPM result in existing implementation of the adopted fTPM TA | 16 Check with hart QEMU. Uncensored |
| KSB-088 | OP-TEE do not start with a lack of input DTB | No path to DTB and initramfs for living | Add generation script and input DTS |
| KSB-089 | OP-TEE `/init` Stop by the instruction access fort | Check the Linux reservation leak of PMP area for startup DTB. Fort physical address at the time of report is not confirmed | Add a reservation and check the recursions with existing resident tests |
| KSB-090 | FTPM device is not created with default isotype DTB | `microsoft,ftpm` Node is not defined | Added fTPM node to DTS for living |
| KSB-091 | fTPM and IMA guest initialization timeout | Fixed DTS checks random seed missing when starting. The cause of timeout is not confirmed | New seed sampling for each test |
| KSB-092 | Start of the same RAM of the actual machine stops by PMP initialization of OpenSBI | Check the 21 equivalents from the included FIT and UART | Pico-ITX fixed positioning is implemented. The PMP initialization of OpenSBI is passed on the board and the Core start is reached. |
| KSB-093 | OP-TEE startup DTB for real-machine living read-only | OP-TEE external DTB initialization and R rights in the area are unmatched | Check the copy and start Core on the board UART |
| KSB-094 | Supported MPXY initialization fails to continue to start | FDT driver failure does not return to the generic platform | K3 Keystone configuration returns failure and checks QEMU stop before delivery to S-mode |
| KSB-095 | OP-TEE alone concurrent TA test | 16 Return from OP-TEE by timer interrupt with hart K3 QEMU and continue to retry | Fixed a competition before the OpenSBI switch. Passed 10 QEMU alone tests |
| KSB-096 | fTPM/IMA test guest stops before Linux starts | PMP readback after the start ledger update fails with temporary locking conflict, the sub-hart stops | Updated to order of acquisition of ledger. QEMU started 40 times in the modified version with KSB-097 |
| KSB-097 | Sub-hart launch request from OP-TEE fails intermittently | If another hart HSM start processing is using a shared gate, the issuer of the startup request fails immediately | First launch and get on Linux again. Pass fTPM/IMA with the fix version of KSB-096 |
| KSB-098 | Unable to go to U-Boot after registering OP-TEE with actual USB RAM startup | Secure OpenSBI domain context `SBI_ENOMEM (-1004)`.QEMU 106 Check the depletion of the assigned control frame in KiB configuration | Fixed the included FIT to 192 KiB. Passed QEMU in the same room and confirmed to the U-Boot body prompt with the actual USB RAM start. |
| KSB-099 | FIT for Pico-ITX does not start Linux vice hart 1-15 | Reopened with Hardware HSM after OP-TEE. OpenSBI omitted PMP settings and failed to read frame 0 | `223c5f2` Implement PMP reconfiguration. Check the retention and loss time with QEMU. Check the PMP reconfiguration and 16 CPU start of the vice hart 1-15 on the board |
| KSB-100 | Initialization of built-in watchdog with Pico-ITX bundled FIT panic | `spa_wdt_probe()` var ''' '' '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' | `223c5f2` MMIO brokerage is added. In real time, go through watchdog initialization and check login. Reset by watchdog is not tested |
| KSB-101 | Linux command becomes unstarted immediately after fTPM TA placement of the actual machine | Rust coreutils `install -D` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `/lib` replace the link to the real directory and lose the path to the dynamic loader | Separate directory creation and file placement.[Recovery and Retest](#ksb-101) |
| KSB-102 | U-Boot fails to make FDT memory reservation with Pico-ITX RAM startup | Initrd, framebuffer, RCPU1 and M-mode duplicate bookings will be alerted by the same launch | Removed duplicate bookings of old initrd and RCPU1. Check fTPM and IMA recursive with QEMU. Unchecked framebuffer and actual aircraft warning.[RECRUIT](#ksb-102) |
| KSB-077 | Keystone PMP Initialization Keeps Setting Bits Another Frame | `pmp_init()` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `PMP_SET` Reuse the update value between loops | Fixed to erasure by frame in K3, and QEMU eliminates the refusal of frame 13 |
| KSB-041 | Remove load and 2 OCALL loops when intestor integration | Changes in the integration of samples | Recovered / Sstc on/off QEMU PASS |

"Input code" means that you can check the code before the modification in this repository.
The latest revision status of upstream and upstream locations other than KSB-010 and KSB-045 to 056 is not newly matched in this ledger.

<a id="ksb-001-sdk-memsetstrlenが自身を呼ぶ機械語になる"></a>

## KSB-001: The machine term that the SDK memset/strlen calls itself

- **RECRUIT**：[SDK app CMake](../../keystone/sdk/src/app/CMakeLists.txt)、[string.c](../../keystone/sdk/src/app/string.c)。
- **Symptoms and Conditions**:Optimization build random number eapp exits before OCALL.
  Disability VA `0x3ffdfff0`,128 KiB User Stack Bottom End `0x3ffe0000` 16 bytes lower.
- **Causes and Effects**: Convert byte loop to mset/strlen call.
  In particular, 4098 bytes’ storage initialization enters the byte loop side of the memset, and consumes the stack with the same argument recursion.
- **Default**: Check the self-call to the linked eapp with string.c.o before the SDK has been modified.
  The ELF is required for the user’s strict PC→ instruction, but it is matched with the lower end of the log stack.
- **RECRUIT**：`2c99fb066`.eapp archive to freestanding/no-builtin, GCC string.c
  loop pattern[Checking machine](../../scripts/check-keystone-eapp-string.py) add to build.
- **RECRUIT**:Fixed object fails, and then succeeds.S
  The user has a full version PASS report. It is not the result of the standard GCC/Clang version.
- **RECRUIT**：[Stop and Retest](keystone-sdk-string-recursion.md)。

<a id="ksb-002-report出力の固定2048-byteコピー"></a>

## KSB-002: Fixed 2048-byte copy of report output

- **RECRUIT**：[Eyrie syscall](../../keystone/runtime/call/syscall.c) ATTEST_ENCLAVE.
- **RECRUIT**:SM/S.A.R. Report is 1352 bytes, but `copy_to_user(..., 2048)` fixed.
  This copy does not depend on the SBI. It does not include the guest reproduction of the source confirmation or an abnormal case.
- **RECRUIT**:Apps with 1352 bytes as specified will be writing to 696 bytes.
  may be affected outside or before the work buffer report.
- **Discovered Status**:Uncensored. 3002 is disabled on K3 side, but the copy processing of the Eyrie side is not included separately.
  SM does not handle this copy without being executed only by not responding to the problem.
- **Original revision plan**: Copy the exact sizeof of the common type only when succeeded. Return value confirmation, buffer initialization and erasure.
- **Acceptance Test**:1352 bytes and before canary, failed status output changes, copy fault error Propagation.
  [Simultaneous implementation plan C4](keystone-sbi-3002-3003-joint-plan.md) Contact Us

Updated (3002/3003 common implementation): Copy the common report size 1352 bytes only when succeeded and check the copy result.
The implementation and build results are [RECORD](keystone-sbi-3002-3003-implementation.md) See
New guest normal/unusual system has code created, but unconfirmed integration. See this update history for revision commit.

Note: The original attestor itself remains 2048-byte OCALL forwarding as KSB-040
A new copy of the simplicity is compatible with regular and successful tests, but it is not modified.

<a id="ksb-003-attestation入力コピー前の検査不足"></a>

## KSB-003: Insufficient inspection before attestation input copy

- **RECRUIT**: Same Eyrie 3002 route.
- **RECRUIT**: Call copy_from_user before inspecting the 1024 upper limit of arg2, and do not check the result.
  You can handle excessive input, partial copy or malfunction VA for runtime work buffer as normal input.
  The length inspection of the SM side does not protect the copy of the already done Eyrie.
- **Discovered Status**:Uncensored, Source Verification. Even if 3002 is disabled on SM, pre-processing is required.
- **Test**:Check the length, overflow, and all VA ranges first and confirm the copy result.
  0/1024/1025, NULL, VA, boundary and return of subsequent normal request with real QEMU.

Updated (3002/3003 common implementation): Check the length and VA at the common runtime entrance first and send copy error.
The implementation and build results are [RECORD](keystone-sbi-3002-3003-implementation.md) See
New guest normal/unusual system has code created, but unconfirmed integration. See this update history for revision commit.

<a id="ksb-004-sealing出力capacityとコピー結果の検査不足"></a>

## KSB-004: lack of inspection of sealing output capacity and copy result

- **RECRUIT**:Eyrie's GET_S[SDK Type](../../keystone/sdk/include/app/sealing.h)。
- **RECRUIT**: 192 bytes. The current runtime only checks the capacity limit, accepts small values,
  Copy only the capacity passed after success. The return value of input and output copy is not confirmed.
- **RECRUIT**: Copy the incomplete key struct to the outside of the struct with large capacity,
  copy fails to be passed to the caller. Actual residual contents and abnormal execution are not verified.
- **Discovered Status**:Uncensored. 3003 is disabled on current K3 SM.
- **Test**: Minimum 192 capacity inspection, copy only 192 at success, copy error Propagation and work buffer erasure.
  capacity 0/191/192/193, final canary, check the va.

Updated (3002/3003 common implementation): Check capacity>=192 and return only 192 bytes when succeeded. Clear both operations.
The implementation and build results are [RECORD](keystone-sbi-3002-3003-implementation.md) See
New guest normal/unusual system has code created, but unconfirmed integration. See this update history for revision commit.

<a id="ksb-005-sm-sealingの引数検査とvla"></a>

## KSB: SM sealing argument inspection and VLA

- **RECRUIT**：[get_sealing_key](../../keystone/sm/src/enclave.c)、[sm_derive_sealing_key](../../keystone/sm/src/sm.c)。
- **RECRUIT**:Input identifier according to length `info[MDSIZE + key_ident_size]` Secure to SM stack.
  The helper does not have a contract to fully inspect the length, addition overflow, and the scope of the EPM.
  The sealing route is directly used to guide and output the pointer passed.
- **RECRUIT**: Enabled in unchecked manners may handle excessive working areas or uncontracted addresses.
  3003Unenabled input is not executed in the valid version. In the current K3, it is refused in advance.
- **Discovered Status**:Uncensored. Only the limit of Eyrie is not a SM-delivered warranty.
- **Test**: 4096-byte limit, EPM ownership, PA contract, overflow, fixed-end workspace
  Verify the return of the request for the maximum length, excess, UTM, other EPM and SM areas.

Updated (3002/3003 common implementation): K3 3003 is disp-fitted to new common service, implementing the upper limit, ownership, and fixed workspace. Some modifications are made because the old helper/VLA for general purpose platform remains.
The implementation and build results are [RECORD](keystone-sbi-3002-3003-implementation.md) See
New guest normal/unusual system has code created, but unconfirmed integration. See this update history for revision commit.

<a id="ksb-006-report-verifierの入力境界検査"></a>

## KSB-006: Input boundary inspection of report verifier

- **RECRUIT**：[Report.cpp](../../keystone/sdk/src/verifier/Report.cpp) fromBytes/checkSignaturesOnly etc.
- **RECRUIT**:fromBytes reads fixed sizeof without input bytes. In signing validation, report data_len is
  There is no processing to check the maximum 1024 before using it. The inspection of the stringfy side is different from the inspection of the sign verification entrance.
- **RECRUIT**: An intra-range reading is concerned when the wrong raw report or data_len is specified.
  If only fromBytes, the API contract and inspection are maintained because the calling source capacity contract is also related.
- **Discovered Status**:Uncensored, Source Verification. Crashes and other execution reproductions are not carried out.
- **Test**: Checked inlet with length, data_len upper limit, JSON negative/over-large value inspection.
  Short input and fraud are rejected before signing or displaying.

Updated (3002/3003 common implementation): Added length fromBytesChecked/fromJsonChecked and data_len upper limit, sampling format, and external pin inspection. The old fromBytes caller remains a traditional capacity contract.
The implementation and build results are [RECORD](keystone-sbi-3002-3003-implementation.md) See
New guest normal/unusual system has code created, but unconfirmed integration. See this update history for revision commit.

<a id="ksb-007-randomgetrandomの戻り値引数処理"></a>

## KSB-007: Return value and argument processing of random/getrandom

- **RECRUIT**:Eyrie call/sbi.c, util/rt_util.c, call/sbi_w.c and page_swap locations.
- **Before**:a0 get a1 as a random number without checking status, and the asm a1 output is not sufficient.
  rt_util_getrandom does not reflect the success of a copy or SM to the number of bytes requested. Directly in uintptr_t write
  ignores sags, and sag_getrandom ignores sags.
- **RECRUIT**: Treat RNG failure as success value, handle write failure successfully, etc.
  It does not mean that non-aligning is always useful on all CPUs.
- **Revised**：`867a23e57`.checked a0/a1 API, end count copy, status/errno Propagation, vargs and VA inspection.
  AT_RANDOM and swap key acquisition do not ignore failure.
- **RECRUIT**:All validity PASS related reports including real guest matrix.
  Not covered with all unsourced hardware RNG errors and all partial-copy routes.
  [3001 mount record](keystone-sbi-3001-implementation.md) See

<a id="ksb-008-freestandingコードとstack-protector"></a>

## KSB-008: freestanding code and stack protector

- **RECRUIT**:Regulation to default settings for Linux compilers. Not limited to all upstream builds.
- **RECRUIT**:Eyrie/native app, etc. does not provide stack-canary/libc support and fails to build/link.
- **Revised**：`fc7fe2044`-fno-stack-protector is available only for freestanding targets.
- **BASE・CONFIRM**：[cumulative record 1](keystone-cumulative-changes.md).Cross-build success in the future.
  Not support for the protection of the entire host program.

<a id="ksb-009-raw-loaderのpiegot依存"></a>

## KSB-: Raw loader PIE/GOT dependency

- **Condition and Impact**:raw image is copied to EPM, not re-placed ELF, but via GOT
  Stack or absolute address dependencies remain, and you can't set the correct stack.
- **RECRUIT**:loader and transplant tool chain combination. No reconcillation with upstream radar.
- **Revised**：`f1c0678e5`.PC relative lla, PIE/PIC/GP relaxation dependency removal, no-relax/GOT sampling.
- **RECRUIT**:Inlet placement check and subsequent build. Details[cumulative record 2](keystone-cumulative-changes.md)。

<a id="ksb-010-固定入口でbuild-idを実行"></a>

## KSB-010: Run build-id on the fixed entrance

- **RECRUIT**:mepc=0xffffffc0000000, mcause=2, mtval=4 in GDB.
  GNU build-id note header was placed at the entrance.
- **Cause**:A combination of the link placement that does not guarantee the start code to the top with the loader flying to the fixed entrance.
  ↑ PAGE TOP `b8c2385355b2afb5b94a4e5dc503936f1502b972` I have confirmed that the same premise was in the past.
  The build-id generation condition does not always occur in all upstream environments.
- **Revised**：`345f9d2bd`.Special entry section, top position, ENTRY, refuge, note removal.
- **RECRUIT**:Real guest hello success report, link inspection.[Details and GDB Evidence](keystone-eyrie-entry-build-id.md)。

<a id="ksb-011-cma開始位置と2-mib-leafの整列制約"></a>

## KSB-011: CMA start position and 2 MiB leaf alignment constraints

- **RECRUIT**:256 M.C. aligning assert, OCALL ends in PA=0x104f00000 of MiB grade EPM.
- **Cause**: Select 2 MiB leaf in large EPM, but CMA does not guarantee the start alignment.
- **RECRUIT**:Eyrie's existing placement constraints are subjected to new CMA-securing methods.
- **Revised**：`87efe630c`.Unaligned part is 4 KiB leaf, ensuring the required page table and free_base update.
- **RECRUIT**:build/inlet inspection. The full validity PASS report contains 256 MiB normal system, but
  Not the meaning of verifying all PA placements and sizes.[cumulative record 9](keystone-cumulative-changes.md)。

<a id="ksb-012-sdk-destroy後のeid残存"></a>

## KSB-012: EID residue after SDK DESTROY

- **RECRUIT**：[KeystoneDevice.cpp](../../keystone/sdk/src/host/KeystoneDevice.cpp)。
- **Causes and Effects**: The same DESTROY ioctl is reissued until the eid is enabled even after the explicit detroy success.
- **Revised**：`0977df6be`. Set the eid=-1 only after success and hold the ID when failing.
- **RECRUIT**: Normal system using the actual guest explicit DESTROY. Details are cumulative record section 7.

<a id="ksb-013-最大buddy-orderの境界判定"></a>

## KSB-013: Buddy order boundary judgment

- **RECRUIT**：[keystone-page.c](../../keystone/linux-keystone-driver/keystone-page.c)。
- **Cause**: MAX_PAGE_ORDER is inclusive, but the same as the old MAX_ORDER `<` . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
- **RECRUIT**:You can fail to secure MiB class EPM without trying the maximum order that can be secure.
- **Revised**：`6c32be5b3`.Distinguished inclusive/exclusive per version.
- **RECRUIT**:4 MiB buddy securing real log and subsequent test.[Large capacity EPM](keystone-large-epm.md)。

<a id="ksb-014-k3高位ramとdma制約"></a>

## KSB-014: K3 High Level RAM and DMA Constraints

- **Causes and Effects**:K3 RAM is 4 GiB or higher, but in the case of 32 bit DMA mask/DMA32 premise area
  CMA reservations are not available. CPU PA and DMA handle are also required to be handled as a separate concept.
- **RECRUIT**:The platform constraints of existing driver are not the upper current malfunction in all platforms.
- **Revised**：`6c32be5b3`.64 bit DMA, dma_alloc_pages, CPU PA/releasing handle isolation.
  Initialization of the status of securing and release is also maintained simultaneously. CMA's explicit reservation is the setting requirement of the startup side.
- **RECRUIT**:256 MiB class CMA[Large capacity EPM](keystone-large-epm.md)。

<a id="ksb-015-finalize前のunsigned-eid-sentinel"></a>

## KSB-015: Unsigned EID sentinel before FI

- **RECRUIT**：[keystone-ioctl.c](../../keystone/linux-keystone-driver/keystone-ioctl.c)。
- **Cause**:Uncreated eid=-1 is stored in unsigned,`eid >= 0` Determines the necessity of SM DESTROY.
- **RECRUIT**:You can pass an unauthorised EID to SM even in cleanup before FI IZE and prevent the release of the driver resource.
- **Revised**：`6c32be5b3`.unsigned -1 and express comparison.
- **Validation Range**:Confirmation of source and modification in differential. The actual guest cover of the failure position is not confirmed.

<a id="ksb-016-eid全幅検査前の32-bit切り詰め"></a>

## KSB-016: 32 bit slitting before EID fully-width inspection

- **RECRUIT**：SM DESTROY/RUN/RESUME helper。
- **RECRUIT**:64 bit SBI arguments can be a valid ID for the value outside the range when converted to narrow enclave_id.
- **Revised**：`cc885e6ad`.Check the original value before the type conversion and check INVALID_ID.
- **RECRUIT**:Disabled ID test for source/fixing difference, current ecall.
  Not included in the current guest test of all employees who changed the high bit.

<a id="ksb-017-destroyの所有権とpmp解除失敗"></a>

## KSB-017: Ownership and PMP Unlocking Failure of DESTROY

- **Cause**:ALLOCATED/DESTROYING was also included in the target, and it was able to release and return resources even after global PMP cancellation failure.
- **RECRUIT**: Reuse of the physics page of the unclear protection state with the overlapping of disposal.
- **Revised**：`cc885e6ad`. Manage the transition to DESTROYING with the same lock and
  If PMP release fails, the error is returned by holding unreleased resources.
- **RECRUIT**:Recreate with TES/DESTROY in current guest. Failure injection and conflict cover are not confirmed.
  [2002/2003Report](keystone-sbi-2002-2003-fixes.md)。

<a id="ksb-018-pmp失敗を無視したcontext切替"></a>

## KSB-018: Context switch that ignores PMP failure

- **Causes and Effects**:host context, etc., and PMP settings can be set and switched even if it fails.
- **RECRUIT**:This does not have a bulk attribution to the upstream because it includes a failure agreement between SM and OpenSBI and PMP API.
- **Revised**：`cc885e6ad`.Change the context only after the configuration succeeds, and restore state/thread reservations when failing.
  If the permission is not restored, it will stop without returning to the host.
- **RECRUIT**: Normal Run/STOP/RESUME/EXIT is currently a guest test. All injections of PMP failure and recovery failure are not confirmed.

<a id="ksb-019-opensbiの復帰フレームとkeystone-abi"></a>

## KSB-019: Keystone ABI with OpenSBI return frame

- **Condition and Impact**:RUN/STOP/RESUME/EXIT
  Zero/a1/PC/A1/PC/A1/PC/A1/PC/A1/PC/A1/PC/A1/PC/A1/PC/A1/PC/A1/PC/A1/PC/A1/PC/A1/PC/A1/PC/A1/PC/A1/PC/A1/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC/PC////PC//////PC/PC/PC/PC/PC////////PC///////PC/PC//////////////////////PC/PC/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
- **RECRUIT**:This OpenSBI transplant connection part.
- **Revised**：`75f5c0377`.skip_regs_update etc. restore processing is centralized and keep status ABI.
  K3 timer policy adjustment is not proof of timer case.
- **RECRUIT**:Coordination normal lifecycle/OCALL trial. Details are cumulative record section 4.

<a id="ksb-020-k3のtor読み戻し検証が無条件拒否"></a>

## KSB-020: Unconditional denied K3 TOR readback validation

- **RECRUIT**:CMA is successfully secure and Groonga is 100003 (PMP_FAILURE) fails.
- **Cause**:K3 transplant verified PMP setting explicitly rejects TOR. For NAPOT of OpenSBI pmp_get
  I could not use the comparison as it is to verify the TOR section.
- **Revised**：`59a848b72`. Validate the status of the upper and lower boundary, mode, authority, and UNSET status of CSR.
- **RECRUIT**:Reaching the ATE and reporting all validation PASS. All hart CSR abnormal injections are not confirmed.
  [TOR Causes and Fixes](keystone-tor-pmp.md)。

<a id="ksb-021-hsm停止禁止とsystem-resetの衝突"></a>

## KSB-021: HSM Stop and System Reset Collision

- **RECRUIT**:Hart invalid state and failed stop hart in shutdown without running Keystone.
- **Cause**: All hart maintenance K3 policies and OpenSBI end sequences are unmatched. QEMU syscon reset driver is not set.
- **Revised**：`4011d1c9d`.Reset permissions are passed directly to platform reset and syscon is enabled.
- **RECRUIT**:build and driver recordings are confirmed. Currently run-all is not a suite to inspect the success of shutdown/reboot.
  Check the actual power disconnection and restart separately.[reset](keystone-system-reset.md)。

<a id="ksb-022-carray生成とconfig依存関係"></a>

## KSB-022: Carray generation and config dependencies

- **RECRUIT**:defconfig update did not update the driver list of existing builds, and syscon was not registered.
- **RECRUIT**:OpenSBI's carray generation rule. Keystone SM itself does not categorize it.
- **Revised**：`4011d1c9d`.Add KCONFIG_AUTOHEADER dependency to the generation rule.
- **RECRUIT**: The previous build survey and the modification difference.[reset](keystone-system-reset.md) Detailed

<a id="ksb-023-sm-reportの未使用data末尾が未初期化"></a>

## KSB-023: Uninitialized SM report data end

- **RECRUIT**：[attest_enclave](../../keystone/sm/src/enclave.c)。
- **RECRUIT**: Copy the local struct report to data only bytes.
  The output is the whole struct, so the contents of unuse data terminal is also passed in size<1024.
- **RECRUIT**:The possibility of including the residual contents of SM stack in report. The unspent end is not signed.
  A step problem that will complete the 1352-byte report in SM, unlike the 2048-byte copy KSB-002 on the Eyrie side.
- **Discovered Status**:Uncensored, Source Verification. 3002 is disabled in current K3, so actual leakage content is not observed.
- **Test**:Report is zero-initialized and keeps existing format that only sign the input size.
  0/Receive short data/1024, check the unuse end 0 in continuous request with QEMU.

Update: Implemented the initialization of the old attest_enclave struct and the overall initialization of the new K3 common workspace.
Build Verified, Report Last 0 Real guest test has been created and unrun.

<a id="ksb-024-hkdf最大出力でloop-counterがwrapする"></a>

## KSB-024: Loop counter is w with sampling F maximum output

- Registration date:2026-11-09. Status: Modified (Changes to this common implementation).
- Target: hkdf_sha3_512.c hkdf_expand.
- Cause: The maximum output of 255 blocks is 255 blocks, but the loop variable was also unsigned char, so
  After i=255, tap w to 0 and not to be able to log. Copy position using i-1 can be out of range.
- BASE: Maximum length test, div_ceil, loop variable and copy-type source check. This 3003 output 128 bytes is 2 blocks,
  This maximum length case is not applicable. Comparison with the upper current is not carried out.
- Fixed: Set the loop variable to int and pass it to HMAC.
- Verification: Check the actual QEMU initialization using all SM compile/link and normal 32/128-byte KDF.
  The execution test of up to 16320-byte KDF is not carried out. The API of 3003 does not publish any KDF output length.

<a id="ksb-025-hosted-verifier-archiveのnative-eappへの流用"></a>

## KSB-Series: sampling to native eapp of sampling verifier archive

- Registration Date:2026-11-09. Status: Modified (Updated).
- Target: SDK verifier CMake and verifications/crypto/Makefile. This 3002/3003 integration was introduced.
- Symptoms: __stack_chk_guard/__stack_chk_fail is unresolved when the crypto eapp link is in the user environment GCC 13.
- Cause: Normally link libkeystone-verifier.a for Linux to nostdlib eapp.
  verify/sha3/ge/fe etc. in archive has a stack protector reference, and the final link
  -fno-stack-protector can not remove the reference of the compile object.
- BASE: User-Attached link log. Not attributable to upstream Keystone failure.
- Supported: hosted verifier maintains C-primitive only to separate archive in native settings.
  Rebuild in the force stack-protector setting, and check the archive reference and final nostdlib link.
- Fixed: libkeystone-verifier-eapp.a was newly built and C primitive was added.
  -ffreestanding/-fno-builtin/-fno-stack-protector.
  Only crypto eapp uses new archive, and Linux pods use existing archive.
  Check the new archive canary/C++ runtime dependency when the SDK build.
- Verification: The SDK and crypto package were built in the force-fstack-protector-st
  Check that the archive contains the canary reference, and the new archive and the final eapp are not left.
  When linking the same eapp to the old archive, unresolved is reproduced, and the contrast confirmation that succeeds when replaced to the new archive is also carried out.
  This is a build problem before the QEMU test and is handled separately from the PASS at runtime.
- Re-run: make crypto update the SDK, eapp, and known values, and QEMU test after install-crypto/install-eyrie.
  This fix commit refers to this report item and the change history of build configuration.

<a id="ksb-026-native-main直入とglobal-pointer未初期化"></a>

## KSB-026: Native main indirect and global pointer uninitialized

- Registration Date:2026-11-09. Status: Modified (Updated).
- Target: Inlet of native eapp, SDK start code, verification link setting.
- Symptoms: crypto both qemu-dev boot load page fault, VA=0xfffffffffffffe28,
  unavailable, store page fault, fault VA=0xfffffffffffffffffffffffffffffffffffffffffffffff 808. 0 report return.
  3001 7 cases and 3002/3003 permission inspection on the host side are PASS.
- Cause: Nostdlib will enter main and not initialize gp by CRT,
  linker relaxation generated gp relative access.
- BASE: Check lw variant,-472(gp), addi output,gp,-2040 etc. to actual crypto ELF.
  If gp=0-472 matches the report fe28, and if unavailable, it matches the symptoms that the output VA is negative.
- Supported: Add dedicated naative start to SDK, initialize gp with Norelax PC relative instruction, and then call to main.
  Change the entrance of the validation naative eapp and check the ELF entrance and the actual order when build.
- Fix: Added keystone_eapp_start to crt.S in SDK. Initialize gp with lla in noelax/norvc.
  root build target hello-native and all native verification entries and archives are not allowed.
  eapp with libc remains the existing CRT. The original linker script is not changed in the old native sample.
- Verification: A test when build that matches the actual ELF entrance and AUIPC/ADDI calculations : 1__global_pointer$.
  QEMU user-mode SDK start-up probe, main direct entry is gp unmatched (41), new entrance is normal exit(0).
  This probe is an independent CPU test using Linux exit, not an OpenSBI/SM simulated or integrated PASS.
  The SDK, hello-native, and all guest packages and known regenerate successfully. Guest suite rerun has not been confirmed.
  The PC-compatible ELF for the user environment needs to be reconfirmed with the ELF.
  The upstream radar is unconvenience, and it manages as this naative build integration issue.

- Additional User Result: After Corrected in the attachment log.txt (received this time)
  `run-qemu.py --all` PASS all 7 cases qemu-dev 2 boot, unavailable 1 boot, random number.
  The report is not validation of the actual machine.

<a id="要確認事項対象外との境界"></a>

## Required confirmations and boundaries with the outside

- **PA/VA Contract**: 3002, because the existing copy may be handled by MP-based,
  The fact that "not convert to PA" is not a single fixed bug.
  3002/3003 is managed as a conformity issue for the transplant plan that unites the PPM PA.
  I checked the meaning and return of satp/MP, and then became common.
- 3002/3003 Unmounted provider, real machine endorsement, paging additional function, lack of CMA capacity,
  Unmounted/proc or old driver loads are not just a bug in Keystone code.
- The reason why matrix does not show the reason is lack of diagnostics for testing tools,`e1cbdabca` improved
  The cause of stopping the random number eapp body is distinguished from KSB-001.
- This book is not a complete new comprehensive bug investigation.

2026-11-09Added: A copy of attestor and old tests was also adapted to the dedicated CRT in the sample integration.
The original keystone/examples are not re-enabled and the link configuration is not changed.

<a id="ksb-027-stop要求の事前検査と戻り値の明確化"></a>

## KSB-027: Pre-checking and return value for STOP requests

- Status: Modified (registered with the completion of the SBI 3004 implementation).
- Target:SM `stop_enclave`、`sbi_sm_stop_enclave`、Eyrie `sbi_stop_enclave`。
- BASE: Change the fraud request to STOPPED and return UNKNOWN_ERROR after context_switch_to_host.
  helper handles this as a switch succeed, and SDK ends as a non-recoverable error.
  A1 of host return is not explicitly set, and Eyrie's inline asm does not declarate a1 output.
- Origin: Contract for importing STOP and OpenSBI connections. Reproduction in current upstream connection is not confirmed.
- Policy: Before switching except 0/1, I will return to the same enclave in Lille_ARGUMENT.
  2 (STOP_EXIT_ENCLAVE) is not a valid request for STOP. The end is 3006.
  host a1 when STOP succeeds. Maintains the existing timer/OCALL frame storage method.
- RECRUIT[9b7285ae5](https://github.com/yutaka-ishikawa/public/commit/9b7285ae5)「Complete SBI 3004 STOP validation and real guest verification」。
  A1 to host is 0, and the A1 input output of Eyrie asm is also declaration. The dedicated test is to observe real status.
- Verification: Build all verification packages with SM/OpenSBI trace version, SDK, normally/exclusive runtime.
  sbi-errors kernel object is also built. Normally, it is confirmed that the dedicated value is excluded from runtime.
- Unconfirmed: run a real guest on an additional test, because there is no full Module.
  .ko link is not implemented. M_TIMER and M_SOFT can not be distinguished by asynchronous status between timer sections,
  Check the use of SM trace. Do not use all existing PASS reports to new PASS.

- 2026-11-09Addition: Receives the full version PASS of the current Linux after the Sstc coexistence.
  The executable absence of both Sstc profiles is not clearly stated.

<a id="ksb-028-qemuでsstc抑止が適用されない"></a>

## KSB-028: Sstc suppression is not applied in QEMU

- Status: Modified[e4a736519](https://github.com/yutaka-ishikawa/public/commit/e4a736519)). The target is OpenSBI generic initialization and K3 timer .
- Based on 3004 direct yield in user log 3 times, 0 times in total 3boot between timer sections.
  QEMU root compatible is riscv-virtio,qemu, but Sstc suppression is only override of spacemit,k3 etc.
  Recreated that the sstc remains in Boot HART executing Extensions when the same configuration is started.
- Cause: While OpenSBI sets stimecmp on Sstc, SM sets mideleg to 0 and assumes M_TIMER path.
  STIE is disabled when switch to enclave, and the bits not delegated cannot be enabled by enclave command line operation.
- Origin: K3/OpenSBI transplantation in this repository. It is not a bug in upstream Keystone.
- Policy: When CONFIG_K3_KEYSTONE_SM, all generic platforms perform existing Sstc suppression and DT modification.
  QEMU does not force the actual machine's early/final init.
- Verification: Check Boot HART's sstc hiding in real QEMU after modification. Initialization and feature of all hart
  Connect existing radar to both DTs. Uncheck Linux suite rerun.

- Current formula:[bff3e8dcb](https://github.com/yutaka-ishikawa/public/commit/bff3e8dcb)Keeping Linux Sstc to Measure Total Deterioration
  [Collaborative method](keystone-sstc-coexistence.md) substitute. Transfer to MTIMER only for enclave's TIME request,
  Set the standalone period in RUN/RESUME and restore the host status with STOP/EXIT.
  Check on/off/host expiration on the minimum real SM route. All Linux-based suites and actual devices are not confirmed.

- 2026-11-09Addition: Receives the full version PASS of the current Linux after the Sstc coexistence.
  The executable absence of both Sstc profiles is not clearly stated.

<a id="ksb-029-makeselfのpipe短読取りでpayloadを切断"></a>

## KSB-029: Makeself cut payload by short read

- State: Modified (replaced to dedicated reader,[bb84fa987](https://github.com/yutaka-ishikawa/public/commit/bb84fa987)）。
- Target: MS_dd path of 4 kinds of guest sampling and makeself-generated script.
- BASE: Additional off-logs will cause the end of gzip after the success of the MDD5, even after the snapshot counter.
  MS_dd's dd is counted as short read count=1, so it can be ending before the specified number of bytes.
  In the trial that passes the fragment to dd semut, confirm that 32 read ends with 3104 bytes instead of 32KiB.
- Origin: Makeself-generated script read contract. It is not a failure of SM or random number backend.
- RECRUIT `verifications/extract-package.sh` GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET GET
  After inspecting length, MDD5, SHA256, gzip, and then deploying the same local file.
  checksum is not ignored and the unmatched is failed.
- Verification: 4 tools re-successful. Check the actual package content hash match.
  PASS: 3 boot all suites + random number 7 cases each with new Linux guests and all PASS.
- Limit: If the actual file is broken, not the meaning that it has independently identified all the corruption factors in the original environment
  Continue to fail.[Search](keystone-verification-off-log-followup.md)。

<a id="ksb-030-enclave-trap-vectorの4-byte整列不足"></a>

## KSB-030: 4-byte align shortage of enclave static vector

- Status: Modified[e4a736519](https://github.com/yutaka-ishikawa/public/commit/e4a736519)). The target is SM .S and the final link.
- BASE: BASE is 4-byte boundary,
  This address is not correct Direct handler because it is low 2bit.
  mtvec running enclave in real QEMU is usually left 0x1020005f0 of OpenSBI handler.
  M_TIMER is mie.MTIE=0, mcause=interrupt7, and STOP trace and interrupt status are not generated.
- Origin: OpenSBI and SM link placement including compression commands in this repository.
  ''', '', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', '''''''''''''''''', ''''''', ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
- Policy: Specify .balign 4 to vector and check the .balign align of the final firmware ELF when building.
- Fix: .balign 4 and final ELF symbol build time inspection. After modification vector=0x33d58.
- Verification: From the S-mode sampling of the investigation, loading existing SM/Eyrie and naative eapp into the QEMU
  GroongaATE/RUN. Asynchronous interrupt 0 (F0) before modification. After aligning, call=7→STOP→2005 RESUME
  →3006 EXIT→2002 DESTROY successfully observed, interrupt 1 (P1). It is a research path that does not use Linux/driver,
  It is not a PASS for Linux only verification, including 9 times OCALL, 3 times timer, etc.
  Record [timer evidence](../../verifications/sbi-3004/evidence/timer-preemption.md)。

- 2026-11-09Addition: Receives the full version PASS of the current Linux after the Sstc coexistence.
  The executable absence of both Sstc profiles is not clearly stated.

<a id="以前の構成未指定のユーザー検証報告2026-11-09"></a>

## Previous Unspecified Verification Report (2026-11-09)

Sstc Co-op `bff3e8dcb` After the response, we receive all current validity PASS and the recent report.
KSB-027/028/030
Update the existing waitlist to the user successfully confirmed.
KSB-029 checksum unmatched is not recurring in the current test, but the root cause is not confirmed
At this point, we kept the classification of the required confirmation. The subsequent log and short-read correction are recorded in KSB-029/031.
This report does not contain commands/log attachments, and does not have any Sstc on/off file.
The success of independent re-running on the cloud is not spread.

<a id="ksb-031-sstc-offのlinux統合試験で中断不足"></a>

## KSB-031: Sstc off Linux integration test

- Status: Please check the cause of the past.`bb84fa987` All users have PASS confirmation.
  The original attachment log.txt is explicit `--all --sstc off`。
- qemu-dev 2 boot is 43 times between armed sections, 0 times between the cancel section (exit20).
  unavailable is 0 times (exit18), and no subsequent crypto/edgecall is reached.
- zkr and zkr-absent are gzipped during deployment and fail before SBI execution.
- Cause: Undefined. All PASS is now available in both Cloud and User Environment.
  The minimum S-mode sampling is not allowed to spread only the success of Linux routes.
- Supported: Pre-check the coexistence implementation string of the selected BIN and display the path/SHA256 and rebuild guide when unmatched.
  Show boot timer information and do not re-display old serial log when pre-examin fails.
- Verification: on/off 3 boot all suite+ random number 7 cases in a new Linux environment, and usually in trace=0 version
  PASS is all on/off. SM timer code has not changed this time.
- Unconfirmed: Match with boot information and fact hash in the environment provided. The cause of old firmware
  Keep track of the history without determining it. Do not fail to execute or work inhibition items.[Search](keystone-verification-off-log-followup.md)。
- Validation range: All PASS declarations that have not been configured last time are maintained as history, but are not successful, including this explicit off failure.

- 2026-11-09Addition: All PASS from the user for the last minute reconfirmation procedure.
  The new log manifest is not attached and it is not meaning that the cause of the past has been proven.

<a id="今後の必須更新手順"></a>

## Required Update Procedures for the Future

If you find a new problem, register it before the fix.
Add the serial number to the end, and the existing ID is not changed or recycled. In the middle of the investigation, the unconfirmed matters are specified.
When modifying, update the status, revision commit, validation result and unconfirmed range.
If the user receives the result, the PASS will not be spread beyond the reporting range.

Recycled Entry Style:

```markdown
## KSB-NNN: 短い題名

- 登録日・最終更新日：YYYY-MM-DD（日本時間）
- 状態：未修正／修正済／要確認
- 対象：component、source、影響版またはcommit
- 由来：取込コード／上流比較済（commit指定）／移植／build環境／未確認
- 症状・再現条件：実行手順、必要な設定
- 原因・影響：確認できた事実と推測を分ける
- 根拠：ログ、機械語、source差分、関連報告
- 修正：方針と実際のcommit。未修正なら予定・対応計画
- 検証：build／バイナリ検査／実QEMU／実機／ユーザー報告を区別
- 未確認：未実施の条件・残る制約
```

No private key or sealing key in the report. Existing cumulative change record and individual analysis document are based on the
Links and make this document the entrance to confirm the fault ID and current state.

<a id="ksb-032-multimem有効化時の重複定義と未定義callの成功扱い"></a>

## KSB-032: Repetitive definition and undefined call success when multimem is enabled

対象:SM plugins.c / multimem.c. The original code includes multimem.c from .c.
The K3 build compiles the same file. If enabled, do_sbi_multimem is duplicated.
I confirmed that link fails. Also, unknown call returns 0 (success) and 4000 host contexts
not explicitly rejected. In the problem of K3 build integration and error handling of existing refugees,
not attribute link failure to the entire other upstream build. Fix header include and use unknown call
Disable host call. 4000 copies are also limited to Groonga EPM.
Status: Fixed. Check the error request denied/failed close/return recovery in the actual QEMU test of Sstc on/off.
COMMITMENT:[2f87a9d57](https://github.com/yutaka-ishikawa/public/commit/2f87a9d5736d7653c512e050e944f17b787098e5).Ticket[FID 4000 Verification Record](../../verifications/sbi-4000/results.md)。

<a id="ksb-033-finalize失敗後のdriver-idrに解放済みポインタが残る"></a>

## KSB-033: A released pointer remains to driver IDR after FIBIZE failure

Subject: : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : :
Releasing memory with destroy_enclave() and confirming the actual source that leaves the IDR and file UID.
then see the same pointer in the SDK de 'de'y()/close.
Existing driver defects found during rollback implementation. Unconfirmed the range of reproduction in the upper current radar.
When a failure occurs, the ownership is retained and the DESTROY/close is explicitly recalled to be collected at once.
Select and new backing operations are serialized in file owner inspection and mutex per file.
Status: Fixed. Check the error request denied/failed close/return recovery in the actual QEMU test of Sstc on/off.
COMMITMENT:[2f87a9d57](https://github.com/yutaka-ishikawa/public/commit/2f87a9d5736d7653c512e050e944f17b787098e5).Ticket[FID 4000 Verification Record](../../verifications/sbi-4000/results.md)。

<a id="ksb-034-新規backing実装のhost復帰時pmp解除不足"></a>

## KSB-034: No PMP depreciation when host is returned to new backing implementation

Limited to unpublished drafts during this work. When you return the new REGION_B
When you change to NO_PERM, it becomes unreferenceable from host against the design of host-visible.
QEMU generated and destroyed iteration released backing page is recycled by Linux and clear_page
Checked with the actual log that becomes the store access fault. It is not a problem of upstream Keystone.
Return to host and run failure rollback to turn off backing PMP and return to OS catch-all.
DESTROY releases the scriptor after all the hart has been removed.
COMMITMENT:[2f87a9d57](https://github.com/yutaka-ishikawa/public/commit/2f87a9d5736d7653c512e050e944f17b787098e5)。
Status: Fixed. Sstc both profile 2 enclave iteration, CPU switch,
256 MiB + 4 Check the release and recovery of KiB CMA/TOR backing. See FID 4000 validation record for the trail.

<a id="ksb-035-sdkのdevice-fdhostオブジェクトの解放不足"></a>

## KSB-035: lack of release of the SDK device fd and host object

Target: SDK host/Enclave.cpp, KeystoneDevice.cpp, KeystoneDevice.hpp. Source confirmation
Enclave's destructor only calls de'de''y(), and de'de''y() only calls pDevice->de''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
KeystoneDevice::de.de.y() destroys SM enclave, but does not close device fd,
The destructor of KeystoneDevice is empty. The host device/memory object, etc.
Lifecycle arrangement is required. FD count and host heap are not recorded.
The impact is increased in the long-life host process. This backing_bytes recovery is owned by driver
Verify the collection of backing pages and do not prove the release of all S-related resources.
The impact range of the upstream radar is not investigated due to the problem that was confirmed to the existing SDK. This time, it is uncensored.

<a id="ksb-036-untrustedサンプルのcount未初期化"></a>

## KSB-036: Uninitialized untrusted samples

`keystone/examples/tests/untrusted/untrusted.c`:`int ct;` By calendering the number of characters `ct++`. .
Undefined behavior of existing samples confirmed by source. Samples initializes 0 and checks malloc and shared copies.
The upstream directory is kept for comparison and does not change. The result of the guest after the modification is described in this work record.

<a id="ksb-037-上流example-runnerの失敗が終了statusに反映されない"></a>

## KSB-037: The failure of the upper current example value is not reflected in the exit status

`keystone/examples/tests/test-runner.cpp` does not inspect init/run errors and also retval mismatches
You can see 0 at the end of the display. CMakeLists.txt `test-stack/retval` Search for the file, but the actual file
`stack/retval` The above-flow sample is not specified by the expected value.
attestation/host/verifier.cpp has a path to show the unmatched.
The sample is expressed as expected, and the SDK status, enclave, OCALL, and DESTROY failures are returned with non-zero.
executable scripts are also stopped by failure. The upper-stream side remains as a comparison.

<a id="ksb-038-fib-benchのrdcycleと継承scounterenの不整合"></a>

## KSB-038: rdcycle and inheritance counteren unmatched in CB-bench

`examples/tests/fib-bench/fib-bench.c` rdcycle in U-mode, but SM
`clean_smode_csrs()` CY inherits the scounteren of Linux.
pc=0x103b0, mtval = 0xc00029f3, scause=2
Identify the address to read_cycles() in the same way as sample ELF.
classify as a conformity problem with the account access policy without determining. The samples side is allowed
rdtime means timebase tick and does not display cycles. SM account privileges do not change.

<a id="ksb-039-新規共通sample-runnerのlinux-syscall配送漏れ"></a>

## KSB-039: New common sample sampling Linux syscall shipping leak

'glibc hello'' is a non-public draft. Only 'native' 1-4 OCALL is delivered and
EDGECALL_SYSCALL was specified. In guest, the sampling is determined to fail even if S.A.=0 exit=0.
Fix syscall OCALL to pass incoming_call_disp.
No problem. After fixing, all 12 apps PASSed both on/off.

<a id="ksb-040-attestorサンプル自身のreport転送長と失敗処理"></a>

## KSB-040: attestor sample own report transfer length and failure processing

`examples/attestation/eapp/attestor.c` is 2048, and the result of attest_enclave is 2048.
OCALL the entire 2048-byte buffer without confirmation. Normal report is 1352 bytes, so
696 bytes extra. Another layer problem is that Eyrie wrote 2048 bytes.
The sample version has changed to the maximum 1024, checked API, sizeof common report type, and OCALL only when succeeded.
The source is not changed for comparison. The key and SM hash are not changed.
[Compatibility Record](keystone-examples-integration.md). . .

<a id="samples統合の最終検証ksb-036040"></a>

### Final validation of the integration of samples (KSB-036-040)

[Verification Record](../../samples/results.md)As shown in the Sstc on/off real QEMU
-basic distinguished the example of cryptography as a skip.
The complete execution of the error retval, incorrect external device pin, and unavailable provider is non-zero.
KSB-036/037/040 is a modification of samples copy side, and the original keystone/examples has not changed.
KSB-038 is a bug that has been limited to this work.
COMMITMENT:[8d8fd5b9c](https://github.com/yutaka-ishikawa/public/commit/8d8fd5b9c8e52f54169064548dad074e20ac5186).The original examples are kept, but the samples integration is the subject.

<a id="ksb-041-attestor統合時のループ削除による動作範囲の減少"></a>

## KSB-041: Reduced operating range by removing loops during attestor integration

When integrating samples, the original attestor loop and 5000/10000 drop OCALL.
2 additional host return/RESUME and nonce before copy, not necessary for compatibility fixes
I lost the processing path. I receded by the integration work of this repository rather than the upstream failure.
User pointed out, GET_STRING → Loop/2 OCALL → nonce copy → restored in the order of attest.
Maintains non-0 terminations when OCALL fails. Time measurement is not original, and the number of orders and constant loads after optimization are
Not guaranteed loop. There are two outputs of 5000/10000 on/off, and check the report validation and full sample success.
TICKET[samples/evidence/loop-restored.json](../../samples/evidence/loop-restored.json)。

commit a differential evaluation:[715228dcf](https://github.com/yutaka-ishikawa/public/commit/715228dcf7ca4aeb3b1694fb4e69f58dde4cab74)。


<a id="ksb-042-exit済みenclaveをresumeすると再進入する"></a>

## KSB-042: Re-enter the EXIT enclave

New C Verification `A-2005-02/after-exit` Recreated by `enclave.c:exit_enclave()` :
`n_thread` set to 0 and set the state to STOPPED. On the other hand, `resume_enclave()` :
STOPPED `n_thread < MAX_ENCL_THREADS` to accept EXIT pre-context
Determines that it is possible to resume. RUN after EXIT becomes NOT_F, 4H, but RESUME becomes NOT_RESUMABLE
QEMU `[runtime] page fault ... scause: 0xd` reaches.
This is not the result of the new C client simulated SM, but it is reproduced in production driver → real SM/Eyrie.
It is not determined from the upstream because it is before the difference between the original version.
Not found in existing tests.
Reproduction and recrienting deliverables hash [robustness](../../verifications/robustness/README.md) , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
Records the evidence of the directory. The new test will be treated as FAIL.

- KSB-084 16 hart doi QEMU after modification `robustness --lifecycle-only` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  `A-2005-02/after-exit` '', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ''''', ', ', ''''''''''''''''''', '''''''''', ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''', ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
- After the host context and PMP policy restore, make the exit Enclave EXITED.
  DESTROY is also eligible for EXITED collection. 16 hart doi QEMU
  `A-2005-02/after-exit` Lifecycle Resource Life, STOP/RESUME,
  edgecall 2 MiB・256 MiB succeeded.

<a id="ksb-043-並行createdestroyのpmp-admission競合で回収不能"></a>

## KSB-043: Concurrent TESATE/DESTROY PMP admission competitions can not be recovered

''', '', '', '', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', '', ', ', ', ', ', '''', ''''''''''', '''''', '''''''''''''''''', ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
Running in a Parallel `pmp_unset_global:HSM Start in progress`、SBI error 100003、
I observed the next DESTROY 100005 in real QEMU.`ipi.c` HSM/PMP admission
`k3_hsm_gate_acquire()` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `k3_policy_lock()` disable conflicts with non-stand try-lock.
`pmp_unset_global()` PMP fails,`destroy_enclave()` already
DESTROYING is released, so it is not possible to recover it by DESTROY.
If the competor was HSM Start, it can not be determined by logging. Use the same gate for PMP updates.
K3 port-specific permission path. driver has a page of protection unknown,
Reuse it for test reasons. Uncensored. Secure update serialization and before updating
Design of transition and rollback of state that distinguished failure after temporary rejection/partial update is necessary.
The first failure log and final reproduction are saved in robustness evidence.

<a id="ksb-044-create失敗cleanupが全hartの保護解除を確認しない"></a>

## KSB-044: YAMAHA Failure Cleanup does not confirm the unprotection of all hart

`enclave.c:create_enclave_internal()` in the failure path
`pmp_set_global()` When failing `free_shared_region` Go to
`unset_region` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `pmp_unset_global(region)` No results.
After that, release PMP descriptor and EID. Because all hart updates can fail on the way,
If the unrenewed refusal and failure after partial application are treated with the same cleanup, it is not possible to guarantee the consistency with the protection state.
Irregarded return value and route confirmed with source, but the actual QEMU reproduction that injected partial application is not carried out.
Unconvenience is not possible to get the same problem as the upstream. Uncensored. Before increasing the detailed examination of F-PMP/F-IPI,
You need to confirm the retention contract of the scriptor/EID/physical page when the unconfirmed.

<a id="ksb-045-mpxy共有メモリーのサイズ丸めがpage数になる"></a>

## KSB-045: MPXY shared memory size rounded is number of pages

- **Date of confirmation**:2026-11-11, Criteria `8ce25d283e19c02cdf2e08727460473b8408882a` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  [sbi_mpxy_register_channel](../../opensbi/lib/sbi/sbi_mpxy.c)。
- **Conditions and Source Proof**：`msg_data_maxlen` current `mpxy_shmem_size` GET IN
  `(maxlen + PAGE_SIZE - 1) / PAGE_SIZE` to the size variable.
  This value is the number of pages, but the user is treated as bytes. PAGE_SIZE=4096 is 4097 bytes 2.
  Existing OPTEED is maxlen=PAGE_SIZE, and it is not confirmed the fire of this uterus only by that channel.
- **RECRUIT**:OpenSBI input code. Upstream
  [2de7dfb6813facba8e376897290bedb18ef38401](https://github.com/riscv-software-src/opensbi/commit/2de7dfb6813facba8e376897290bedb18ef38401)
  fix the same location to ROUNDUP in bytes. It does not classify the new bugs unique to Keystone.
- **RECRUIT**:The contract of notification and transfer boundary of shared area size will be broken when registering large channel.
  The actual service failure, memory destruction, and leakage are not reproduced this time, and it is not determined.
- **Condition and Policy**：`d32afa86c` backported upstream modifications. Maintained existing mapping changes.
  [P1/T-MPXY](optee-opensbi-keystone-merge-plan.md)Please note that the actual guest will be confirmed.
- **Validation Range**:K3 Build and link OpenSBI+SM with Keystone configuration.
  PAGE_SIZE Superchannel real guest ECALL and actual machine verification are not conducted.

<a id="ksb-046056-opensbi上流差分調査で確認した修正対象"></a>

## KSB-046〜056: Fixed by OpenSBI Upstream Influence Survey

Reviewed date:2026-11-11. The standard is book repo `779fb85a764e678a3c9bbbac1450e4c434cb319d`。
The following is a source matching of the current p-supple and the current unmodified condition, not a demonstration of real guest reproduction or misuse.
All of the changes have not modified the functionality. Distinguished common codes and K3-specific integrations.
Plan, grant, dependencies, and testing[OpenSBI](opensbi-upstream-delta-2026-11-11.md), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
[Backport All Book](opensbi-upstream-backport-catalog.md)Contact Us

<a id="ksb-046-mpxy属性範囲endpointのoverflow"></a>

### KSB-046: MPXY attribute range endpoint overflow

- CATEGORY:`opensbi/lib/sbi/sbi_mpxy.c` read/write attrs.
- Condition and Evidence:`u32 end_id` } else { `base_attr_id + attr_count - 1` ..
  When the endpoint is w, the upper limit can be cleared. It affects the attribute array access on the driver side.
- Upstream Fix:`2afa77759241d425a6130e6a52560ef6fa2a6dac` u64.
- Status: Uncensored. Check the boundary normal input, fraudulent input, and driver unreached with BP01/T-MPXY.

<a id="ksb-047-pmu-counter-index検査のoverflow"></a>

### KSB-047: PMU counter index inspection overflow

- CATEGORY:`opensbi/lib/sbi/sbi_pmu.c:pmu_ctr_idx_validate()` and the skip_MATCH route.
- Condition and Evidence:`cbase + sbi_fls(cmask) < total_ctrs` without overflow inspection,
  The huge cbase can be determined to be enabled by w. Damage the scope guarantee of the account array/CSR selection.
- Upstream Fix:`0dfe6be08778102bf2fde61c5c99ea2cceb0b73a`。
- Status: Uncensored. BP02/T-PMU checks ULONG_MAX boundary, zero mask, and SKIP_MATCH with real ECALL.

<a id="ksb-048-pmu-event-infoサイズの乗算overflow"></a>

### KSB-048: PMU event info size multiplication overflow

- CATEGORY:`opensbi/lib/sbi/sbi_pmu.c:sbi_pmu_event_get_info()`。
- Condition and evidence: Before inspection `num_events * sizeof(struct sbi_pmu_event_info)` Contact Us
  There is a concern that you should refer to the original count after checking the static/mapping inspection with the selected small value.
  This is not the case that the current process is only tested and reinforced.
- Upstream Fix:`f45b9433ed03588edf7c5a9a803c67b2c9d09aee`(All SHAs are ledgers). Transplant the upper limit of the multiplication before the multiplication.
- Status: Uncensored. BP02/T-PMU. Holds map/unmap failure processing and checks zero/large count and normal count.

<a id="ksb-049-dbtr範囲のoverflowと正当な終端範囲の拒否"></a>

### KSB-049: DBTR range overflow and denying legitimate end ranges

- CATEGORY:`opensbi/lib/sbi/sbi_dbtr.c` のREAD/UP/INSTALL
- Condition and Evidence: READ `trig_idx_base + trig_count >= total_trigs` is weak to the addition overflow,
  Deny the validity of the impact-end, such as one final element. The count boundary remains in UP value.
- Upstream Fix:`a14e4d24a1f51a9d6d263f1da4e23c01bd89f3ce`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`ed70256dd22c09962d146e433834239825ef0616`. Don't complete one way only.
- Condition: Uncensored. BP03/T-DBTR checks 0/1/N trigger and huge count, and effect-end.

<a id="ksb-050-rpmi共有queueの容量検査不足"></a>

### KSB-050: RPMI shared queue capacity inspection shortage

- CATEGORY:`opensbi/lib/utils/mailbox/fdt_mailbox_rpmi_shmem.c` Initialize the transport.
- Condition and evidence: Minimum capacity and margin before decreasing the number of slots by decreasing the header from DT's reg_size
  Do not inspect the u32 expression limit. You can create underflow/div0 and other conditions in the small DT area.
- Upstream Fix:`95c7980851171ef7b0fd909214ec5838f34ee12d`。
- Condition: Uncensored. BP04/T-RPMI. Check the small capacity rejection of dedicated DT and normal communication.

<a id="ksb-051-rpmi-queue-indexのoff-by-one"></a>

### KSB-051: RPMI queue index off-by-one

- Target: same transport `smq_rx()/smq_tx()`。
- Condition and Evidence:`mctl->queue_count < queue_id` : `queue_id == queue_count` . . .
  You can select a queue context that is not in DT.
- Upstream Fix:`9bc841226d8a63aaa59fc6b26a4452fe548c6589`. In both directions `queue_id >= queue_count` Contact Us
- State: Uncensored. BP04/T-RPMI. Verify the border and normal queue with the actual transport of the dedicated validation firmware.

<a id="ksb-052-sbiisa拡張名文字列の容量境界"></a>

### KSB-052: Capacity boundary of SBI/SX-SX

- CATEGORY:`opensbi/lib/sbi/sbi_ecall.c:sbi_ecall_get_extensions_str()` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  `opensbi/lib/sbi/sbi_hart.c:sbi_hart_get_extensions_str()`。
- Condition and evidence: Add the offset to the length of the sampling of each extension name and do not stop by the capacity.
  Last `exts_str[offset - 1]` may be out of capacity. Fire is dependent on the registration expansion column and the buffer length.
- Upstream correction: the upper column is `d2166a9d4045013654b04a1a46ab43fdb7dabb95`、
  SBI column `f95648d3955d72f77e13315a990a6135303978a5`。
  not continuous p-sampling to the same function. Try to return both capacity boundaries.
- Status: Uncensored. BP05/07, T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , T- , , , T- , , , , T- , T- , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,

<a id="ksb-053-hsm拒否前のscratch書換え"></a>

### KSB-053: scr-rewrite before HSM rejection

- CATEGORY:`opensbi/lib/sbi/sbi_hsm.c:sbi_hsm_hart_start()`。
- Condition and evidence: STOPPED status confirmation `next_arg1/next_addr/next_mode` Write
  The startup context will be changed even if the start to the wrong state is rejected later.
- Origin: Corrected upstream common processing `131bda944704293fa75295060aec96061cdb3749` K3 PMP admission is inserted in the current
  maintain the begin/cancel/finish contract without substitute patches whole.
- Condition: Uncensored. BP06/T-HSM. Check the scr, concurrent start, warm boot after denied in real guest.

<a id="ksb-054-domain-subset判定のxlen-shift"></a>

### KSB-054: XLEN shift for subset

- CATEGORY:`opensbi/lib/sbi/sbi_domain.c:is_region_subset()`。
- Condition and Evidence:`BIT(reg->order)` : `order == __riscv_xlen` region to shift more than width.
  C-infection detection cannot be guaranteed due to undefined behavior.
- Upstream Fix:`3baca10015393359ec46a2500c8ebe7daa9672c6`.The current upstream modification path is header, but the same measures are ported to the old path.
- Status: Uncensored. BP08/T-PMP. Real-firmware check for all region, cover/adjacent/single region, PMP protection.

<a id="ksb-055-rpmi-cppc要求field順序の互換性"></a>

### KSB-055: RPMI CPPC request field order compatibility

- CATEGORY:`opensbi/include/sbi_utils/mailbox/rpmi_msgprot.h` CPPC PROBE/READ/WRITE request.
- Condition and evidence: the current structure is in the order of hart_id→reg_id. Upstream modification `332798211e7232da60158b0545b23c61b5338516` reg_id→hart_id.
- Impact: Disable communication with specifications-compliant radar. On the other hand, if you use the old order of K3 side radar, only OpenSBI
  If you modify the existing communication, it will break.This time, implementation/resolution of K3 server is not collated.
- Classification: The current wire ABI has been confirmed to be upstream, and the actual failure on K3 is not confirmed.
- Status: Candidates for BP04/T-RPMI. Updates simultaneously if needed with the command line, and check the actual machine probe/read/write.


<a id="ksb-056-pmu-fw-counter探索失敗後の配列書込み"></a>

### KSB-056: PMU FW counter

- CATEGORY:`opensbi/lib/sbi/sbi_pmu.c:sbi_pmu_ctr_cfg_match()`。
- Condition and Evidence:`pmu_ctr_find_fw()` Result `ctr_idx < 0` Before inspection
  FW_PLATFORM event `fw_counters_data[ctr_idx - num_hw_ctrs]` RECRUIT
  There is a concern of M-mode state destruction by negative index in input and resource state that the search fails.
- Upstream Fix:`ac16c6b6`(All SHAs are ledgers). The hw_counters_data changes are not mechanically added,
  Transplants to the current search result and array ownership relationship.
- Status: Uncensored, Source Consolidation only. BP02/T-PMU checks FW counter depletion and unsupported event and normal allocation.


<a id="ksb-057-ram-fit作成が共通esos構成lzoを扱えない"></a>

### KSB-057: RAM FIT creation is not possible to handle ESOS configuration and LZO

- Registration Date:2026-11-20. Subject:scripts/build-jupiter2-ram-boot-image.py。
- Condition: User provided dumpimage list of 2026-04-30 version ESOS,
  ESOS Dual Core Configuration conf_dual
  LZO compressed image. In addition, the SPL board_fit_image_post_process value is
  rcpu0-fw/rcpu1-fw/rcpu-data-null, but the packager changed its name to esos-N. The conventional code matches the k3-pico-itx and the description of U-Boot.
  ESOS configuration is required and it is failed to generate because it is not compressed.
- Origin: lack of input format for RAM startup packager created in this repository.
  Keystone is not handled by the manufacturer or the seller ESOS.
- Impact: Cannot create integrated FIT using the source file. Simply press the compression button and after compression
  In the placement inspection by the file length, the size inspection is also fixed at the same time to avoid duplicates after deployment.
- Fixed: Added independent explicit selection by -esos-configuration in the same commit as this clause.
  The original image name, order, and compression data of all loadables are preserved and the duplicates are checked in the size of the lzop.
  The new version of image name was confirmed with the public SPL source, but the match with the FSBL binary in April was not conducted.
  Record the configuration selection and expansion size to manifest. Maintain board matching inspection at the time of omitted.
- Verification: Using mkimage/dumpimage/dtc/lzop, 27 loadables and LZO/non-compressed mixed
  Host testing includes FIT generation, data matching, configuration designation, and post-delivery refusal.
  The input is recreational fixture, and the user's ESOS binary itself is not acquired.
  Jupiter2 ESOS initialization and QEMU integration PASS are not confirmed.


<a id="ksb-058-jupiter2の小領域が実機pmp粒度で表現できず起動停止"></a>

### KSB-058: Jupiter2 small area can not be expressed by actual PMP particle size, and start stop

- Registration date: 2026-11-21. Subject: K3 registration and PMP setting for Keystone of opensbi/lib/sbi/sbi_hart.c.
- Condition and evidence: After initializing OpenSBI v1.6, SM/TIMER with user's Jupiter2 real machine UART,
  base=0xcac90c00,order=8, and sags=0x80000003
  init_coldboot: Stopped with PMP configure failed (error -2).
- Impact: You can't migrate to U-Boot or Linux, though you reach OpenSBI+SM.
- Origin: Registering a small area of the source oriented and checking the K3 Keystone’s exact feasibility of this repository
  A combination of transplantation and integration issues. Not handling defects in the upstream Keystone body.
- Registration source: db-reg registration of RPMI mailbox transport. Matches 0xcac90c00/0x100 of public K3 DT.
- Candidate: Register only this known doorbell of K3+SM configuration as M-only page of 4 KiB.
  The queue and doorbell addresses are maintained and the general-purpose PMP inspection is not changed.
  express S/U grant, deny the conflict with the valid direct mailbox of the delivery DT.
- Compatibility: The in-containing page has mailbox 0-3, and the original small window is 3840 bytes is also prohibited.
  Linux DT is not tested or modified to load separately. In the configuration that continues to use mailbox directly
  Please check the contract and SBI via/placement change separately without going to Linux.
- Verification: K3 audit configuration with SM and k3_defconfig real crosslink success without SM,
  Check the Mock PMP test.
  PMP success on actual machine, U-Boot/Linux/Enclave reached, QEMU integration PASS was not verified.
- Change history: Candidate implementation[995c9c1ad9b765ed9a66c1186f96023f1a3779ad](https://github.com/yutaka-ishikawa/public/commit/995c9c1ad9b765ed9a66c1186f96023f1a3779ad).The first actual machine failure record and
  The commit of the investigation plan is 384e4b1e2cc6f14de313f, 48617417a47b1c7b4.
- 2026-11-21Retest: Check the K3-RPMI page registration and order=12, and refusal of particle size is eliminated.
  KSB-059 was generated in the following slot plan. It is distinguished from the success of the PMP and the next stage.
- Details and Verification Plans:[Jupiter2 PMP Granular Problem](jupiter2-pmp-granularity-issue.md)。



<a id="ksb-059-実機domain領域数がkeystoneのpmp割当上限を超える"></a>

### KSB-059: The actual number of areas exceeded the PMP assignment limit of Keystone

- Registration date: 2026-11-21. Subject: opensbi/include/sbi/k3_keystone_boot_slots.h,
  K3 root placement of opensbi/lib/sbi/sbi_hart.c, boot admission of keystone/sm/src/pmp.c.
- Evidence: pass the order=12 RTI region in the actual machine log after KSB-058 correction,
  REJECT root PMP capacity/order regular=13 broad=1 count=16
- Condition: Use 13 roots and 14 fallbacks, so only 2 Keystones are left.
  The slot plan and SM transmission of the OpenSBI side require at least three.
- Classification and Origin: K3 actual aircraft’s sampling configuration and current 16-PMP assignment agreement unmatched and transplantation limitations.
  The rejection itself is designed and is not determined with the fault of upstream Keystone or PMP detection failure.
- Candidates: Only the neighboring RX and in-containing RW area starting with the same fw_start, the executing size,
  Check the legacy policy and indicate the same S/U prohibition in one hardware entry. The records are left.
  Planning, writing, and sharing canonical placements with all CSR readback and permissions, and maintain at least three.
  This time, 13 for OpenSBI, 3 for Keystone budgets. It is not a guarantee of common Enclave and concurrent execution.
- Next UART Update: 13 roots and 3 Keystone free placements and readback, 8 Hart's SM initialization, U-Boot and Linux launch. A100 stops in another KSB, 41, and Enclave's success is not confirmed. Details of the initial rejection record:[PMP Real-Time Retest Results](jupiter2-pmp-granularity-issue.md#7-修正後の実機結果粒度を通過しpmp容量で停止ksb-059)。


<a id="ksb-060-正規rootのロック付き保護とboot-preflightが不整合"></a>

### KSB-Series: Normal root locked protection and boot preflight unmatched

- Registration date: 2026-11-21. Subject: opensbi/include/sbi/k3_a1_sr_preflight.h,
  Opensbi/lib/sbi/sbi_init.c, post-PMP gate, K3 root PMP setting.
- Evidence: There are 4 RCPU reservation areas with ENF_PERMISSIONS in the actual airplane of KSB-059,
  PMP is registered as a deny with L. On the other hand, k3_a1_preflight_local will refuse to deny before fallback.
- Impact: Even if you cancel the capacity problem and pass through PMP setting and readback, there is a condition that is rejected by the following permission.
  This stop position is not yet observed by actual aircraft, and registers as a contractual unmatched on the source.
- Origin: This repository is rooted for K3 and is a combination of strict preflights centered on QEMU.
  The problem of the upstream Keystone itself is not determined.
- Policy: Maintain default refusal of general preflight without slashing L. Real root all entry, fallback,
  Only the regular lock mask obtained by the unuse slot in the readback is expressly recognized in the K3 startup path.
  Unknown L, free slot and fallback L, unmatched continue to refuse.
- Candidates: Only lock masks that have been reverified by real CSR of all entry, fallback, and free slots from refugees,
  Pass to the dedicated preflight route. The default preflight does not allow L. The unknown lock and mismatch are rejected.
  The following UART machine passed the X100 8 Hart to root readback and SM initialization. A100 stops at KSB : 2


<a id="ksb-061-共有bottom-pmp-slotの解放が残るosutm予約を失う"></a>

### KSB-061: Sharing bottom PMP slot release loses OS/UTM booking

- Registration date: 2026-11-21. Subject: pmp_region_free_nick() of keystone/sm/src/pmp.c.
- Evidence: NAPOT’s PMP_PRI_BOTTOM can share slots with multiple region and with K3’s OS-wide region
  Each Enclave UTM uses the same end slot. On the other hand, free will release a single region,
  Uncheck other region references the same slot and uncheck reg_bitmap.
- Impact: ANY allocation determines that slot is free even after OS-wide region remains after UTM DESTROY etc.
  You can measure the routes and multiple Enclave resource management that repeat ATE/DESTROY on few slots.
- Origin: lack of reference management of PMP allocator imported in this repository. Not confirmed the match with the upstream radar.
- Candidate: Scan the residual region after removing the region definition to release, under pmp_lock,
  Cancel booking bit only if the reference to the same slot (including TOR bottom slot) is no longer available.
  ''', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ''', ', ''', ', ', ''''', ', '', '', ''''''''''''''''''''''''''', ''''''''''''''''''''', ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''


<a id="ksb-062-k3でos-wide-denyとutmのslot共用が後段fallbackと両立しない"></a>

### KSB-062: OS-wide deny and UTM slot share in K3 does not match with the latter fallback

- Registration date: 2026-11-21. Subject: switch_to_enclave(), with keystone/sm/src/enclave.c
  sm.c osm_init(), K3 root fallback placement.
- Evidence: OS-wide region and UTM are assigned to the same Keystone end slot in PMP_PRI_BOTTOM.
  In the switch, the deny of the slot is replaced by UTM window because it is added to UTM after osm_pmp_set(PMP_NO_PERM).
  K3 has the root-sampling S/U allow(index15) behind it, and the normal OS memory outside UTM can be allowed.
- Classification and impact: Unmatched K3 integration of this repository. There is no evidence that you have executed an attack on the board,
  I checked from the slot alias and first-match rules on the source. Another problem is that the explicit MMIO grant of the existing root.
- Policy: K3 UTM is assigned to the independent Keystone-Cloth slot before OS-wide deny.
  If you don’t need to do so, tap ATE. Don’t deprive or lower the minimum number of root fallbacks.
- Resource calculation: K3 requires 1+ UTM 1+ EPM 1+ EPM 1+ EPM 1+ EPM 1+ EPM 1+ EPM 1+ EPM 1+ EPM 1+ EPM 1+ EPM 1+ EPM 1+ EPM 1+ EPM 1+ EPM 1+ EPM 1+ EPM 1+ EPM 1+ EPM 1+ EPM
  TOR EPM, backing, and multiple Enclave require additional entry. The maximum number of shares will be corrected.
- Candidates: Change UTM to PMP_PRI_ANY only for K3 and book another predetermined slot from OS-wide deny.
  Default entry is returned to the existing ATE rollback. The non-K3 UTM policy and root- static fallback are not changed.
  No OS memory protection, multiple Hart and Enclave execution of the actual machine.

KSB-059〜062[4f976074681bd1377de9af961ea0ab70a3670984](https://github.com/yutaka-ishikawa/public/commit/4f976074681bd1377de9af961ea0ab70a3670984).SM 30 units of real cross compilation and
Check the OpenSBI link and mtvec alignment without SM. QEMU and actual machine testing are not carried out,
No build success. Details:[Resource calculation and candidate implementation](jupiter2-pmp-granularity-issue.md#8-ksb-059060061062の修正候補とenclave数の制約)。



<a id="ksb-063-ram起動後のu-bootでufs通信が失敗"></a>

### KSB-063: UFS communication fails with U-Boot after RAM startup

- Registration date: 2026-11-21. Condition: Running scsi scan with U-Boot UART while verifying the development version of RAM.
- User Evidence: UFS power mode change timeout, once set to gear3/lane2,
  Error in status:00000004, failed query descriptor,
  Timedout waiting for UTP response, err=-110
- Interpreting: UIC_ERROR=0x4 with drivers/ufs/ufs.h of the public distributor U-Boot.
  The link/communication error is observed and the boot file is not proceeded from UFS.
- Classification: Records as a real machine’s integrated failure, but does not deny media failure, PMP due to, or OpenSBI/SM defects.
  After that, the user can also use the original SBL+u-boot.itb with the SBI integrated FIT.
  A similar description failure was reported. There is no basis for Keystone-specific.
  The complete start log input SHA of each trial, and the comparison result of normal startup is still necessary.
- Policy: Do not try to repair scsi scans with iteration or flash, and do not enumerate other media and compare A/B from full power supply.
  FSBL/U-Boot/DTB/ESOS uses the same input and replace OpenSBI only to the original version.
  If both people fail, RAM startup route, UFS initialization conditions, and the source version are successful, the development version will be narrowed down to the difference.
- Status: Uncensored/Case Studies. Details:[Checking UFS startup media](jupiter2-pmp-granularity-issue.md#9-ram起動後のufs通信失敗ksb-063)。
  The following comparison candidates[FSBL/ESOS](jupiter2-reference-ram-boot-development.md)。

<a id="ksb-064-参照esos結合とconf_dualのdescription不一致"></a>

### KSB-064: reference ESOS binding and conf_dual description dismatch

- Registration Date:2026-11-21. The target is fixed commit of ganboing/u-boot-k3
  4c294a06c14e46e9c9cc934373c3e63919703017, when applying scripts/combine-esos.sh to this ESOS.
- Sources and evidence: reference sources combine the configuration as keys to description.
  conf_dual, description=ESOS Dual Core Configuration
  conf_11 does not match the description=k3-pico-itx.
- Impact: Only copy of images may be done and ESOS may not be added to the loadables of the target configuration.
  This is an integrated constrained confirming from the input combination, and does not claim that it will occur in the use of the reference article ESOS.
  Also, it is not determined that the current actual UFS failure is caused. Existing packager can already explicitly select conf_dual.
- Avoid: New reference builders also use the existing packager's explicit selection to maintain the original name, full loadables, and order.
  The reference side combine-esos.sh does not call. The byte matching of the embedded OpenSBI is also checked.
- Verification: Added host recursive test for FIT+27 loadables using actual dtc/mkimage/dumpimage/lzop.
  Real ESOS binary verification, ESOS start and UFS enumeration are not confirmed.

<a id="ksb-065-参照fsblのesos開始失敗とram起動時のエラー処理"></a>

### KSB-065: ESOS start failure of reference FSBL and error processing when RAM is started

- Registration date: 2026-11-21. User actual machine log SPL 2022.10-g4c294a06-dirty,
  Nov 21 2026 11:56:38 +0900。DDR training 5623ms、memory verify pass、
  2191805 bytes FIT transfer, then successfully select k3-pico-itx.
  rproc-1 failed to start, unknown boot device: 13, load failed: uboot=-1 esos=-1
  OpenSBI is not launched. JTAG enabled on MMC1 pins are also recorded.
- Source evidence: fixed commit drivers/remoteproc/k3-rproc.c waits for about 6 seconds
  If you fail, you can check 0. board/spacemit/k3/spl.c will continue by showing the failed start.
  13 is BOOT_DEVICE_BOARD in the above/riscv/include/asm/spl.h, but spl_extra_fit.c
  switch does not have this case. common/spl/spl_opensbi.c ignores the return value of the additional FIT processing,
  U-Boot metadata can be used to undetermined node/entry even after search failure.
- Attribution: Verifies the above fixed reference source and this input combination. The source of the product is not attributed to the version of the month or the upstream.
  The cause of core 1 is not responding, the direct cause of OpenSBI undisplayed, and the precedented UFS failure is not confirmed.
- Candidate: RAM integration FIT omitted additional FIT read of the persistent media, and loaded U-Boot metadata in the latter
  Determine the required timeout. Stop RCPU Sync timeout as -ETIMEDOUT and stop when failing with SPL hucks.
  Add diagnostic log for ESOS deployment, ELF loading/start and OpenSBI delivery.
  Identify the timeout of ESOS and not proceed to OpenSBI, or omit the protection and reset procedure.
- Verification range: git apply to fixed source --check and apply with the actual prepare-only CLI
  Verify the source.p.p.p.p.p., patch SHA recording, and rejection of existing output. Python syntax, real FIT tool
  Passed 23 host recursives. Records are divided into actual retests.
  Fully built candidates for the corresponding K3 GCC, retested actual aircraft, and QEMU guest integration are not verified.
  Detailed:[ref. FSBL stop probe](jupiter2-reference-ram-boot-tests.md#8-参照fsblでの停止と診断版の再試験ksb-065)。
- Result of the test version: rcpu0-fw deployment 260096 bytes, core hands 0hake acknowledged.
  rcpu1-fw deployment284080 bytes, timeout at core 1 Synchronous value 0, and stop before OpenSBI at -110.
  I confirmed that the build and actual machine are executed in the user environment and failure stops function.
  The reuse of the same malloc area of104008640 is after the previous buffer release, and it is not treated as duplicated failure.
- Determination: Fixed SPL DT core 1 fw_boot_entry is 0x100800000.
  rcpu1-fw entry/load of previous user ESOS FIT list is 0x100804000.
  Check the entry and PT_LOAD placement of ELFs without seeing the FIT value as the enterry of ELFs.

<a id="ksb-066-rcpu診断entryの書式がspl-tiny-printfに非対応"></a>

### KSB-066: RCPU diagnostic entry format is not supported by SPL static printf

- Registration date:2026-11-21. The user actual machine diagnostic log shows that the core 0/1 is also entry=0.
- Cause/Attribution: Fixed source lib/ sl-printf.c is used for %llx added in this repository.
  Handles only one length modifier l. CONFIG_SPL_USE_TINY_PRINTF=y is set.
  This display is not proof that the startup address is zero. This is the defect of the diagnostic code added.
- Fixed: ulong is 64 bit in Groonga 64 K3, so change to %lx and (ulong) cast.
  The actual startup address setting, RCPU reset, and response wait processing are not changed.
- Verification: Check the formatting and configuration of the fixed source. Verify the application with git apply --check.
  Then, confirm the display of core 0=0x100200000, core 1=0x100804000 with the actual machine.

<a id="ksb-067-参照spl-dtと販売元rcpu-core-1のelf-entry不一致"></a>

### KSB-067: ELF entry in reference SPL DT and distributor RCPU core 1

- Registration Date:2026-11-21.ユーザー提供rcpu1-fw.elf(284080 bytes) is checked by readelf.
  SHA-256: edbd613a0008a97ac94f589afd7d60c770dd809ae2e4260c54fe247fa42ab4ca。
  ELF64 little-endian RISC-V EXEC、entry=0x100804000。
  executable LOAD is 0x100804000 for both physical and virtual, and file/mem size=0x44000.
  Another RW LOAD is 0x100e00000, size=0x100(resource_table).
- Unmatched: See commit 4c294a06,arch/riscv/dts/k3_spl.dts
  rcpu@1/fw_boot_entry=<0x1 0x800000>0x100800000.
  k3-rproc.c is used to start the DT value to the register. The ELF load function is placed in the p_paddr of PT_LOAD.
  This ELF does not have segments to load 0x100800000 to 0x100803fff,
  16 KiB before the executable code is set to start.
- Attribution: Fixed reference source and compatibility with this distributor ESOS.
  ESOS core 1 The specific configuration error caused by response failure has been confirmed,
  The result of the successful startup, the only cause after the modification, and the precedent with the previous UFS failure is not confirmed.
- Candidates: Expand ESOS FIT-chosen rcpu0-fw/rcpu1-fw to inspect the actual ELF entry/LOAD.
  Set the SPL DT start destination of both cores from each actual ELF entry, and define differences and ELF placements.
  If the SPL DTB after compilation is equal to the same value, the DTB will be required to check that the DTB is registered with FSBL.
  Do not avoid ignore timeout or guess from FIT entry.
- Verification: Verify the user's real ELF and readelf match, change the fixed source DTS, and check DT matching by dtc.
  Real LZO FIT prepare-only CLI to deploy, reflect and record core 1x ELFs.
  core 0 uses ELF for LLVM-generated format testing only for this host test.
  3 new ELF/DT host tests and 23 existing FIT host tests have been passed.
  Then, confirm the core 1 entry=0x100804000 with the actual aircraft, and both core handshake acknowledged.
  Build and actual machine run in user environment. It does not mean all functions of ESOS/RPMI or UFS success.
  K3 GCC full build and QEMU guest integration in development environment are not implemented. The latter is tracked by KSB-068.

<a id="ksb-068-rcpu応答後のopensbi引渡し前表示で無出力"></a>

### KSB-068: Output without OpenSBI pre-delivery display after RCPU response

- Registration date:2026-11-21. User actual machine log after KSB-067 has been modified, and core 0/1 is also
  handshake acknowledged. RAM integration FIT added reading omitted also passed.
  OpenSBI entry=0x100000000 next=0x102000000 dtb=102153, 40 hart=0.
  OpenSBI banner, U-Boot prompt not available.
- Final diagnosis: The last diagnosis display is just before the call of spl_invoke_opensbi(),
  It is not an evidence that enters the OpenSBI. RCPU response is not a proof of health of the RPI service.
- Cause: Undefined. Delivery ABI, actual OpenSBI BIN link, initial code, included DT
  Determine the combination of the seller OpenSBI, wait for initialization and UART route.
  SPL's FIT copy path already has D-cache flush, and does not change cache or PMP based on output only.
- Next:We will analyze the CV/images/ram-boot-vendor.itb we transferred.
  Check the command line and placement of OpenSBI/DTB/ESOS included, the initial command and header of OpenSBI and the console/RPMI configuration.
  DT in FIT is before the SPL execution fixup, and then fdt/delivery information is collected when running.
- Status: Uncensored/in investigation. Not going to UFS test. See RAM Startup Test Procedure Section 11 for details.
  The FIT analysis confirms the specific queue configuration mismatch of KSB-069 and the following correction candidates were given.

<a id="ksb-069-opensbi用dtと有効なesos-rpmiサーバーの共有領域不一致"></a>

### KSB-069: Fixed ESOS RPMI server shared area valid with DT for OpenSBI

- Registration Date:2026-11-21. User provided ram-boot-vendor.itb is 2191805 bytes,
  SHA-256 cf820239195bc9f3dc825b7247e891ae0b59663c5d45e644bea294f999e58d95。
  OpenSBI is 270552 bytes, SHA-256 33072ac8216a74981ed36785a7d515f3c3 enamelcab3cef8d775972c28e2b9e6a9c.
- Evidence: FIT OpenSBI/U-Boot DTs specify 4 RPMI queues from 0x100e00000.
  rcpu0-dtb-pico-itx with the same FIT okay rpmi@2,shmem-base=0x100800000.
  rcpu1-dtb-pico-itx 0x100e00000 side rpmi@2 is disabled.
  The active server is core 0, shared area 0x4000, each queue 0x1000, slot 0x100.
  The base=0xcac90c00 of mailbox3, and the AP side doorbell base with channel=0 are matched.
- Impact: See the queue area with different OpenSBI and ESOS servers.
  0x100e00000 is also the core 1 ELF resource_table LOAD.
  Fixed specific configuration errors. This is not determined as the only cause of OpenSBI output and is also used to match the execution fixup.
- Attribution: Fixed reference source and compatibility with this distributor ESOS.
  See k3.dtsi is 0x100e00000, and this ESOS and version and configuration were not available.
- Candidates: Expand the selected ESOS DT for Pico to confirm that the valid RPMI server is one.
  Check the queue/slot size and mailbox provider/channel and reflect the contract to U-Boot DT for Pico.
  The common k3.dtsi and other boards are not changed. The final U-Boot FIT selection DT is also required to check the same contract.
  Record the contract with ESOS/DT sampling to record/rpmi-contract.json.
- Verification: Check the match after the ppp/dtc generation of Pico DTS in the fixed source, denying the actual input mismatch.
  The prepare-only CLI is passed by input that extracted the 27 ESOS payload and the included OpenSBI from the actual FIT.
  Fixed the contract, debug, and source difference between both entry and valid server.
  ELF/RPMI DT host test 6 and FIT host test 23 have passed. K3 GCC full build after modification,
  QEMU guest integration is not confirmed.

KSB-068/069の実機UP(2026-11-21):U-Boot from the user 2022.10-g4c294a06-dirty
(Nov 21 2026 13:06:35 +0900) launch and report UART =>.
Model=spacemit k3 pico itx board、Loading Environment from nowhere... OK、In/Out/Err=serial。
After this fix, the RAM start path is recorded as the arrival evidence that the delivery from OpenSBI to U-Boot has progressed.
This is not the OpenSBI banner itself, but it is not handled with all SBI/RPMI functions and UFS/Linux success.
Next, run scsi scan and scsi info in UART once to check the UFS enumeration of KSB-063.

KSB-063/069(2026-11-21): The scsi scan and scsi info were successfully launched after the modification.
Device 0 (0:0)、Vendor YMTC、Product YMUS8B5TH1A1C1、Rev 0303、
Capacity 122056.0 MB / 119.1 GB (31246336 x 4096 bytes). gear 3, lane 2, FAST MODE, rate 2.
This log has no previous UIC_ERROR, description or failure, UTP timeout.
The new reference FSBL/U-Boot and ESOS starter/RPMI will pass the UFS enumeration in the configuration including DT matching.
The failure of all previous trials is not separated.
I have read partition files, Linux startup, OpenSBI/SM, and Enclave running.


KSB-063/065/067/068/069: Received a report of success in Linux startup from the user.
OpenSBI, modified reference FSBL/U-Boot, included ESOS, and started Linux with UFS kernel/initrd/DTB.
not validation that separates the effect of each modification alone. Actual output of uname, development version SM/Enclave operation,
QEMU guest integration does not include this report.[RAM Startup Guide](jupiter2-ram-boot-guide.md)RECRUIT
The new operation script itself is not confirmed, and it is distinguished from the inspection of the host's dry-run etc.

<a id="ksb-070-linux用dtの直接mailbox-controllerとsmのm-onlyページが不整合"></a>

### KSB-070: Direct mailbox controller and M-only page of DT for Linux unmatched

- Registration Date:2026-11-21. User provided k3-pico-itx.dtb is 144881 bytes,
  SHA-256 de39ef1acaf7fc13b365a55b1c007f8888c36a06b9840598762ce03a9aa5f129。
- Evidence: 4 controllers from /soc/mailbox0@cac90000 to mailbox3@cac90c00 okay.
  SM KSB-058 compatible with 0xcac90000–0xcac90fff is set to M-mode only.
  There is no valid mboxes user pointing to the target 4 controller, and mailbox 3 referee rcpu_rproc0 is disabledd.
  rcpu_rproc1 using mailbox 4 and RTI client using SBI MPXY are valid and not changed.
- Source confirmation: Probe of CV-k3/drivers/mailbox/spacemit/k3-mailbox.c registers IRQ and
  IRQ handler is directly access to controller with readl/writel.
  If you do not have a remoteproc user, you can check that Linux does not access to M-only page.
- Attribution: This Bianbu Linux DT and K3 SM page-ownership compatibility are inferior.
  I confirmed the unmatched in the provided DTB, but I do not claim that I have already observed the actual DTB and SM version Linux.
- Candidate: Creates an alias DTB that left the original DTB and only disabled the target 4 controller status.
  scripts/prepare-jupiter2-keystone-sampling-dtb.py is denied if the user is enabled,
  Check that other nodes and unknown properties are held.
  Please do not stop or change the valid remoteproc 1 or mailbox 4 or later, SBI MPXY or reserved-memory.
- See also: 148457 bytes, SHA-256
  54a6e7855c04dc17c67d13526a6e917f5f971a95d7b1d82894509d6aada4db5d。
  The entire input/output DTB is not public, and only the status of the change target, hash, and user is monitored.
- Verification range: Change the real DTB with real fdtput to match all node properties.
  Check the refusal of the active user, the original file retention, the other node retention and the re-running of the new DT host test 6
  Note: The user of the DTB (148457 bytes) load and Linux startup is confirmed. SM version Linux only starts 8 CPUs, and hello stops at the registration conditions related to KSB.
  [RAM activation procedure](jupiter2-ram-boot-guide.md), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,[App Testing](jupiter2-keystone-app-test.md)See

<a id="ksb-071-x100a100のpmp数混在を16個固定の移植処理が拒否"></a>

### KSB: 16 PMPs of X100/A100 are fixed in transplantation.

- Origin: Additional processing for K3 Keystone in this repository. It is not a fault of the upstream Keystone/OpenSBI general.
- Condition: After launching UART log.txt provided on November 21, 2026, Hart0 to 7 succeeded in SMT initialization with PMP 16 and PMP configure rc=-2 if Hart8 to 15 detect 32.
- Direct Cause: k3_root_pmp_layout_build() of opensbi/lib/sbi/sbi_hart.c is count != K3_BOOT_PMP_COUNT(16). There are 16 fixed expressions in related boot slot calculations, snapshots, preflight, and partition evidence.
- Impact: A100 does not reach Linux and does not meet all 16 Hart STARTED conditions of sm_is_ready(). Even tasksets to CPU3 will be rejected by hello executing 100100. Common diagnostics called SM not initialized cannot distinguish the actual rejection condition.
- Principle:[Mixed PMP Support Plan](jupiter2-heterogeneous-pmp-plan.md). Maintain 16 common placements, and 32 additional ranges are valid and require invalid state. Do not ignore or cancel the actual status of the additional range without any confirmation.
- Status: 16 common and 16/32 implementations, full range inspection, 32 snapshot/Evidence management, and SM rejection diagnosis. SM mixed/qemu16 each 30 units compilation and mixed OpenSBI link. Check the 16 Hart readback/HSM reach of 16 single and 16/32 mixed QEMU exclusive S-mode guest. Linux/S guest integration, fix launch, hello success is not verified. The log has multiple trials, and fixed bases.[9bfb8bf74f62](https://github.com/yutaka-ishikawa/public/commit/9bfb8bf74f62f1c253be9fd11f6bc36a03b02105)。
- Checking: The new dmesg on the board checks all 16 CPU startups (not confirmed by firmware hash). In QEMU/Linux after KSB, two types of hello including mixed configurations are successfully finished. It is distinguished from the result of all run-all and fixing real machine hello.

<a id="ksb-072-qemu試験条件と実機のpmp起動契約が不一致"></a>

### KSB: QEMU test conditions and actual PMP/start contracts are unmatched

- Category: There is no defect that the upper-class QEMU can not handle 32 PMP.
- Evidence: Run-k3.sh contains rva23s64, num-pmp-regions=16, pmp-granularity=16 bytes. In UART, X100=16, A100=32, and whole grain size 4 KiB. The actual model root rule number, lock and ESOS/RPMI are not reproduced in the previous model.
- Impact: You cannot determine the actual condition of the actual machine such as KSB-058 to Groonga/071 from the conventional QEMU PASS. You can not compensate for the shortage of the recursive test by just explaining the existing part model.
- Candidates: Added mixed-pmp option to set the number and particle size of Hart in PMP CSR backend before QEMU CPU. 16 default configurations are maintained. CPU mounts remain the same rva23s64, and not the whole X100/A100 reproduction.
- Remaining Issues:[QEMU Difference](jupiter2-qemu-hardware-test-gaps.md)The precedence, the actual fixture, the negative test of the upper PMP, the unreproducible range of mailbox/RPMI/ESOS/UFS are described.
- Validation: QEMU build success. Check all CPU settings in real QMP and check 16 Hart readback and HSM reach with real OpenSBI/SM+ dedicated S-mode guest. However, 7 real-time root, 9 free, 54 bits wide, differ from 13 real-machines, 3 or 38 bits. Linux/S guest integration and real-machine testing are not carried out.[9bfb8bf74f62](https://github.com/yutaka-ishikawa/public/commit/9bfb8bf74f62f1c253be9fd11f6bc36a03b02105)。

<a id="ksb-073-全16-cpu起動後hello二種のhost-runnerがload-access-faultで停止"></a>

### KSB: 16 CPUs are running, and two hello host pods are stopped by load access fault

- Input: dmesg.txt provided on November 21, 2026 and the actual machine-placed hello.ke/hello-native.ke. Check all 16 CPU startups on Linux 6.18.3. Unmatched hash of old firmware. End code 139 of hello-native.
- Observation: hello-n is CPU2 epc=0x2aaefb129c, ELF internal position 0x529c, badaddr=0x3fa252a000. hello-native-n is epc=0x2ae5c49 in CPU1, position 0x5, badaddr=0x3fb2373000. Both cause=5(load access fault), SIEGGSV code=2. Lastly, EPM 4 MiB is assigned to physical 0x11000000c.
- Identification by the same ELF: Both EPCs are disp-f(void*)+8 ld a4,0(a0), and RA matches Enclave::run OCALL callback call-flight (0x6092/0x603c). They are stopped by the first read of edge_call header on UTM. After OCALL returning , identifies the failure in the initial ELF load.
- Source: K3 UTM is independently sloted in KSB-062, but revoke_region() leaves NO_PERM in REGION_UTM. Priority is given to later OS permissions, and host shared buffer access is blocked. Incomplete combinations of K3 transplantation are not upstream. The dump of the actual CSR/PTE is unsampling and requires confirmation of the actual aircraft by the modification.
- Candidate: Unset and CSR readback with k3_pmp_apply_verified when only UTM of K3 is returned or failed rollback. Maintain NO_PERM of EPM. No general-purpose UTM and B-ing are changed. Target: keystone/sm/src/enclave.c.
- Verification: SM-to-all 30-unit cross-compile, OpenSBI link and mtvec-aligned successfully. In comparison with QEMU+Linux 6.18.3+ real driver+ provided SDK/Eyrie/sample, before modification, reproduce hello sampling +0x529c, cause=5, end 139 in a single/mixed configuration. After modification, 8 times of both configuration × CPU sampling × hello/native output, finish 0, DESTROY. All 12 samples, run-all, and EP testing are unfinitive.
- The relationship with the past PASS: The successful record of the saved sample was November 9th. UTM independent slot was November 21st, and the sample recurrence of the same result was missing. QEMU also reproduced the obstacles and compared the previous and previous revisions.
- Detailed package/sampling hash/retest procedure:[UTM Host Return Analysis](jupiter2-utm-host-access-issue.md).Commit:[76fd41362565](https://github.com/yutaka-ishikawa/public/commit/76fd41362565e0f53f7216a42fa95ac41df1271e)。

<a id="ksb-074-opteedの呼出元メッセージ長切替結果の検査不足"></a>

### KSB: OPTEED's call source, message length, and switch result inspection shortage

- RECRUIT [K3 OPTEED dispatcher](../../opensbi/lib/utils/mpxy/fdt_mpxy_opteed.c)。
  No COMMUNICATE/COMPLETE call source and ABI-length inspection with the Vendor intake code.
  The return value of the context switch was also destroyed. In the K3 Keystone configuration, it is not compatible with the switch path.
  When you reach, the guard stops hart.
- `4b0f75220` ABI, ABI, and Sharing Area and Response Length are checked.
  Change the switch error to MPXY. Keystone configuration is until the PMP switch is implemented.
  dispatcher disables processing and does not update the shared area or the static context.
- K3 configuration and K3 Keystone configuration OpenSBI were built. 16 hart K3 QEMU
  Checked the startup log of the firmware of the Keystone configuration. OP-TEE and Linux included
  MPXY path, sampling switch, real machine is not verified.

<a id="ksb-075-ドメイン切替でsstcタイマー期限を引き継ぐ"></a>

### KSB: Re-enter the Sstc timer timer with domain change

- OpenSBI `sbi_domain_context.c`.Sstc-powered at hart
  `stimecmp` but not saved or restored. On the source, the expiration date of the switch is also switched to the destination
  Apply and overwrite the deadline, the switcher will return to the switcher and remain the same.
- `5008b3157` K3 Keystone configuration `stimecmp` Added the save and restore.
- K3 QEMU Linux will set OP-TEE asynchronous notifications for the trial that is also applied to the normal OP-TEE configuration.
  After reading, the driver did not initialize and the test timed out. Apply from the usual configuration
  Removed. The cause of stopping is not specified.
- Because the result of the execution that the storage and restoration is necessary in the same-family configuration is not affected, the K3 Keystone configuration is also
  Removed the change and returned to the conventional timer processing.

<a id="ksb-076-op-tee先行起動でk3-keystoneの初期pmp設定が停止"></a>

### KSB: K3 Keystone initial PMP setting stops at OP-TEE pre-start

- 16 CPU of DTB for trial in hart K3 QEMU `opensbi-domain` Only work
  Same as a single configuration `optee-domain` hart. The existing OpenSBI processing is hart 0
  OP-TEE is set to start hart.
- `sbi_hart_keystone_check_optee_pmp()` because the current domain does not match Linux
  `-3` return. The initial PMP configuration followed by the current OP-TEE domain to Linux deployment
  assemble and `regular=6 broad=0` s `-2` OP-TEE Core
- The candidate must decide the placement of the fixed frame from the Linux domain and set and verify the authority to the affiliation at startup.
  Use existing OP-TEE startup route and timer processing to return to Linux privileges by handing over to Linux.
- PMP initial inspection and SM initialization of K3 in Linux arrangement, before entering S-mode
  Changed to set permissions. K3 QEMU reached SM initialization. Switching inspection
  KSB : KSB : KSB : KSB : KSB : KSB : 7 `sm_init()` The whole RWX of the frame 14 set for OS (in Japanese)`prot=0x1f`) :
  Detect `-4` OP-TEE Core
- Identify the OS frame on the Keystone side and disable it when the OP-TEE transition of each hart. Fixed frame for Linux is
  Restore the OS frame after restoration and read CSR back.
  Restoring and stop hart if it fails to confirm.
- K3 QEMU to OP-TEE Core and DTB reading `fdt32_ld` s
  load access fault（cause 5、tval `0x173400004`). Return to Linux
  Untested recovery failure system. In Keystone alone configuration, 16 hart `hello` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `hello-native` . . .
- `0x173400004` is a virtual address to external DTB. The physical DTB passed to OP-TEE is
  `0x181e00000` DTB for the residence of the city was not included in the fixed frame of OP-TEE.
  Added fixed range of external DTB and GEU, PMUMAIN, and PMU APs, and read external DTBs with K3 QEMU
  I confirmed the initialization of 15 main hart and vice hart. I have not confirmed the delivery to Linux because MPXY remains existing guard.
- Allowed the primary hart to start and passed to Linux on the existing domain end route.
  K3 QEMU checks OP-TEE entry registration and Linux startup log.

<a id="ksb-077-keystoneのpmp初期化で設定ビットが別の枠に残る"></a>

### KSB: Keystone PMP initialization keeps the setting bits in another frame

- K3 QEMU OP-TEE pre-launched, and after SM initialization, Keystone frame 13 to NAPOT・RW
  （`prot=0x1b`)Returned.`PMP_SET` to set the existing group to the argument
  GET IN `pmp_init()` Reuse the value in the loop will leave the previous frame and group bits.
- K3 has an existing Keystone frame `PMP_UNSET` delete the process. In the QEMU retest
  Fixed a stoppage by the frame 13 and found the frame 14 for the OS that was intended for the following inspection:

<a id="ksb-078-op-tee先行起動後にlinuxが副hartを開始できない"></a>

### KSB: Linux cannot start the sub-hart after OP-TEE pre-start

- Linux is a sub-hart issue with K3 QEMU.
  Fixed startup failure. The existing domain end route is the sub-hart `sbi_hsm_hart_stop()` s
  K3 Keystone’s fixed online policy is also called internally `SBI_EDENIED` Defend.
- Use the internal HSM stop for the first time delivery of the sub-hart. As long as the dynamic PMP update,
  Keystone has updated the stop ledger in the HSM/PMP gate. `STOPPED` Publish.
  Re-start from Linux to read and re-set Keystone permissions.
- K3 QEMU single thread and multi-thread TCG confirmed the start of all 16 CPUs by Linux.
  The TA request from Linux is rejected by existing MPXY guard and the guest has not been completed.

<a id="ksb-079-op-teeとのpmp更新競合でkeystoneのdestroyを再試行できなくなる"></a>

### KSB: Keystone DESTROY can not be retryed in PMP update competition with OP-TEE

- In the prototype to measure the full-hart PMP update of individual Keystone during OP-TEE execution,
  `destroy_enclave()` '' `DESTROYING` change to. `pmp_unset_global()` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  If you are trying to compete, the current abnormality processing remains isostatic and does not accept regular DESTROY retry.
- The conflict must be determined before the state changes. In the post-processing when the explicit DESTROY and the file is closed
  Retry is different. Verification is until the source is confirmed, and the QEMU reproduction of the competition is not carried out.
- Book Enclave operations at the entrance of the SBI of ' ATE' and 'DESTROY'. DESTROY at the time of the competition is on Linux
  `-EAGAIN` return. If you conflict with close, the driver will hold the Enclave management information and
  Retry with delayed work. If the PMP update itself fails, it maintains the existing isolate.
- OpenSBI, SM, and Linux modules are cross-builded. Keystone alone in K3 QEMU
  PMP Sync fails in the first trial and retests for the Trace enabled and the normal build `hello` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  `hello-native` OP-TEE driver initialization and 16 CPUs in the same configuration
  `TEEC_InitializeContext` I confirmed success. The concurrent TA test at this point was timed out
  (KSB-080). Close conflict processing is not confirmed.
- `31673e834` K3 QEMU Guest confirmed the competition. In the explicit route, the first CPU 2
  DESTROY `-EAGAIN` Retry after the CPU 3 TA returns the expected 42.
  The close route confirms the success of destructing delayed work by logging the test driver.
  The TA response was incorrect in this trial, and the entire test failed (KSB-081).

<a id="ksb-080-op-teeの16-cpu並行ta試験がpmp詳細ログでタイムアウト"></a>

### KSB-080: 16 CPU-parallel TA trials of OP-TEE are timed out with PMP details log

- K3 QEMU (16 hart, multi-thread TCG, startup hart 0 fixed), the same DTB, Linux,
  OP-TEE ELF, 100 seconds limit.
  OP-TEE driver initialization and `TEEC_InitializeContext` The PMP area details log is
  I continued to leave and timed out before confirming the TA response.
- In Linux/OP-TEE switch at runtime, output of the normal PMP area was suppressed.
  We maintain listing, placement inspection, denied diagnosis, and CSR readback.
- After the modification, the same K3 QEMU test `PASS: parallel OP-TEE TA calls on all 16 CPUs` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  I confirmed. This initramfs test target is a TA call and does not execute concurrently with Enclave.

<a id="ksb-081-keystoneの遅延destroy中にop-teeのrpc復帰が失敗する"></a>

### KSB-081: Keystone Delay DESTROY fails to return RPC of OP-TEE

- 16. The host of hart is issued DESTROY on CPU 2 during long-term TA calls on CPU 3,
  `-EAGAIN` the process closed the file. In the retest of the diagnostic OpenSBI,
  RPC Restoration `0x32000003` PMP reservation `SBI_EINVALID_STATE`（`-10`)Rejected.
- Linux MPXY Error `-524` Tap the call result of TA `rc=0` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  The validation marker was 0 without input 41. The delayed work was destroyed.
- Notice as a retryable state of the MPXY reservation competition and the plan to resend the same request on the Linux side,
  There is a plan to postpone PMP update on Keystone side until return from RPC.
- PMP reservation only `SBI_EINVALID_STATE` に MXYにLinux
  The OP-TEE driver will send the same request up to 1 second. If the communication error occurs, the error will be returned without processing the response.
- 16. The K3 QEMU guest of hart, expressed DESTROY and close were tested in order. Both were first
  DESTROY `-EAGAIN` The express retry and delay work succeeded in destruction, and the TA response is both
  42 and Markers `0x4a325441` . I checked the result of delayed work with additional log of test driver.
- `7eef141ee` In the iteration test, the explicit DESTROY successfully retryed after the competition three times.
  The close route was two times a year, and both confirmed the success of the delayed work and the correct response of the TA.
  The first DESTROY was successful and the latency work was not passed after the close.

<a id="ksb-082-同居ゲストのenclave実行中に外部割り込みで停止"></a>

### KSB-082: Stopped by external interrupt during the Enclave run of the guest

- `7eef141ee` 16 hart K3 QEMU co-host, CPU 2 Enclave shared memory
  I checked and iterated the test that the TA call of CPU 3 passes the result to that memory.
  1st was successfully tied to TA, finished and destroyed Enclave. The second was hart 2
  `unhandled external interrupt (error -2)` and interrupt number `0xb` I stopped by.
- `sbi_trap_handler_keystone_enclave()` M-mode Timer and Software Interrupt
  Stop Enclave. M-mode external interrupts enter the default error path.
  Not specified which device has been interrupted and the condition of the same configuration.
- The CPU 8 Enclave and CPU 15 TA trials are completed and the Enclave has been destroyed successfully.
- 3 times reproduced with QEMU in the diagnosis build with hart 2 `irq=11 mtopei=0x10001 mip=0x800`
  I checked it.`mtopei` The interrupt ID is 1. The OpenSBI IMSIC driver is
  Matches with the ID to be assigned.
- In the 5th time of the real QEMU test, with the diagnosis of the transmission and reception, the pending bit of the reception hart 2 is `0x10`
  (Event 4、`IPI_TLB`). The source is stored in hart 3 of the Linux domain.
  SBI Call Extension RFENCE `0x52464e43` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `REMOTE_SFENCE_VMA_ASID`(function2)
  `0xffffffff80010e8a` Linux Test Build `vmlinux` aligned `__sbi_ecall` . . .
  IPI is a new type of hart debug request by Linux. The top processing that causes the request is not tracked.
- Normal OpenSBI trap gives M-mode external interrupts to IRQ chips, and IMSIC gives ID 1
  `sbi_ipi_process()` Pass to Keystone Enclave trap handles this delivery and requires
  You need to handle Enclave interruptions and Linux returning in existing protection conditions.
- When you receive M-mode external interrupts in K3 Enclave tlap, save Enclave PC and save it.
  Return to the host. Leave the interrupts pending and handle them with the restored OpenSBI trap vector.
  K3 does not convert M-mode external interrupt to S-mode external interrupt with software.
- 16 hart K3 QEMU of the modified version, and 4 simultaneous execution. One time,
  hart 2 was used to observe external interrupts. In another test, the CPU 3 to the normal page of the same process.
  `mprotect()` issuing and hart 2 external interrupt,`mprotect()` return, TA response,
  I confirmed the normal termination, destruction and power failure of Enclave. `mprotect()` Before the test
  hart 2 from Linux when running in diagnostic build `IPI_TLB` . . . . . . .
  Keystone-only configuration of the normal build
  `hello` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `hello-native` but the actual machine is not tested.

<a id="ksb-083-同居ゲストがop-teeの副hart初期化で停止"></a>

### KSB-083: The guest stops by OP-TEE’s sub-hart initialization

- `7eef141ee` 16 hart K3 QEMU co-hosted by multi-threaded TCG.
  The third time of the simultaneous execution test is the primary hart initialization of OP-TEE, and the initial PMP setting of hart 9 succeeded.
  I recorded, but I did not record OP-TEE initialization of hart 9 and delivery to Linux.
- The start-up hart was fixed to 0 with DTB. In 100 seconds, the timeout (end code 124) was fixed.
  The test of TA and Enclave concurrent execution is not reached. The test remains to identify the stopping point and the reproduction condition.
- Candidates `k3_keystone_hsm_start_finish()` acquiring shared HSM/PMP gates. If you compete with another hart
  There is a path to stop hart without diaticing the caller, which returns an immediate error.
  Run the diagnostic build 9 times, and both of them went up to 16 CPU startup on Linux.
  This code path is not found in the target hart 9.
- In addition, the 8th and 12th QMP monitoring of the standard condition was progressed to Linux with 16 CPUs.
  Linux starts at 9 times in another 10 times with two host CPUs, and 1 time is 20 seconds.
  Timeout. This one time has not been diassed with the HSM gate conflict.
- K3 QEMU diagnostic build completes the initial HSM launch of hart 9 while hart 8 holds the shared gate
  executed. The initial PMP setting of hart 9 was successful, but the HSM start was completed.
  `SBI_EINVALID_STATE`（`-10`). The sub-hart remains completed the initialization of OP-TEE and
  I had timed out while waiting for the initialization of hart 9 and delivery to Linux.
  I confirmed that the original symptoms may occur in this competition, but the cause of the natural occurrence is not confirmed.
- Limit the start-up test without diagnostic code to host 1 CPU and from QMP when not reached Linux
  2 times of register. Many sub-hart PCs `spin_lock()`, return destination `sbi_printf()`、
  RECRUIT `console_out_lock`(Firmware Relative) `0x42028`). hart 9 register
  lock owner number for about 3 seconds `0x359` s `0x3c2` I went to
- The same 16 hart test was executed alternately on host 1 CPU. Time to run Linux startup log
  `K3_PMP_BOOT_TRACE=1` 20.48 sec and 19.87 sec,`=0` 0.72 seconds
  This short observation shows that the Linux was not reached by the delay of the console output.
  The original 100 seconds timeout can be explained in this delay is not confirmed.
- Start 16 times with changing host CPU number to 1 to 3 with no detailed log configuration, and Linux all times
  16 CPUs are online. Concurrent execution of TA and Enclave in another QEMU test,
  16 CPUs have successfully called a concurrent TA. `-EAGAIN` success in subsequent retry
  The delayed work and TA response were successful even in a close-only competing test. The product source has not changed.
- `7eef141ee` Rebuild the same firmware source without adding diagnostic code.
  Original 16 hart, 2 GiB, multi-thread TCG, start hart 0, PMP details with log iterate,
  If you are not reaching Linux the first three times, the start stop occurred naturally.
  OP-TEE initialization has not been completed, and the sub-hart remains completed. Linux is not reached in more than 100 seconds, and the second half of the observation
  UART output was not included.
- QMP register for 4 times was collected twice at about 3 seconds intervals. `sbi_hart_hang()` ,
  `ra` : `sbi_hsm_hart_start_finish()` to prevent errors `a0=-10`、`a1=11`、
  `a3=1` . In the reverse assemble of the ELF, the combination of this register is shared HSM/PMP gate
  Matches the value returned when used. The path of the rear path that fails to update the startup ledger is `a1=1` . . .
  The main hart waited for the OP-TEE sub-hart completion, and the other hart was in the HSM wait for OpenSBI.
  I checked the cause route by this natural reproduction. There is no register in the first hart 9.
- If the HSM is successfully launched and the shared gate is failed, the ledger is updated and `STARTED` Before Public
  Retry up to 100 ms. After getting the app, use the existing startup completion process and fail to start
  Fix hart number and error.
- 16 hart K3 QEMU 4 times in normal build, Linux 16 CPU start every time, TA and Enclave
  I checked the power failure. In another diagnostic build, I actually generated a gate retry of hart 9 and
  The same check item passed all. The gate competence exceeded 100 ms after modification is not observed.
  100 seconds before the modification is the timeout of the entire QEMU test, and the gate retention time is not measured.
  Competency testing and actual testing of over 100 ms is not carried out.

<a id="ksb-084-qemuのftpmモジュール登録中に間欠的にタイムアウト"></a>

### KSB-084: QEMU fTPM module registration timeout

- KSB-083 has been modified OpenSBI, Linux `tpm_ftpm_tee`、SpacemiT OP-TEE、
  16 hart configuration of K3 QEMU which combines fTPM TA to load from REE.
  `tee-supplicant` After startup `microsoft,ftpm` The DT path is used to send the module.
- First time, after loading Linux 16 CPU and fTPM TA,`/dev/tpmrm0` Pass output
  QEMU has finished with 180 seconds limit on host side.
  The progress of UART output was intermittently pulled during fTPM storage call.
- No diagnostic code and no CPU fixed retest after module registration
  `/dev/tpmrm0` GET IN `TPM2_GetRandom(16)` QEMU successfully finished.
  Configures that do not change CPU assignments, test processes and even trials using diagnostic init
  Fixed supplicant to CPU 0, and confirmed the same response and power failure.
- The function of stop point, the cause of CPU assignment, and the repeatability of actual machine are not confirmed.
  How to apply [fTPM TA build and QEMU test](jupiter2-ftpm-ta-test.md) See
- Init for diagnostics, 16 hart QEMU was launched five times, and three times successfully turned off TPM responses and power.
  1 time is power off after TPM response, and 1 time is to host block for 105 seconds while registering module.
  tpm_chip_register
  tpm2_auto_startup → tpm2_get_cc_attrs_tbl → tpm2_get_tpm_pt`
  OP-TEE `handle_rpc_supp_cmd → optee_supp_thrd_req`
  I was waiting for RPC response. `tpm2_shutdown` I entered the same RPC wait.
- TA for UART before waiting `syscall_storage_obj_open` I was able to do it. In the other trials during registration
  `optee_open_session` I checked the same RPC wait.
  `tee-supplicant` is a surviving and the stacks you have collected `optee_supp_recv` s
  There was a thread waiting for the next request. These stacks only have the
  You cannot confirm where you were waiting for the caller before, during, or after the response.
- The TA system call columns of past 180 seconds and 300 seconds are the beginning of success.
  3,147 and 1,685. The point of the break is different, so the final UART line is only
  The failed TA function cannot be determined. The stop location that I confirmed this time is waiting for RPC completion on Linux side.
- OpenSBI diagnostic build with Keystone for hart 1 running on Linux
  I have observed SBI software IPI. The source of the transmission was hart 15 when power was turned off.
  Same startup `TPM2_Shutdown` 'RPC' waited, and timed out in 145 seconds.
  The original code is the current domain `assigned_harts` narrowing the destination of IPI,
  The hart during the Sync OP-TEE call is temporarily removed from the Linux side mask.
  For this reason, there was a window that IPIs used for Linux task laying etc. can not be sent to the hart.
- Fix is usually assigned to Linux side and temporarily call hart mask to run OP-TEE
  Update under the same lock. Linux SBI software IPI has dedicated events
  If the destination hart is running OP-TEE, it will be recorded in the SSIP of the saved Linux context.
  When you are logged in to Linux, SSIP is reflected in existing CSR recovery.
  We will continue to use the RFENCE and HALT to select the destination.
- 16 hart K3 QEMU 4 times of iteration using the modified firmware
  Module Registration `/dev/tpmrm0` GET IN `TPM2_GetRandom(16)` Power cut successfully.
  Another trial with the addition of diagnostic output, the SSIP retention is observed to Linux in hart 13 and
  TPM response and power failure in the same trial. With the final firmware without diagnosis
  TPM response and power failure were confirmed even initramfs for standard testing.
  Keystone Enclave and OP-TEE running in another hart
  The validation TA was completed and powered off. All the timeouts in the past were
  IPI is not confirmed. I have not tested the actual machine.

<a id="過去のタイムアウトの証拠確認"></a>

#### Proof of past timeouts

7 times out of the saved KSB-084 were matched with the UART and the pre-retained stack.
The number of seconds is the test limit on the host side, distinguishing from the measured value of the waiting time for each RPC.

| Logs | RECRUIT | Checked Stop Stage | IPI Evidence |
| --- | ---: | --- | --- |
| `qemu-tpm-timeout.log` | 180 sec | After loading TA, before TPM pass output | No records of destinations or delivery results |
| `qemu-tpm-diag.log` | 300 sec | TA storage call, until TPM pass output | QMP to get hart status. No record of target IPI destination judgment |
| `ksb084-original-pressure.log` | 120 seconds | TA storage call, until TPM pass output | No records of destinations or delivery results |
| `ksb084-3.log` | 105 seconds | After passing the TPM `TPM2_Shutdown` RPC response wait | RPC Standby Stack is available. No target IPI records |
| `ksb084-4.log` | 105 seconds | RPC response wait for TPM property acquisition at registration | RPC Standby Stack is available. No target IPI records |
| `ksb084-threads.log` | 145 sec | RPC response wait for registration | PID 1 and supplicant stacks are available. No target IPI records |
| `ksb084-ipi-before.log` | 145 sec | After passing the TPM `TPM2_Shutdown` RPC response wait | Observation of sending to hart 1 during OP-TEE execution. IPI and RPC request ID are not collected |

The last log IPI diagnosis shows the active domain before the destination mask is acquired.
Is it IPI that IPI actually excluded from the mask or laying the RPC that stopped?
I can not judge it. I can check the route that is missing in the destination selection before the correction,
The test was conducted to Linux to measure the retention of SSIP.
The record is not included to confirm the same cause of the program.

Initramfs for standard fTPM, I replaced the firmware and compared it.
16 hart・2 GiB K3 QEMU applied 1 time, 145 seconds limit.
`/dev/tpmrm0` s `TPM2_GetRandom(16)` successfully completed in 27 seconds.
The timeout did not occur in the two comparisons.

The running environment is not found on the USB/UART device of Jupiter2, and the connection destination is also
I couldn't confirm. I started the actual machine with KSB-084 modified version and fTPM was not verified.

<a id="ksb-084修正後のkeystone回帰試験"></a>

#### Keystone recursive test after KSB-084 modification

16 OP-TEE for QEMU and KSB-084 modified OpenSBI were used in Hart Doi QEMU.
SBI error inspection, STOP/RESUME, random number, crypto unsupported configuration, edgecall 2 MiB and
256 MiB, and robustness lifetime succeeded.

- FID 4000/2006 is a cleanup of fraudulent argument inspection and driver ownership and failure.
  A successful route. The PMP frame for Keystone is five in the same configuration, and multiple
  Make enclave `No available PMP register` ''' and '''
  `100003` but failed. The overall guest test was finished.
- SBI is one of the two worker and four cycle tests of robustness. `-10` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  I returned. I observed multiple times, but the same as DESTROY failure recorded in KSB-043 is
  Not confirmed.
- From current source `KEYSTONE_VERIFICATION=1` PMP IPI
  The transport stops compiling where the conventional two-argument HSM function is called.
  Restore traditional functions and handle additional Linux software IPI destinations
  I have separated the extension. The link of the 30 translation unit and OpenSBI for verification was successfully completed.
- DESTROY conflict and close delay release existing fixture succeeded in the first DESTROY
  `-EAGAIN` not reached the judgment. In this normal firmware actual survey
  I could not confirm the success of the competing route.

<a id="不合格項目の再試験"></a>

#### Retest of Passed Items

- ''' and ''' ''' ''' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' '' ''' ''' ''' ''''''''''''''' ''''''' ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''' `-10` Linux
  Retry up to 1 second. When the deadline reaches `-EAGAIN` . . .
  The diagnostic driver observed the success of TESATE, which retryed 16 times in the same-day configuration.
  Original 2 worker trials in the same room configuration `-10` PMP Depletion `100003` . . . .
  The Parallel Test in Keystone alone did not complete due to failure of PMP full hart update.
  Two successful TESATE retry were observed in the diagnostic test without backing.
  One worker fails after explicit DESTROY and cleanup DESTROY
  `-EAGAIN` return. The whole test is the end value 1.
- Direct SBI trials for the same Enclave are for the Twist of DESTROY
  `-10` 16 hart QEMU using the verification SM
  I passed all nine pairs of RUN/RESUME/DESTROY.
- Linux Sample Test UART `/dev/kmsg` to pass
  `printk.devkmsg=on` Added. PMP and PMP mixed in all
  CPU 3/8 `hello` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `hello-native` return the end value 0 and explicit DESTROY.

<a id="ksb-085-並行createdestroy時に全hart-pmp更新が失敗する"></a>

### KSB-085: All hart PMP updates fail at Parallel ATE/DESTROY

- 16 PMP 5 frames for hart and Keystone QEMU, without backing 2 worker
  Fixed to CPU 0 and 1. Each worker runs a four-lap lifecycle with another Enclave.
  The diagnostic driver displays the number of static retry and the diagnostic test is DESTROY.
  `-EAGAIN` Retry.
- Before modification `pmp_unset_global` QMP to hart 1 PC
  `sbi_hart_hang`, return destination `context_switch_to_enclave` If you have a stop call in
  `a0=-10` I confirmed that the external interrupt of M-mode of the hart was pending.
  Switching `k3_keystone_pmp_assert_active()` Holds the sender of whole hart PMP update
  Compete with HSM Gate `-10` return. The destination hart stopped and the sender did not know the connection.
- If the PMP policy is ACTIVE or Groonga, and the HSM Start is not advanced,
  Local switch checks the state under policy lock. These state already
  Specify new HSM Start. In the route to hold the static value and set the state at startup
  Use the HSM gate as usual.
- There was an example that all hart updates would be disqualified for trials that run only with this fix.
  Additional diagnosis, hart 3, wait for the sampling 524,202 timer ticks (about 21.8 ms at 24 MHz)
  'DONE' is a mailbox that I read on the left side. Fixed 1 million times
  The poll was changed to the actual time period of 100 ms across the sampling check section.
  Continue reading PMP back on the receiver and protection when failing.
- Depletion of the PMP frame is another rejection condition. For example, use EPM, UTM and backing for one frame
  To hold two Enclave, you need six frames, and the five frames are defined as '''.
  SBI that occurs when the EPM/UTM frame assignment fails `100003`
  （`SBI_ERR_SM_ENCLAVE_PMP_FAILURE`) Existing error contract.
- Two fixes applied for the diagnostic concurrent test 4 times a year.
  In the original test, SBI does not fit 5 frames even after rebuild `100003` s
  Default. `/dev/tpmrm0` Detected random number and confirmed normal power failure.
- Even if the diagnostic build of 100 ms period is still required to unsubmit from the source hart 1 to hart 0
  There was another trial that remains PENDING on 2,488,587 ticks (about 103.7 ms).
  QMP then hart 0 is idle on Linux, M-mode external interrupt is pending
  No. I was able to check the status of the expiration date, but I did not deliver the IPI.
  The deadline has not been confirmed before the destination is processed.
- Approx. 21.8 ms passed the guest timer in the loop. The output of the loop is
  After the diagnosis line was taken the timer value. QEMU scheduler
  No breakdown of waiting and guest processing time.
- After the sender fails with PENDING in a separate trial of 100 ms period,
  QMP sends a mailbox of destination hart 1 to FAILED, PC `sbi_hart_hang()`
  I confirmed that the Groonga failed processing is referred by the receiver running late
  PMP descriptor was released. '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '
  ''' ''' '' '' '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '' '' ' ' ' ' ' '' '' ' ' ' ' ''' ' ''' '''''''''''' ' ' ' ' '' ' ' ' ' '' ''' ''''' ' '''''' ''' ''
  New SBI Results `100017` and return EID to Linux driver.
  `-EIO` Notify the caller. The target page is not recycled in DESTROY or close.
  To check this unrecoverable route, you need to combine the corresponding SM and the driver.
- No backing with the usual firmware and driver combination after updating
  2 Worker and each four-lap test completed three times, and power off successfully.
- The first real IPI transmission failed with the diagnostic SM. The Linux driver
  Logs page retention, Groonga `-EIO` '', '', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', '
  The guest was successfully turned off by SM. Failed injections for diagnosis are not included in the product code.
  This test is to verify the process after failure, and the cause of the delay of the nature occur is not confirmed.


<a id="ksb-086-ftpm同居qemuでenclaveのcreateが間欠的に失敗する"></a>

### KSB-086: Enclave 's 's 's 's 's 's 's 's 's 's 's 's 's 's 's 's 's 's 's 's 's ''s ''s ''' '''' '''' ''' ''''''' ''''''''''''''' '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

- eFuse enabled OP-TEE Core, Linux `tpm_ftpm_tee` Keystone
  16 hrart Jupiter2 QEMU failed Enclave 's 's ''s ''' ''' ''' ''' ''' ''
  Before the fTPM test command is issued, PMP update to all hart has been uncompleted.
- In addition diagnosis, the destination hart 3, 7, 14 with the first PMP update of the source hart 2
  PMP mailbox is left with PENDING on another startup, and it timed out with 100 ms.
  There was one unfinished RFENCE in each destination. In another reproduction that examined the queue,
  hart 6 RFENCE request while hart 2 hart sampling PMP sampling
  I confirmed that the processing queue of hart 2 is affected.
- The hart issued by RFENCE waits for a response without accepting M-mode interrupts.
  If the source of PMP is waiting for PMP sampling while leaving the RFENCE to yourself in the queue,
  The destination can not be returned from the RFENCE wait, and PMP IPI cannot be processed.
- Edit Commit `8299c7faf` RFENCE of the source hart during the PMP program wait
  Cut the queue one by one with the existing OpenSBI processing. The expiration time of 100 ms, the generation,
  PMP readback and keep state in failure.
- 16 hart QEMU test of the modified firmware passed all 5 startups.
  Linux CPU 3 `/dev/tpmrm0` via `TPM2_GetRandom(16)` execute
  CPU 2 Enclave 4-7 timer interrupts each startup during TPM command transmission
  I observed. Both of them confirmed the termination and destruction of Enclave and the guest failure.
- 2 worker without backing on the same modified firmware
  The ATE/DESTROY test of the same line running the lifecycle was also passed on in 1 startup.
- First failure log sends RFENCE diagnostic information, so that one and KSB-085
  I have not confirmed whether the previous failure was the same meeting. I have not verified the actual machine.


UART Excerpts[First 3 trials](../evidence/jupiter2-ksb086/01-initial-uart.log)、
[Reproducibility](../evidence/jupiter2-ksb086/02-diagnostic-uart.log)、
[Post-modification in-house and in-line testing](../evidence/jupiter2-ksb086/03-fixed-uart.log)、
[KSB-084・085 recursive test](../evidence/jupiter2-ksb086/04-prior-regression-uart.log)
. . . .


<a id="ksb-087-ftpmの永続化失敗時にnv_writeが成功を返す"></a>

### KSB-087: NV_Write succeeds when fTPM fails to persist.

- KSB-086 Fixed 16 hart doi QEMU after operation `tee-supplicant` Stopped.
  NV_Write returned success, but OP-TEE avoids storage RPC failure,
  The file contents of REE FS for evaluation were not changed.
- After restarting supplicant, NV_Read returned unsave value.
  NV_Write also returned success, but the file contents of REE FS were not changed.
- The cause is the existing NV error processing of the fTPM TA that you adopted.
  RECRUIT `6f99e783eb9b` sampling, QEMU test
  `platform/NVMem.c` I confirmed that there is no difference from the principal.
  In the transplant environment to Jupiter2, this existing problem was noticed by stopping supplicant.
- fTPM version `6f99e783eb9b` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `platform/NVMem.c` , ,
  `_plat__NvWriteBack()` '' `s_NVInitialized` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  `_plat__NvCommit()` is successful. This route does not allow failure to be transmitted to the caller,
  Rewrites are also stopped. No modifications or retests are performed.
- [Test conditions and results](jupiter2-ftpm-ta-test.md#tpmコマンドと障害復旧)。
  [UART Log Extract](../evidence/jupiter2-ftpm-recovery/uart.txt)。

<a id="ksb-088-op-tee同居試験の入力ファイルが揃わない"></a>

### KSB-088: No input files for OP-TEE test

- Symptoms. After Keystone integrated testing, the rudier is `Missing OP-TEE test input:
  .build-k3/optee-coexist/boot.dtbreported `. The guest is not running.
- Cause. Core build `tee.elf` DTB and initramfs are used in the test environment
  There were no steps and input sources prepared by the repository.
  The domain change and TA failure of OpenSBI are not observed from this log.
- Coping. Save the configuration of the QEMU DTB used in the test as DTS, and use it for verification.
  `/init` Added scripts to generate DTB and initramfs.
  DTB of the pre-retained machine is used as a comparison material for QEMU configuration.
  [Production and testing procedures](../../verifications/optee-coexistence/README.md#keystoneの統合試験に同居試験を追加)
- Verification. 2 files generated by new script, existing Core with TA for validation,
  The supported Linux and Keystone drivers launched the Sstc enabled co-host.
  16 CPU startup, 16 Enclave runs, 33 TA calls, including OCALL,
  Fixed the normal power supply disconnection and QEMU end code 0.
  All tests in the user environment and WTM random number cases in this log are not reverified.

<a id="ksb-089-op-tee同居ゲストの-init-が命令アクセスフォルトで停止"></a>

### KSB-089: OP-TEE co-host /init stops with instruction access fort

- Linux 6.18.3 #4 initializes the OP-TEE driver and then the first command of PID 1
  (Virtual address) `0x1071c`)Instruction Access Fort (`cause=1`) occurred.
  provided initramfs `/init` is static ELF, and the same address is executable
  The entry point in the segment.
- In the same-day DTS `0x181e00000` 2 MiB was not executed on OpenSBI side, but
  Linux `reserved-memory` no corresponding definition. Normal page
  Same as the existing DTB generator script to prevent the assignment `no-map` Added reservation.
  The physical address of the fort at the time of the report is not acquired, and the cause of the reservation leakage is not confirmed.
- In the QEMU recursion of Sstc enabled using DTB after modification, reservation of 2 MiB by Linux,
  16 CPU startup, Enclave running 16 times, TA call 33 times, normal power disconnection and exit code 0
  I confirmed. I used Linux Image driver for previous pass tests, so I used
  Retests with Image and initramfs are not performed at the time of the report.

<a id="ksb-090-既定の同居dtbでftpmデバイスが作られない"></a>

### KSB-090: FTPM device is not made with default isodiated DTB

- DTB has successfully registered early in the past in the IMA test.
  When you switch to the default same-deal DTB, Linux and OP-TEE drivers were launched, but
  `/dev/tpmrm0` IMA EDGE 256
  The same result was in two OpenSBI binary types.
- Linux fTPM driver matches default DTS `microsoft,ftpm` Node
  No, we added a node as in the past fTPM test DTB.
  `make optee-coexist-test` s `boot.dtb` Regenerate.
- The timeout of the 0 bytes of the reported UART output is not reproduced in this comparison test,
  Not confirmed with the same cause.

<a id="ksb-091-ftpmimaゲストの初期化がタイムアウトする"></a>

### KSB-091: Initialization of fTPM and IMA guests will be timed out

- In the same-day DTB with fTPM node, the early registration is after Linux and OP-TEE initialization log
  Time out. Fixed DTS `/chosen/rng-seed` No custom DTB
  QEMU does not create new properties when specified.
- TBs copy DTBs per case and hosts `/dev/urandom` s
  Get 32 bytes `rng-seed` Pass as. Original DTB keep.
- The timeout of 0 bytes of reported UART output differs from the stop stage.
- In the revised version, use the previous test OpenSBI, and early registration 26 seconds / late registration 25 seconds
  Both PCR inspections and power failures have been successfully completed. Early registration is available in another local OpenSBI
  After passing the delay, the delay registration is entered into the storage processing of OP-TEE, and then in 100 seconds.
  Timeout

<a id="ksb-092-実機の同居ram起動でopensbiのドメイン初期化が停止する"></a>

### KSB-092: Stops domain initialization of OpenSBI by launching the real-world RAM

Jupiter2 After the integration FIT transfer and ESOS both core response with Pico-ITX USB RAM startup
`sbi_domain_finalize: platform domains_init() failed (error -3)` . . . .
U-Boot and Linux are not reachable. The influence range is the same as the Keystone and OP-TEE.
The relationship between the cause and the upstream is not confirmed.

`opensbi/lib/utils/fdt/fdt_domain.c` failed domain names and processing stages
Added output. If the limit of the region is reached when inheritance, the DT specified number, the inherited number,
Displays the upper limit and the following root area. Maintains the existing region limit and access privileges.
Keystone Configuration `fw_dynamic.elf` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `fw_dynamic.bin` relinked.
The generation of integrated FIT for diagnostic versions and the acquisition of diagnostic log on actual machines are not carried out.

In the actual machine log of the diagnostic version,`untrusted-domain` DT specified in 7 regions and inherited 9 areas
The following root area (up to 16) has reached the conventional limit `0x100200000`,2 MiB) could not be added.
Fixed the DT specification and inheritance to be counted first and to ensure the array including the end with the required number.
The protection area and PMP assignment rules have been maintained. Keystone configuration OpenSBI successfully relinked.
Fixed version of the actual machine start, PMP assignment, Keystone empty frame is not confirmed.

The fix version of the actual machine log passed the value of both domains. The PMP setting of hart 0 is GEU
1 KiB area can not be expressed by 4 KiB grain size `-2` Stopped. In actual DTB generation,
GEU for K3 OP-TEE existing MMIO mapping `0xf0702000` の4 KiB
The permissions are read and write to OP-TEE and remain unblocked-
DTB generation and region specification have been confirmed. FIT rebuild and modification version of the actual machine is not started.

GEU 4 KiB-based UART, MPXY OP-TEE Dispatcher Initialization
`K3 OP-TEE PMP: fixed slot plan rejected (-2)` first.
The premise to assign the living area added to the reference structure to the current K3 fixed frame is not established.
Normally, the log host domain 19 is allowed to utilise the entire area and the existing firmware area integration.
The maximum limit of the current plan including Keystone is 12.
generic MPXY initialization does not return to the startup failure of the individual driver, and then
The PMP initialization of hart 0 fails, and the S-mode is not reached.
Fixed PMP placement and retests are not implemented.

<a id="実機用dtb生成の見直し"></a>

#### Review of DTB production for real machines

`d072a8b26` The processing of the generated processing is Core, shared memory, U-Boot FDT, GEU, PMU MAIN,
Register all PMU APs as explicit domains on the host. The latest UART is from the host 19 domains.
17 frames are usually equivalent to one whole-allocation permission and one existing OpenSBI area integration.
Even if the same range of PMU AP can be set to one frame for normal frames, the equivalent of 16 frames will be left.

In the K3 version of OP-TEE, PMU MAIN and PMU AP are added to eFuse radar and GEU.
Mapping. PMU AP also appears in the M-mode dedicated range inherited from the actual machine root,
You can't remove the rule by matching the range. You can also share memory with host U-Boot FDT.
If you decide only the difference between the entire area permission, you will lose the dedicated slot to set the OP-TEE permissions.
Current switch implementation requires the host to match the OP-TEE range and the MMIO attribute.
At this time, we have not confirmed DTB alone changes that fit 12 frames while maintaining authority.

<a id="共通16枠での状態別割り当ての検討"></a>

#### Review of status assignments in common 16 frames

14 real-world roots apply the integration of existing firmware protection and usually 12 frames
Corresponsible to one license for the entire area of the end. The remaining three frames are required for Keystone OS, EPM, and UTM.
In the current implementation that reserves the explicit area of the host for the permissions that are required only by the OP-TEE,
There is no additional space for the same room.

Access to OP-TEE Core while Linux is running even if you don't use the frame for each state
It is necessary to continuously refuse. The reading permission for the OP-TEE of FDT at startup,
If you move the express frame of shared memory only when OP-TEE is executed, the lack of this host will remain.
Existing locked ESOS area can not be used for changing state.
PMU AP is duplicated with the inherited M-mode dedicated range, so you can use both sides of the validity
No share frames until they can be confirmed. The root explicitly permits
RPMI related page `0xd4017000` Also, before Enclave’s OS refusal
The target is to verify the equality of existing rules.

Keystone’s frame structure is confirmed at this stage. 16 frames are not confirmed.

<a id="keystone単独で通過した実機の枠"></a>

#### Keystone’s frame

Keystone’s unique UART region, OpenSBI mask `0x8fff`、
Keystone Mask `0x7000` Reconfigurated from the slot 7 integration of firmware protection.
The following table's permission is the S/U authority of the entry, and the final authority of each address is determined by the same frame.

| RECRUIT | bass | RECRUIT | S/U |
| --- | --- | --- | --- |
| 0 | `0xcac90000` | 4 KiB | Default |
| 1 | `0xd4017000` | 4 KiB | RW |
| 2 | `0xd4282000` | 4 KiB | Default |
| 3 | `0xf1800000` | 16 KiB | Default |
| 4 | `0x100800000` | 16 KiB | Default |
| 5 | `0xf1000000` | 64 KiB | Default |
| 6 | `0xf1810000` | 64 KiB | Default |
| 7 | `0x100000000` | 1 MiB | Default |
| 8 | `0x100d00000` | 1 MiB | denial, lock |
| 9 | `0x100200000` | 2 MiB | denial, lock |
| 10 | `0x100400000` | 2 MiB | denial, lock |
| 11 | `0x100800000` | 4 MiB | denial, lock |
| 12–13 | Configuring at runtime | Minimum 2 EPM/UTM | Keystone Settings |
| 14 | All | Keystone OS | Keystone Switches |
| 15 | All | OpenSBI ending rules | RWX |

Frame 4 is included in the frame 11 but the frame 11 has a lock setting. If you cut down the frame 4,
16 The rules that match the KiB earlier will change, so it is not possible to judge that the S/U rejection matches are equal.
The RW of the frame 1 is also evaluated before the ban of the whole host at the time of Enclave execution, so the entire host is only allowed.
I can't confirm that I can replace it. Current Core placement `0x171000000` is not an existing refusal.
In the condition that maintains the existing lock priority and the minimum three keystone frames,
No Core protection can be added to the current frame. No equivalent conversion is confirmed to be empty.

<a id="実機のmmio共有領域7枠の内訳"></a>

#### Breakdown of 7 MMIO and shared areas of real aircraft

Pico-ITX DTB and OpenSBI related routes were matched.
Previously, I was saying "Additional MMIO" `0xf1810000` is the CLINT of the source DTB.

| RECRUIT | Base, Size | Determining applications and reductions |
| --- | --- | --- |
| 0 | `0xcac90000`、4 KiB | RPMI doorbell. The mailbox group has already been put together on one page. |
| 1 | `0xd4017000`、4 KiB | UART. You can use S/U read/write. If you delete it, it depends on the whole rule of the latter, and the authority for each state changes. |
| 2 | `0xd4282000`、4 KiB | K3 register storage area. See processing of M-mode. The same range as PMU AP on the OP-TEE side. |
| 3 | `0xf1800000`、16 KiB | M-mode APLIC。 |
| 4 | `0x100800000`、16 KiB | RPMI shared queue. The ESOS lock area is located in the second section and maintains access from M-mode with the precedent rules. |
| 5 | `0xf1000000`、64 KiB | M-mode IMSIC。 |
| 6 | `0xf1810000`、64 KiB | CLINT. Use as a INT timer in real-time machine startup. |

If you combine AP logo and CLINT into one NAPOT area, 48 KiB between will be considered to be a S/U rejection.
If you do not register other nodes to the same extent, the equivalent of the reserved hole and the effective authority will not be determined.
The frame that can be reduced without maintaining the current validity authority is not confirmed.

<a id="uart枠の削減可否"></a>

#### Reduction of UART frame

OpenSBI 8250 drivers register UART page as M/S/U read/write permission to root.
The target of inheritance to the same domain is the root area without S/U permission, so the actual UART log
`untrusted-domain` : `0xd4017000` '', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', '''''', ', ''''', '''', '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
The host plan that corresponded to 17 is not reduced.

K3 version OP-TEE `CFG_RISCV_SBI_CONSOLE=y`、`CFG_16550_UART=n` , ,
Delegate console output to OpenSBI. In Keystone alone root, UART explicit RW
If you remove the host, the RWX permission is normally allowed, and Enclave will follow the precedents for the OS.
These are the differences in PMP privileges, and the behavior of actual aircraft PMA for MMO is not verified.
This is not counted as a reduction frame for the lack of PMP.

<a id="aplicとclintの統合可否"></a>

#### AP-Series and CLINT Integration

U-Boot DTB `0xf1800000–0xf1803fff` CLINT
`0xf1810000–0xf181ffff`. Both in OpenSBI process MMIO, M-mode RW,
S/U rejection. With the pre-retained Linux DTB `iomem.txt` K3 DTS, OpenSBI source
I was acquainted with `0xf1804000–0xf180ffff` but there is no material that can be determined as the reservation area.
Make a single NAPOT frame `0xf1800000–0xf181ffff` 128 KiB
This 48 KiB also takes S/U rejection. It does not adopt integration in conditions that maintain existing validity rights.
Even if it is integrated, the host's normal frame request is 17-16, and 4 slots are missing for the upper limit 12.

<a id="coregeupmu-mainの既存保護との照合"></a>

#### Determination of existing protection of Core, GEU, and PMU MAIN

In the list of the root area of the real UART, Core `0x171000000`、GEU `0xf0702000`、
PMU MAIN `0xd4050000` None of the existing individual refusal areas.
The current host policy that maintains the entire end of the registrant, as long as these denies are required,
It is not possible to replace the method to prepare the frame only when the switch to OP-TEE.
K3 version OP-TEE maps both GEU and PMU when eFuse is enabled.

Even if the host assumed that the switch method to save the FDT special frame and the PMU AP duplicate was resolved,
Normally, 17 to 15 frames are not allowed to run shared memory. At this point, 3 slots are missing.
Unconfirmed the grounds for preventing the execution of shared memory by other existing rules.
Simple alternatives in existing root areas are not established, and code changes and startup tests are not implemented.

<a id="ホストの許可範囲とkeystone枠の状態別利用"></a>

#### Host permission range and Keystone frame status

RECRUIT `iomem.txt` RAM, PCIe, USB, UFS, UART, etc.
Disperse to the address range. Current plan requires one full-range permission, and is individual
To replace RAM and MMIO permissions, you need to check Keystone’s host return and the rule of the end frame.
16 permission lists are not confirmed from the collection materials to meet existing access requirements.

Keystone OS control framework 14 as another candidate to OP-TEE Core denying in host
reusable or considered. The current host state is the entire area of the frame 14 and 15.
The replacement must be changed at the time of host of the frame 14 and the CSR inspection and return rules.
Enclave is responsible for refusal of the entire area, and the preset of EPM, UTM, and backing is
Maintain duplicate inspection with the OP-TEE range. Quietly, one Core-specific reduction candidate.
If you assume that the FDT and PMU AP are also established, it will be equivalent to 14 frames from 15 to 14 frames.
The overall placement including GEU and PMU MAIN is more than 12. Unmounted and untested.

<a id="secure-aiaの統合を含む共通16枠案"></a>

#### 16 Common Frameworks including Secure AIA Integration

SpacemiT `0xf1000000–0xf7ffffff` 'Secure AIA' window.
IMSIC, AP, CLINT for M-mode `0xf1000000–0xf1ffffff` 2 drops if one frame is set.
IMSIC, AP, and SSWI of the collected Linux DTB are outside of this range. The integration of all rules and FDT at startup
13 fixed frames, 2 Keystone frames, combined with M-mode intermediaries using existing PMU AP frames, and
1 Staticly analyzed the placement of the entire area frame. Maintain four locks of ESOS and a more priority RTI share queue.
The PMU MAIN and eFuse are required to access Linux. QEMU and actual machine testing are conducted in the future.
[16 Common Frames and Inspection Conditions](keystone-optee-coexistence-design.md#10-secure-aiaをまとめる実機用16枠案)

The FIT Core included RTC, TE200, PRNG, and IOPMP.
I2C3 is allowed in one frame and the default function is enabled when the frame is switched by the execution state.
The PMP placement of CPU can be expressed in up to 16 frames. The brokerage of clock reset and the validity of IOPMP remains.
[Table of frames to maintain default functions](keystone-optee-coexistence-design.md#103-実機のop-tee既定機能を維持する割り当て)

<a id="qemuでの全域枠共用の確認"></a>

#### QEMU - Check all the common areas

In the composition of 13 normal frames at the same time, OpenSBI and SM shared 15 total frames.
Assigns the frame 13 and 14 to EPM and UTM, and closes the entire rule first when migrating to Enclave, and hosts
Unauthorized. When you register for Linux, you can restore the entire area of the rule.
Stopping secondary hart after OP-TEE is started to HSM with the whole frame.

16 hart・2 Read back the PMP of each hart of KiB particle size, which is written in GiB's K3 QEMU. 13 In the normal dorm test
Linux is 14 for startup, and up to 15 for Linux and OP-TEE.
The top 16 hart frames with 32 hart were also disabled in the mixed configuration. The default accommodation configuration passed to the recursive test.
DTBs with 14 normal frames were rejected before Linux startup because they were allowed to use two frames for all areas and Keystone.

Common processing that receives physical range and authority before and after switch `opensbi/lib/sbi/sbi_hart.c` Add to it.
If you change the physical range, refusal the frame 15 to disable the target frame. Read the write back and check it.
Restore the pre-switch setting when failing. Switching requests including locks are refused before writing.
In addition, the recursive is 16/32 mixed, 16 single, and DTB co-existing trials.
17DTBs required to be denied when starting.

Next, I defined the GEU address in the K3 code of OpenSBI. In QEMU of 16/32 and 16 in a single way,
I confirmed the rejection of 16 KiB on Linux, 4 KiB RW on OP-TEE, and the rejection after Linux return on the boundary 7.
DTBs with undefined windows and ranges were rejected before Linux is launched.

Added all the framework layout of Pico-ITX to K3 code. QEMU refuses DCIU on Linux, OP-TEE disabled,
I shared the UTM RW of Enclave and checked the readback when I returned to Linux. The maximum 16 slots were mixed 16/32 and 16 single frames.
FSBL, FIT, and Linux DTB for Pico-ITX were generated and the reservation range was confirmed with Core.
In the actual USB RAM startup of 2026-11-28, read back 15 frames at startup at 16 hart and 14 frames at OP-TEE execution,
I passed the OpenSBI initialization that I had been affected by this problem. PMP and DMA protection after Linux is not confirmed.
[Scope of confirming with actual machine](jupiter2-coexistence-16-pmp-plan.md#pico-itx-ram-boot-2026-11-28)
[Conditions for B-Draft Selection and A-Draft Change](jupiter2-coexistence-16-pmp-plan.md#状態別pmpアドレスの定義先)
[QEMU's UART and CSR Records](../evidence/jupiter2-coexistence-16-pmp/qemu-pmp16.txt)

<a id="ksb-093-実機同居用のop-tee起動dtbが読み取り専用"></a>

### KSB-093: OP-TEE startup DTB for real-world devices read-only

In the real-world DTB generation, the OP-TEE permission of the region including U-Boot and FDT at startup is `0x08`(read).
RECRUIT `2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59` K3 configuration `CFG_EXTERNAL_DT=y` , ,
OP-TEE `fdt_open_into()` to the same buffer,`update_external_dt()` s
Write the node and reservation information. The source confirms the permissions of the actual machine generation side and the unmatched activation of the adopted version.
In the initial survey, the start was stopped by the lack of the KSB-092 frame, and the writing was not reached.
[Specifying the DTB privilege for real-world machines](../../scripts/prepare-jupiter2-optee-opensbi-dtb.py#L40) · [OP-TEE External DTB Initialization](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/kernel/dt.c#L809)

Ensures writable areas when linking to OP-TEE, and then duplicates the DTBs inspected by OpenSBI to pass them to the Core startup argument.
QEMU confirmed the initialization and TA execution of copying in the state where the original DTB was read-only from OP-TEE.
The actual aircraft was matched with ELF and BIN, the reservation area, and the DTB in the FIT.
OpenSBI is reprogrammed to the Core, which is 66,352 bytes of the actual machine log of 2026-11-28, and Core is launched.
I confirmed that I registered the entry table. I track the delivery to the U-Boot body by KSB-098.
[UART Excerpt](../evidence/jupiter2-coexistence-16-pmp/2026-11-28-pico-itx-ram-boot-uart.txt)
[OP-TEE](../../patches/optee/k3-private-boot-dtb.patch) ·
[QEMU and host build recording](../evidence/jupiter2-coexistence-16-pmp/qemu-pmp16.txt)

<a id="ksb-094mpxy初期化のエラーがk3-keystoneの起動元に返らない"></a>

### KSB-094 MPXY initialization error does not return to K3 Keystone

Even if FDT MPXY driver returns an initialization error, the generic platform was returned as success.
K3 Keystone could proceed to the future of PMP and DTB preparation for the living room.
K3 Returned initialization error to the caller in Keystone configuration and stopped before delivery to S-mode.
QEMU to record private DTB, which is illegal in capacity,`mpxy init failed (error -3)` I confirmed that I have stopped.
[Call for MPXY initialization](../../opensbi/platform/generic/platform.c)

<a id="ksb-095op-tee単独のqemu並行ta試験で停滞"></a>

### KSB-095 OP-TEE alone QEMU Parallel TA test

16 K3 QEMU of hart was launched with multi-thread TCG, 2 GiB, and Sstc enabled.
OP-TEE OpenSBI is used. After initializing the 16 CPU and OP-TEE driver on Linux, the OP-TEE driver is used during the test of the concurrent TA.
First time `rcu_sched detected stalls` output, and timeout in 80 seconds.

PMP frame before adjustment `309f57738` The OpenSBI SHA-256 built in the same configuration matches the original failure.
I also used a 80-second timeout for a trial of Core before adding a private DTB buffer.
The first picking is not available for stop register, so it is not possible to check if the same interrupt has been made consecutively.

<a id="再現時の原因"></a>

#### Causes of reproduction

- Switch Linux and OP-TEE with normal build iteration `switch_to_next_domain_context()` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  `assigned_harts_lock` I checked the wait with multiple hart. The release number of the lock is
  As of 35 sec, we went to 6,154 at 5,022 and 73 sec. from 3,709 to 55 sec.
- This QEMU host was 2 CPU minutes for 16 vCPU. The test Linux cycle timer was
  250 Hz, and even when domain is switched. When OP-TEE detects pending timer interrupt,
  `OPTEE_SMC_RETURN_RPC_FOREIGN_INTR` Return and turn off Linux.
- In the diagnostic OpenSBI, the hart 0 was taken at 40 seconds when the test was not completed by 55 seconds.
  204 MPXY responses are returned to interrupt processing, and all 204 results
  `mip.STIP` stood. When each hart retryed at a short interval, the domain switch competed,
  The return by the timer interrupt was repeated while the TA processing is not progressing.

<a id="修正"></a>

#### RECRUIT

If you are waiting after interrupt response is continued with the MPXY driver of Linux, even if you change the wait time
Timeout

K3's OP-TEE alone configuration is only available for yielding calls that Linux can retry.
Switch to the destination lock `spin_trylock()` get. If you compete in one way, you can lock the acquired
Free `SBI_EINVALID_STATE` hart affiliation and PMP will not update until both locks are obtained.
The MPXY driver of Linux has this result `-EAGAIN` Convert and use existing retrying.
Fast call, return from OP-TEE, and keystone occupancy wait for the lock to get and switch.
[OpenSBI Domain Switching](../../opensbi/lib/sbi/sbi_domain_context.c)
...[MPXY Dispatcher](../../opensbi/lib/utils/mpxy/fdt_mpxy_opteed.c)

<a id="qemu検証"></a>

#### QEMU Verification

16 hart repeated trials using the same QEMU, Linux, Core, DTB, initramfs passed 2 times before the correction,
The 10th time passed after the modification. The pass was determined by the TA response inspection of all 16 CPUs, the guest failure, and QEMU end code 0.
The time after the modification was 7.1 to 9.0 seconds.

- In the fix version for diagnosis, the switcher and the switcher are locked in each competing
  `SBI_EINVALID_STATE` QMP confirmed that the return of the test. The test was successfully turned off and the test was done twice.
- I passed all CPU settings and DTBs, even three times even before I added a DTB buffer.
- PMP 16/32 mixed test of Keystone living configuration was also passed. 33 TA calls including 16 Enclave execution, OCALL,
  The PMP frame used in each state was up to 16.
- The QEMU startup commands listed in the procedure of the single configuration were executed with the verified results and confirmed the success.

The effect of the reproduction and modification on the board is not confirmed.

[Startup condition and test record](../evidence/jupiter2-coexistence-16-pmp/qemu-pmp16.txt)
[Build and test procedures for a single configuration](qemu-build-install-test.md#3-op-teeのみを使う)

<a id="ksb-096-op-tee先行起動で副hartのpmp記録が失敗する"></a>

### KSB-096 PMP recording of the sub-hart fails in OP-TEE pre-start

<a id="発生条件と原因"></a>

#### Causes and Conditions

16 hart, 2 GiB, and Sstc enabled K3 QEMU condominium, with guests for fTPM and IMA delay registration
I set up and read the PMP of hart 4 in the first UART.
Success, the other 14 sub-hart completed the initialization of OP-TEE. The first hart 4 register was not collected.

Re-agulation of the first UART. After the initialization of the main hart OP-TEE, all 15 sub hart
`configure-return Hart=... rc=0` Keystone SM has been completed in 14 cases.
14 sub-hart initialization of OP-TEE was completed except hart 4. The stop section was completed from PMP setting to SM initialization.
The KSB-097 rejection point is after SM initialization before the target hart is started, the HSM start completion process of KSB-083 is after the KSB-097.
The 48 times that the OpenSBI with the same detailed log was launched to Linux, all 15 lines of SM initialization were recorded.
The first stop section is best matched with the KSB-096 when recording the PMP readback result in the startup ledger.
[Deputy Hart Start Order](../../opensbi/lib/sbi/sbi_init.c) ·
[SM initialization completion output location](../../keystone/sm/src/sm.c)

When I started with OpenSBI which recorded PMP detail output using the same Core, DTB, Linux, initramfs,
hart 3, 8, 9 stopped in 10 minutes. QMP collection of 25 seconds and 50 seconds from startup was matched with the same OpenSBI ELF.
3 t `sbi_hart_hang()` ,`sbi_hsm_k3_e2_note_local_snapshot()` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`SBI_EDENIED`（`-4`). When the reverse assembly is matched, the lock reading value is 1,
0 if lock is successfully acquired `sc.w` The result of the register was also 1.
It is a sturdy that can not get the lock of the ledger.
Key hart is OP-TEE `wait_secondary` . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
This time, I have not reached the fTPM registration of Linux.

K3 Keystone porting ledgers returned an error immediately when the lock is in use.
If the PMP was inspected by the sub-hart conflicts with another hart update when the result is recorded in the ledger,
OpenSBI slashed the launch of its sub-hart. From the acquisition of shared HSM/PMP gates addressed in KSB-083
This is the process that goes through before. Even if the version that applies only KSB-097 with more details log, it is 2 host CPUs.
I started all the 10 times until Linux. The first time I hit the hart 4 is not confirmed.
[Startup ledger](../../opensbi/include/sbi/k3_e2_hart_quarantine.h) ·
[PMP readback and record before moving to S-mode](../../opensbi/lib/sbi/sbi_init.c)

<a id="修正-1"></a>

#### RECRUIT

Use OpenSBI ticket lock to read and write the ledger in the order of acquisition.
Lock range is limited to shorter update and read of ledger. HSM launch reservation, local PMP readback,
Maintain the order and inspection of the start-up. If the record is recorded in the ledger, the hart number and the error are put to UART.
[Implementing the startup ledger](../../opensbi/include/sbi/k3_e2_hart_quarantine.h)

[QEMU input and stop recording](../evidence/jupiter2-coexistence-16-pmp/qemu-pmp16.txt)

<a id="ksb-097-op-teeの副hart起動要求が共有ゲートの競合で失敗する"></a>

### KSB-097 OP-TEE Deputy Hart Launch Request Fails in Shared Gate conflict

OpenSBI with only KSB-096, Linux started with 16 CPUs.
`Error starting secondary hart 2` . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
HSM Standby, the main hart is OP-TEE `wait_secondary` . . . . . . . .

In the build with a diagnosis to the denied path of the start request side, it is 6 times `start gate busy for hart 4` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`Error starting secondary hart 4` . The main hart already started the next vice hart
The hart required to start will also process the completion of HSM startup. If the issuer cannot get the shared HSM/PMP gate,
`SBI_EINVALID_STATE` The OP-TEE adopted version was waiting for the completion without retrying the start of the hart.

2 host CPUs with 16 hart guest
Assigned and retested. `Error starting secondary hart 7` output
I finished the test in 180 seconds. In the acquisition of 25, 55, 120, 165 seconds, hart 7 is open SBI's HSM boot standby,
Key hart is OP-TEE `wait_secondary` . This stop point matches the diagnosis of KSB-097.

In the modified version, only the first launch of the target hart or the first delivery from OP-TEE to Linux,
Up to 100 ms retry with existing real-time-based wait process until the gate is empty. Waiting is done before start-up reservation.
If the device cannot be obtained by checking the status of abnormality, startup reservation, and PMP protection after obtaining the device,
Returns an error to the startup request. This 100 ms is the lock acquisition deadline and the reproduction time is not measured.
[OpenSBI HSM Startup Path](../../opensbi/lib/sbi/sbi_hsm.c) ·
[Keystone Sharing Gate](../../keystone/sm/src/ipi.c)

<a id="ksb-096ksb-097の修正後のqemu検査"></a>

#### QEMU inspection after KSB-096 and KSB-097 modification

- Run 40 times on Core, Linux, DTB, and initramfs, as if you reproduce failures, and run Linux all times.
  16 I confirmed the CPU startup. In the startup iteration, QEMU was finished.
- Enables the same PMP detail output as the first 180 seconds timeout, and registers fTPM/IMA delay with the same input
  I run until the end. I confirmed normal power failure, which does not change 16 CPU, IMA measurement, PCR 10 on Linux.
  Even with additional iterations, I passed all times for 5 times with regular host CPU assignments, 4 times limited to 2 host CPUs.
- Normal `scripts/tests/jupiter2-ftpm-ima-qemu.sh` passed both early and late.
  In early registration, PCR 10 was matched with SHA-256 value that was independently calculated. In late registration, PCR 10 maintains initial value,
  both `/ima-probe` I checked the measurement line.
- The NV test of fTPM was written, restored in another QEMU process, and passed all the empty REE FS contrast tests.
- Keystone alone `hello` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `hello-native` OP-TEE alone calls all 16 CPUs
  I passed 16 hart and 16/32 hart.
  The maximum number of PMP CSR users read was 16. The 32-framed 16–31 was disabled.

<a id="公開コミットの再検査"></a>

#### Re-checking public commits

Edit Commit `777eef642` OpenSBI and Keystone SM were built from the clean source.
Using existing QEMU, Linux, OP-TEE Core and DTB, initramfs for each test.

- The same guest input and PMP details log were used for the first time, and the delay registration was executed 4 times with two host CPUs.
  16 CPUs,`/ima-probe` Measurement lines, PCR 10 will not change, normal power disconnection and
  QEMU finished code 0 was confirmed.
- The same room inspection of 16 and 16/32 amps was passed on both. Each guest has 16 Enclave,
  33 times of TA call, I confirmed the GEU barrier change and restoration. The maximum number of PMPs was 16.

Checking with actual machine is not carried out.
[QEMU input and stop recording](../evidence/jupiter2-coexistence-16-pmp/qemu-pmp16.txt)

<a id="ksb-098"></a>
<a id="ksb-098-実機usb-ram起動でop-tee登録後のu-boot出力が確認できない"></a>

### KSB-098 U-Boot output after OP-TEE registration is not confirmed by actual USB RAM startup

In the first USB RAM startup in Pico-ITX 2026-11-28, receive SPL FIT, hand shake of both RCPU,
The PMP initialization of OpenSBI and OP-TEE Core start. The last valid line is
`Registered OP-TEE entry table: 0x171000384`.To the left side of this output
`sbi_ecall_tee_domain_exit()` . The banner and Linux startup log of U-Boot body are not collected.
The kernel module is before loading.

In the OP-TEE Secure Storage Key Initialization, eFuse Bank 1 and 2 were determined to be unwritten and failed to lead the UK.
After that, I went to the entry table. The HUK routing is confirmed at the time of testing the storage.
[Real-time measurement of the reached stage and PMP](jupiter2-coexistence-16-pmp-plan.md#pico-itx-ram-boot-2026-11-28) ·
[UART Excerpt](../evidence/jupiter2-coexistence-16-pmp/2026-11-28-pico-itx-ram-boot-uart.txt)

<a id="引き渡しの診断ログ"></a>

#### Delivery diagnostic log

`b037d8266` Added diagnostics for startup hart when PMP start trace is enabled.
After registration of the entry table, the return value of PMP switch, the renewal of hart,
`sbi_hart_switch_mode()` transition to and `mret` Tap the previous step.
If you return from the first domain end processing, the return value is also displayed.
Normal `make opensbi` : `K3_PMP_BOOT_TRACE=1` Specify.
[MPXY First Completion Process](../../opensbi/lib/utils/mpxy/fdt_mpxy_opteed.c) ·
[Domain Switching](../../opensbi/lib/sbi/sbi_domain_context.c) ·
[S-mode](../../opensbi/lib/sbi/sbi_hart.c)

In the same QEMU input as the diagnostic version, the mixed 16/32 frame configuration before the change is Linux startup, Enclave execution, TA call and
The diagnostic version is a mixed 16/32 and 16 single-line diagnostics, and five diagnostics after registration are in sequence.
After output, 16 CPUs, Enclave 16 times, 33 calls, and normal power disconnection were confirmed.
FSBL/integrated FIT for Pico-ITX including OpenSBI and DTB for Linux are generated by host, and bundle is collated.
FSBL and FIT pre-transfer drry-run passed 48 host recursives.
[QEMU and host build trails](../evidence/jupiter2-coexistence-16-pmp/qemu-pmp16.txt)

<a id="実機再試験で確認した原因と修正"></a>

#### Causes and modifications confirmed by actual machine retest

The supplied 2026-11-28 retest log is the composition of the heap 106 KiB,
`Registered OP-TEE entry table` '' `K3 OP-TEE handoff: domain exit returned rc=-1004` I got it.
`-1004` : `SBI_ENOMEM`。`sbi_domain_context_exit()` but the hart-separate context for initial switch
You can not secure and check before you select the destination.
[UART and FIT checksum of retesting](../evidence/jupiter2-coexistence-16-pmp/2026-11-28-pico-itx-ksb-098-retest-uart.txt)

16 hart QEMU with the same 106 KiB reproduced the same stop. The failure request is 440 bytes,
There was a continuous 15,168 bytes of free data space. QEMU reads the management list when stopping,
I checked that the management framework that OpenSBI refuses to assign. In actual aircraft, the collection of management list is not carried out.
[OpenSBI Heap](../../opensbi/lib/sbi/sbi_heap.c)

`617f1c388` FIT for OpenSBI, with Pico-ITX included, `opensbi,config` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`heap-size = <0x30000>`(192 KiB). OpenSBI's ELF and DTB
Check whether the stack heap of code data and whole hart enters the PMP protection range of existing 1 MiB.
Specify the hart, domain, number of requested bytes and number of free bytes when assignment failure.
[DTB generation](../../scripts/prepare-jupiter2-optee-opensbi-dtb.py) ·
[Checking the Reservation Area](../../scripts/build-jupiter2-reference-ram-boot.py)

192 KiB starts 16 CPUs and 16 QEMUs.
TA 33 times (including OCALL), passed the power supply. The PMP used is up to 16 frames.
FIT for the host is the same as the OpenSBI running size 752 KiB, and the reservation 1 MiB.
Passed the comrading and transfer drying-run.
[Comparison test, production and delivery of FIT for real machine](../evidence/jupiter2-coexistence-16-pmp/qemu-pmp16.txt)

<a id="ksb-098-board-pass"></a>
<a id="192-kibの実機でu-bootへの引き渡しを確認"></a>

#### 192 Check the delivery to U-Boot with KiB real machine

In the last USB RAM startup of 2026-11-28, SPL received 2,624,105 bytes of included FIT.
OpenSBI Heap is 192 KiB, and the running size is 752 KiB. OP-TEE Core registers the entry table and
hart 0 `untrusted-domain` Return to `PMP rc=0` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `mret` following the output
U-Boot banner and `=>` I checked. The stop point of KSB-098 was passed through this actual trial.
[192 KiB real machine UART](../evidence/jupiter2-coexistence-16-pmp/2026-11-28-pico-itx-ksb-098-192k-uart.txt)

After this trial, I read Linux Image, initrd, DTB for the included package from UFS and confirmed the initialization of Linux.
vice hart startup failure and watchdog initialization panic[KSB-099](#ksb-099), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,[KSB-100](#ksb-100)...
The stake error is also on this trial. Secure storage and fTPM are checked in the Linux-boot test.
[How to start Linux from U-Boot](jupiter2-ram-boot-guide.md#coexistence-linux-boot) ·
[Keystone and OP-TEE testing on Linux](milkv-jupiter2-stack-install.md#実機linux上でkeystoneとop-teeをテストする)

<a id="ksb-098-retest"></a>
<a id="修正版の再生成とusb-ram起動"></a>

#### Re-generate the modified version and start USB RAM

The procedure to re-enforce the same test. Already in the modified version `=>` If you are out of the box, please check UFS.
[Check UFS and Linux startup files](jupiter2-ram-boot-guide.md#coexistence-linux-boot)

1. Build the modified OpenSBI and Keystone SM on the repository root of the development PC.
   The K3 cross compiler configuration refers to preparation for the actual machine build procedure.
   [Develop PC Preparation](jupiter2-build-install-test.md#開発pcの準備)
2. OP-TEE Core `tee.bin`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`tee.elf` Prepare.
   The following is an example of using the standard output destination for the actual machine. When you build it in another location, you can use both paths.

```bash
git pull --ff-only && make opensbi JOBS=20
```

Set the integration FIT input and new output destination in the successful build shell.

```bash
SBI="$PWD/.build-k3/firmware/build-opensbi-k3-keystone/platform/generic/firmware/fw_dynamic"
TEE_BIN="$PWD/.build-k3/optee-hardware/out/core/tee.bin"
TEE_ELF="$PWD/.build-k3/optee-hardware/out/core/tee.elf"
OUT="$PWD/work/jupiter2-ram-boot/ksb-098-$(date +%Y%m%d-%H%M%S)"
VARIANT=keystone
test -s "$SBI.bin" && test -s "$SBI.elf" && test -s "$TEE_BIN" && test -s "$TEE_ELF"
```

3. Creates DTB for Linux and FIT included in Section 1.5.`VARIANT=keystone` s
   `--optee-elf "$TEE_ELF" --pico-itx-pmp16` . If you carry to another PC, saddle in clause 1.7.
   [FIT for Consolidation](jupiter2-build-install-test.md#optee-fit-build) ·
   [RAM startup bundle](jupiter2-build-install-test.md#ram-boot-bundle)
4. FIT for OpenSBI `heap-size` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `30000`(decimal).
   Same output destination `FSBL.bin`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`ram-boot-keystone.itb` Transfer to USB RAM by the steps.
   UART `Firmware Heap Size : 192 KB`、`K3 OP-TEE handoff: PMP rc=0` U-Boot banner
   } else { `=>` Check. Tap the UART button from the power supply to the desired point and save the time zone of the file you used.
   [USB RAM activation procedure](jupiter2-ram-boot-guide.md)

```bash
fdtget -t x "$OUT/records/opensbi-uboot.dtb" /chosen/opensbi-config heap-size
git rev-parse HEAD > "$OUT/records/ksb-098-source-commit.txt"
sha256sum "$SBI.bin" "$SBI.elf" "$TEE_BIN" "$TEE_ELF" \
  "$OUT/release/images/FSBL.bin" "$OUT/release/images/ram-boot-keystone.itb" \
  "$OUT/release/images/k3-pico-itx-keystone-optee.dtb" \
  > "$OUT/records/ksb-098-sha256.txt"
```

<a id="最後のuart出力を読む"></a>

#### Read the last UART output

Diagram `K3 OP-TEE handoff:` . If the following line is not available, then determine the point to reach the order from the top.

| Lastly, the line | Next Search Range |
| --- | --- |
| `Registered OP-TEE entry table` | From the entrance to the end of the domain to the securing and selection of the context |
| `Domain context allocation failed` } else { `domain exit returned rc=-1004` | Check the set value of heap and the hart domain that failed to secure |
| `hart=0 target=... initialized=...` | Selected destination.`PMP rc` Check PMP switch processing until it is |
| `domain exit returned rc=...` or non-zero `PMP rc=...` | Returns recorded and diagnostic lines |
| `PMP rc=0` | Processing to update hart domain affiliation |
| `domain assignment complete` | Context recovery and target domain start-up judgment of S-mode |
| `switch mode next=...` | `sbi_hart_switch_mode()` From the register settings `mret` Last minute |
| `mret hart=...` | `mret` Last minute. Next `mret` Check the execution of the U-Boot entrance to the first UART output |
| U-Boot banner or `=>` | Check the delivery to U-Boot. Go to Linux startup using the corresponding DTB |


<a id="ksb-099"></a>
<a id="ksb-099-pico-itx同梱fitでlinuxの副hartがpmp検査に失敗する"></a>

### KSB-099 Pico-ITX Consolidation FIT fails to PMP inspection

192 I started Linux 6.18.3 #4 from U-Boot on USB RAM of KiB configuration. The user used on November 27
Continue to use kernel and module. In normal start of the first half of the log, 16 CPUs were launched on Linux with the same build display.
In the bundle configuration, follow the Linux HSM launch request, and openSBI PMP frame 0 is not set in all of hart 1-15
（`prot=0x0 addr=0x0 len=2`) and read.`K3 A1-E: root PMP readback failed` After
Linux reported failed to run on each other, and only 0 was on.
[Excerpts of UART](../evidence/jupiter2-coexistence-16-pmp/2026-11-28-pico-itx-linux-startup-uart.txt)

OpenSBI `init_warm_startup()` OP-TEE is started and resumed in hart
`sbi_hart_pmp_configure()` omitted, and then inspect the PMP placement on the Linux side.
In the actual K3, the RPMI HSM stop processing requires the core or clustering.
The unset PMP is matched with the processing assumed to hold the configuration in this route.
The PMP configuration read back when OP-TEE is launched is in the record of KSB-098.
[OpenSBI Resumes](../../opensbi/lib/sbi/sbi_init.c) ·
[K3 Stop Processing](../../opensbi/platform/generic/spacemit/k3_corepm.c)

RECRUIT `223c5f2` Now, read PMP when hart restarts HSM when OP-TEE was started.
Reconfigure the Linux side placement with existing initialization processing if there is no valid or locked frame.
If the setting is left, use the contents to read all existing frames.
Pass the A1-E inspection to the S-mode.
[Resuming and PMP Settings](../../opensbi/lib/sbi/sbi_hart.c) ·
[OpenSBI Pre-Inspection](../../opensbi/lib/sbi/sbi_init.c)

192 KiB QEMU doi test is a 16/32 mixed and 16 single-framed hart 1-15 sub-hart PMP held
I confirmed the resumption. The condition to resume with empty PMP is made with a validation build dedicated to QEMU, and while running Linux SMP
Deputy hart 1-15 reset and `root-config PASS` 16 CPUs, 16 Enclave,
TA 33 times, up to PMP 16 frames, and normal power supply disconnection confirmed.
[QEMU Logs and Test Conditions](../evidence/jupiter2-coexistence-16-pmp/qemu-pmp16.txt)

<a id="ksb-099-retest"></a>
<a id="実機の再試験"></a>

#### Retest of actual machine

On the Pico-ITX real machine on November 28, 2026, the side hart 1-15 `restore PMP on restarted hart` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`root-config PASS` The implementation of the 32 hart 8-15 is used to have 16 common frames and the additional 16 hart is disabled.
Linux starts 16 CPU and goes to Bianbu login. `sudo bash tools/run-hello.sh`
s `hello` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `hello-native` but it ended successfully and passed to the disposal of Enclave.
[UART and Keystone sample results](../evidence/jupiter2-coexistence-16-pmp/2026-11-28-pico-itx-linux-boot-pass-uart.txt)

The procedure for retesting is as follows:

1. `git pull --ff-only` After development on PC `make opensbi JOBS=20` execute.
   Create new FIT for ELF/BIN and ELF/BIN with the same OP-TEE Core for real machines.
   [FIT for Consolidation](jupiter2-build-install-test.md#optee-fit-build)
2. Start USB RAM with the same output destination FSBL and FIT. From U-Boot, Linux Image, initrd,
   Use the module on November 27. Specify the DTB for Linux generated from the same FIT build.
   [UFS and Linux startup instructions](jupiter2-ram-boot-guide.md#coexistence-linux-boot)
3. `smp: Bringing up secondary CPUs` Check the resumption of the sub-hart 1-15 after that.
   In hart, PMP disappeared `restore PMP on restarted hart` Follow us `root-config PASS` Contact Us
   Linux `smp: Brought up 1 node, 16 CPUs` If you can log in by passing the initialization of watchdog
   The SHA-256 of FSBL, FIT, Linux Image, initrd, and DTB is saved.
4. Check 16 CPU online, TEE device, Keystone sample, OP-TEE TA call while running the same.
   [Linux](milkv-jupiter2-stack-install.md#実機linux上でkeystoneとop-teeをテストする)

<a id="ksb-100"></a>
<a id="ksb-100-pico-itx同梱fitでwatchdog初期化が読み出し例外を起こす"></a>

### KSB-100 Pico-ITX included FIT for watchdog initialization to cause an exception

After CPU 0 continues to initialize Linux with the same real-machine launch, the built-in driver
`spa_wdt_probe+0xe4/0x47a` s `Oops - load access fault` が出panic
`Modules linked in:` is empty, the caller is `spa_wdt_driver_init`. . .
[Excerpts of UART](../evidence/jupiter2-coexistence-16-pmp/2026-11-28-pico-itx-linux-startup-uart.txt)

From the difference between the register and the source of the driver, readout is `mpmu_base + 0x1028`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`MPMU_ARSR`} else {
Match. The physical base of MPMU specified by the Pico-ITX watchdog node is `0xd4050000`。
`0xd4051028` is in the MPMU protected by PMP, not in the MMIO brokerage license table for OpenSBI Pico-ITX.
The driver uses APRR with ARSR and watchdog reset control in initialization and setting of the reason for reboot.
[Watchdog Driver](../../linux-k3/drivers/watchdog/spacemit-k1-wdt.c) ·
[PMP placement of real machine](../../opensbi/lib/sbi/k3_pico_itx_pmp.h) ·
[Current MMIO Permit](../../opensbi/platform/generic/spacemit/k3_pico_itx_mmio.c)

RECRUIT `223c5f2` MMIO 32-bit from the Linux side domain of Pico-ITX is intermediated with the existing permission table.
...`APRR`（`0xd4051020`) watchdog reset bit 4 and `ARSR`（`0xd4051028`) :
Software restart reason limit to bit 17-14.
[Changes in MMIO Permission Table](../../opensbi/platform/generic/spacemit/k3_pico_itx_mmio.c)

Cross-build ELFs matched the writing mask of both registers.
Fixed the operation range, output orientation and USB transfer drying-run of OpenSBI.
[Build and collation record of FIT for real machine](../evidence/jupiter2-coexistence-16-pmp/qemu-pmp16.txt)

On the retest of November 28, 2026, the actual machine was `spa_wdt_probe` to log in to Linux
. The previous read exception Panic has not been recurred. Reset or reset by watchdog timeout
No reboot reason writing.
[Excerpts of UART](../evidence/jupiter2-coexistence-16-pmp/2026-11-28-pico-itx-linux-boot-pass-uart.txt)

<a id="ksb-101"></a>
<a id="ksb-101-ftpm-taの配置で実機の-lib-リンクが失われる"></a>

### KSB-101 FTPM TA lays out the /lib link of the actual machine

Pico-ITX is a real machine on November 28, 2026.`f36b480` after successfully deploying tar in the procedure,
`sudo install -D --backup=numbered` fTPM TA `/lib/optee_armtz/` I have been disappointed.
Next `sudo` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `ls` : `cannot execute: required file not found` not started.
Bash `pwd` ...

Bash inspection `/lib` This is the real directory `optee_armtz` and only TA.
`/lib/ld-linux-riscv64-lp64d.so.1` not found,`/usr/lib` When you call the loader directly from the side
`coreutils` the diagnostics returned. Common loader paths to existing executables are lost.
R.R.C. `install -D` matches the known bug that replaces the parent symbolic link.
The previous inspection uses a normal directory and did not check the usrmerge link.
[uutils Bug #11469](https://github.com/uutils/coreutils/issues/11469) ·
[Usrmerge failure on Ubuntu #12166](https://github.com/uutils/coreutils/issues/12166)

The steps for the placement of fTPM and Keystone drivers for real machines,`mkdir -p` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `-D` Not attached `install` Edit.
GNU and R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R-R `/lib -> usr/lib` Fixed a temporary directory with
Create new directories, including parent link retention, content matching, numbered backup of existing files
I confirmed. I also checked the directory revocation and link recreation of the recovery procedure in the temporary directory.
The actual machine recovery result is not confirmed.
[How to place a real machine](milkv-jupiter2-stack-install.md#op-teeのlinux側ファイルを追加配置する) ·
[Recovery instructions from initramfs](milkv-jupiter2-stack-install.md#restore-usrmerge-lib)

<a id="ksb-102"></a>
<a id="ksb-102-pico-itxのusb-ram起動でfdtメモリー予約に失敗する"></a>

### KSB-102 Failed to make FDT memory reservation with Pico-ITX USB RAM startup

Keystone・OP-TEE included FIT U-Boot reported failure in 4 memory reservations for FDT for Linux.
In the case of the old initrd reservation, the old initrd reservation is crossed with the initrd that moved this time,
I confirmed that two RCPU1 bookings are included in existing M-mode bookings.
The competence on LMB is not confirmed. Linux launch, Keystone, fTPM, IMA operation has been confirmed.
This is a suspicion observed by the combination of the reservation and reference U-Boot processing when reusing the FDT from the substrate,
The malfunction of the upstream Keystone is not confirmed.
Implemented modifications except for unreferenced RCPU1 aggregate bookings, and after route switch with 16 hart QEMU
FTPM・IMA PCR 10 aligned successfully. See U-Boot real-world warnings are not verified.
[How to make a reservation and eFuse power supply](jupiter2-coexistence-16-pmp-plan.md#uboot-fdt-reservation-fix-plan)
