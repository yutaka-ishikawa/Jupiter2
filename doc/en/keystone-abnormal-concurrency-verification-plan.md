**English** | [日本語](../ja/keystone-abnormal-concurrency-verification-plan.md)

<a id="keystone実装済み機能の異常系競合検証コード作成計画"></a>

# Keystone implementation of abnormality and competing validation code

Created: 2026-11-09 (Japan time).**The whole plan is not complete. The interim implementation and execution result of C is[robustness](../../verifications/robustness/README.md)See**
The target source standard commit is `6ac052bc1`. In the implementation of the following, update the target commit and the deliverables hash.
The target is C validation client for real Linux on K3 QEMU → driver → OpenSBI → SM → Eyrie/enclave.
The result of the recursive via existing SDK is used as a basic material, but the new client does not call the C++ SDK class directly.
No simulation tests that replace SM/PMP/CSR/Cryptographic processing or tests that directly call product C functions on PC are added.

<a id="1-対象機能と既存試験の位置付け"></a>

## 1. Positioning of target functions and existing tests

| RECRUIT | RECRUIT | Responsibilities to Expand This Time |
| --- | --- | --- |
| CREATE | FID 2001 | Argument, layout, measurement, EPM/UTM security and protection, rollback |
| DESTROY | FID 2002 | State transition, all hart PMP release, erasure, recovery |
| RUN | FID 2003 | Single execution from F: 2H, PMP/context/timer switch |
| RESUME | FID 2005 | Resumption from STOPPED, double resumption rejection, context save |
| Extended slate | FID 2006 (Reposity original) | version/size・backing registration・property・rollback |
| RANDOM | FID 3001 | backend selection, WAIT/DEAD/timeout, error transmission, shared provider omission |
| ATTEST | FID 3002 | Inspection of measurement value, nonce, report generation, signature, input output |
| SEALING | FID 3003 | Identifiers and measurement values for key detection, provisioner and workspace handling |
| STOP | FID 3004 | Enabled/Disabled request, interrupted by timer/OCALL |
| EXIT | FID 3006 | End value, host return, non-reopening, and recovery after the end |
| CALL_PLUGIN / multimem | FID 4000、plugin 1、call 1/2 | Inquiry of context, ID, output destination, registration size/PA |
| edgecall / UTM | SDK/Eyrie, internal 3004→2005 | offset/length, data, callback, shared area life |
| timer / IPI / shutdown | OpenSBI Standard SBI/Sstc/MTIMER/SRST/HSM Path | Protection, interruption, and termination of inter-hart protection, support for the above FID |
| Linux driver | ioctl/mmap/open/close、EPM/UTM/backing、CMA | file lifetime and release of ownership, mutex, in-flight operation |

2004, 3005, is a denied test of undefined numbers, and is not counted for new implemented functions.
Standard SBI,TIME/IPI/SRST,4Keystone EID `0x08424b45` Identify the FID separately.

Existing `sbi-errors`、`edgecall`、`random`、`crypto`、`sbi-3004`、`sbi-4000` GET STARTED
Regular report validation, typical fraudulent arguments, RNG 7 cases, timer cancellation, repetition recovery
Reuse the execution record.**The following tests are not already present or PASS:**
In particular, "RUN" "CPU affinity switch" and "simultaneous execution of another hart" are distinguished by holding "2 enclave".
evidence,[Transplantation Plan](keystone-porting-plan.md)、
[4000 Results](../../verifications/sbi-4000/results.md)No, it is not judged only by the old unconfirmed notation of the README.

<a id="2-カテゴリと試験id"></a>

## 2. Category and Test ID

| CATEGORY | ID format | Classification | Make Code |
| --- | --- | --- | --- |
| Single function abnormalities | A-FID-Number | Example: A-2001-01 is an affliction of TESATE itself | guest host control, fixed raw-SBI probe, dedicated eapp/runtime |
| The same features conflict | R-FID-Number | Example: R-2003-01 vs RUN | Multi-worker with barrier |
| Conflict between multiple functions | X-Number | Required FID collection | ario with lifecycle/crypto/UTM/timer etc |
| Infusion of real failure | F-layer-number | PMP, IPI, allocation, copy, provider, etc. | QEMU/firmware/driver one-shot fault control |
| Long-term resource reuse | S-Number | Repetition, Depletion, and Recovery of Smart Mix | sario scheduler with seed, resource ledger |

F is not a different function name, but a cross-attribute. For example, if you add F-PMP-02 to X-01,
The result is "2003 RUN vs 2002 DESTROY, PMP recovery failure" at the same time.
Each case has "object function", "participants", "enclave" "same/separate file", "hart placement", "infusion point".
Do not guess the target only by just file classification.

<a id="3-単一機能の異常系コード"></a>

## 3. Single-function abnormal system code

The following is the case group. The concrete case number and expected status/errno are determined by the P0 process.
To reuse existing cases, add the reference to existing cases and implement only additional cases.

| case | RECRUIT | Input/Condition/Failure | RequiredConfirmation |
| --- | --- | --- | --- |
| A-2001-* | CREATE | NULL/Unauthorized copy source, 0/overflow/Unaligned, EPM/UTM/SM duplicate, Serial fraud, and Failure during measurement | status, rejection stage, unpublished EID, rollback, and the following normal sate success |
| A-2006-* | Extended slate | version/bytes/booking arguments, backing fraudulent range, duplicate with other owners, failed to register after assignment | Old 2001 operation maintenance, no registration/recovery of additional areas, no double release |
| A-2002-* | DESTROY | Invalid ID, Running, Double Disposal, PMP Disassembly | refusal per state, reuse only when succeed, and fail whenquarantine |
| A-2003-* | RUN | Invalid ID, non-F, 4H, PMP/context/timer preparation failure | host frame/timer, fails and retry |
| A-2005-* | RESUME | Injected invalid ID, F: 2H/RUNNING/finished, and context unmatched | Rejected, no double execution, and retaining existing STOPPED context |
| A-3001-* | RANDOM | host call, Zkr absence / WAIT / DEAD / continuous standby, WTM absence / not-ready /zero / access failure | bounded poll, the status and output value, and the normal backend recovery. Only the duplicated random number is not treated |
| A-3002-* | ATTEST | host call, length 0/1/1024/1025/overflow, fraud PA/UTM/copy, provider unavailable/one-side ready/signing preparation failure | report status, normal length, nonce/pins, canary, fails to send as success |
| A-3003-* | SEALING | host call, identifier boundary/failure range, provider unavailable/initialization failure, copy failure | denied, separate identifier/measuring, and delete workspace. Keys are not exposed to enclave |
| A-3004-* | STOP | yield, malfunction request, host context, timer revocation, continuous | Normal RESUME, SM slice and host timer recovery, which does not break the context before rejection |
| A-3006-* | EXIT | host context, 0/non-0/maximum end value, Run/RESUME after EXIT | Recovers the end value, returning to host, non-resumption, and recovered with DESTROY |
| A-4000-* | plugin/multimem | plugin disabled/unknown ID, booking argument, unregistered, disabled VA, UTM, read-only, non-canonical, abnormal page table | Fixed host/caller owner differences, not written outside the EPM |
| A-UTM-* | edgecall | offset+length overflow, outbound, return failure, callback failure, share data | Range inspection and enclave reverification, no data in separate enclave |
| A-DRV-* | driver | UID, double initialization, copy_to/from_user failure, mmap boundary, close after alloc failure, dup/fork/exit | errno and SBI status are distinguished, ownership retention, and IDR is not released |

In the early check, copy/protection failure is set to another case.
"If it fails, all outputs are always unchanged" is not the expected value. If you guarantee unchanged by the inlet denying,
sudoku case that can be partially changed by copy. The latter will not return success,
Check that the secret of enclave is not mixed and the canary is kept out of range.

<a id="4-同一機能同士の競合コード"></a>

## 4. Competing codes between the same functions

| case | Functions vs. | Simultaneous execution points with participants | Unchanged Terms to Check |
| --- | --- | --- | --- |
| R-2001/2006-* | YAMAHA vs YAMAHA | EID/PMP/memory resource required by separate file/enclave and separate hart | double-own, securing conflict loser rollback, recover after upper limit |
| R-2002-* | DESTROY vs DESTROY | 2 requests to same enclave | Disposal is a success once, no double erasure/free. Separate driver series and SM direct test |
| R-2003-* | RUN vs RUN | Request from another hart to the same F: 2H enclave | Single-sampling only. Both successes/concurrent executions are not allowed |
| R-2005-* | RESUME vs RESUME | Request to the same stpped enclave | Use only one save context, and the loser refuses to correspond to the state |
| R-3001-* | RANDOM vs RANDOM | Compete with enclave/beside hart, WTM shared FIFO and rng_lock | status/word, the progressivity of the pull and lock. Not the pass of the statistical random number quality |
| R-3002-* | ATTEST vs ATTEST | different nonce, security_lock sharing from another enclave | Each report successfully verified with his/her own fragment/nonce, without workspace interlining |
| R-3003-* | SEALING vs SINGING | Requests from enclave separate the same/different fragment and identifier | commitment as the present contract. The same fragment+ same ID key matching is normal, and it does not require another key only by EID difference |
| R-3004-* | STOP vs STOP | Concurrent timer/OCALL yield in separate enclave | host frame, reasons for stopping, and where to resume are not mixed |
| R-3006-* | EXIT vs EXIT | Concurrent end with different end value of enclave | No mixed value/ID, each host timer recovery, and subsequent recovery |
| R-4000-* | QUERY vs QUERY | enclave reiterate SIZE/A sizing | Returns only your registration value and does not include information without simultaneous DESTROY |

The same enclave STOP/EXIT/crypto is not created.
MAX_ENCL_THREADS=1. The same enclave is used for double entry and
Do not confuse the same FID to be called in a same manner from another enclave.

<a id="5-複数機能間の競合マトリクス"></a>

## 5. Competency matrix between multiple functions

A/B is independent enclave.`same` enclave is the same. The corresponding F injection is overlapped from later.
Each combination defines the entrance to make the Sync and the order of the legal state first and then implements it.

| ID | Functions (FID or Layer) | Participants and Competitive Points | RECRUIT | RECRUIT |
| --- | --- | --- | --- | --- |
| X-01 | RUN 2003 × DESTROY 2002 | Same, RUN status reservation/PMP switch before and after | RUNNINGDakes and does not execute released EPM | P1 |
| X-02 | RESUME 2005 × DESTROY 2002 | same, competition from STOPPED | RUNNING and DESTROYING , while no resumption context release | P1 |
| X-03 | RUN 2003 × RESUME 2005 | same, F: 2H/STOPPED | Only the requirements that are met in the condition, no double-sampling | P1 |
| X-04 | STOP 3004 × RESUME 2005 × DESTROY 2002 | same, stop notification and host resume/dispose | Stop publishing order, appropriate winner/resolved, no resumption after disposal | P1 |
| X-05 | EXIT 3006 × DESTROY 2002 / RESUME 2005 | same, before and after the host | After EXIT, it is not possible to resume, hold the end value, and collect it once | P1 |
| X-06 | CREATE 2001 × CREATE_V2 2006 × DESTROY 2002 | A/B, EID/PMP Depletion and Reuse | No generation or owner line, EID reuse does not break in-flight reference | P1 |
| X-07 | CREATE_V2 2006 × QUERY 4000 × DESTROY 2002 | Register/dispose B during A inquiry. same rejection is also another case | Disable descriptor/PA/size, no premature release of backing | P1 |
| X-08 | RUN/RESUME 2003/2005 × YAMAHA/DESTROY | A while running, B whole hart protection update | Protect B without breaking A permission, align sampling and PMP state | P1 |
| X-09 | ATTEST 3002 × SEALING 3003 | A/B, same security_lock/workspace | report and key processing without intersection pollution, lock release/ erasure, progressive | P2 |
| X-10 | ATTEST/SEALING 3002/3003 × RUN/RESUME/DESTROY | A to crypto, B to create, destroy, and switch. Same disposal is denied | Collaborate with measurement snapshot, EPM life and shared workspace | P2 |
| X-11 | RANDOM 3001 × ATTEST/SEALING 3002/3003 | A/B, RNG, and cryptocurrency | No lock dependencies or infinite wait. You can't decide if the current crypto uses RNG internally. | P2 |
| X-12 | RANDOM 3001 × STOP/RESUME 3004/2005 | A/B, RNG bound poll and enclave timer separate | Other hart progress, return value maintenance, error transmission after resume | P2 |
| X-13 | QUERY 4000 × ATTEST/SEALING/RANDOM 3002/3003/3001 | A/B, query and service | Isolation of my output area, PA/size, nonce/commitment | P3 |
| X-14 | edgecall/UTM × STOP/RESUME 3004/2005 × host response delay | same, data round-trip of different ss | Order, length, canary, reply, no double shipping | P1 |
| X-15 | Linux Sstc / Standard Time × SM M_TIMER × 3004 / 2005 | Linux standby with each hart, set/revocate and yield timer with A/B | host timer save recovery, SM slice independent, no deadline | P1 |
| X-16 | driver close/dup/SIGKILL × RUN/RESUME/DESTROY | Last reference release with in-flight ioctl in the same file | Linux file does not retain reference lifetime, mutex, IDR, module references early | P1 |
| X-17 | Mmap/UTM Initialization/backing Initialization × FISIZE 2001/2006 | same file and other file | Initialization in series, rejecting other owners, and refusal of reinforcement/reinitiation after registration | P1 |
| X-18 | report/key fraud copy × separate enclave normal 3002/3003 | A is an abnormal request, B is a normal request | A failure does not pollute B and does not reuse workspace decommissions | P2 |
| X-19 | Standard SSRST/HSM shutdown × RUN/RESUME/crypto/inquiry | QEMU-wide, worker operation at guest shutdown | Ends as a policy and avoids unfair hart state/definite wait | P3 |
| X-20 | '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' | A/B and Normal process, CMA/buddy/PMP compression | Reuse of resources owned after failure by distinguishing environmental events such as OOM | P2 |

**It is not possible to reproduce all of this table with simple two-thread test.**
The driver of the same file protects the entire ioctl with mutex. Since it is also the subject of RUN ioctl,
If you just issued DESTROY to the same fd in a series, wait before reaching SM.
The result is "driver series confirmation", not confirming the internal competition of X-01.

CAP_SYS_RAWIO
Use a fixed case enumeration, a test object that holds the owner and the life span, and use the SM ID that is acquired for verification.
We do not add any product APIs or any CSR/PMP operation APIs that normally avoid the protection of driver.
Record the layer avoided by probe and the unevaded layer to manifest.

<a id="6-障害注入の設計"></a>

## 6. Failure Injection Design

| ID | Failure stage | Case | Observation |
| --- | --- | --- | --- |
| F-ALLOC-* | EPM/UTM/backing/metadata | A-2001/2006/DRV、X-06/16/17/20 | accurate rollback of allotted resources, free once |
| F-COPY-* | '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' | A-2001/2006/3002/3003/4000、X-18 | failed status, canary, partial change contract, next request independent |
| F-PMP-* | private protection, backing RW/OFF, host restore, all hart release | A-2002/2003/2005/2006、X-01/02/07/08 | Real PMP status, host/enclave frame, timer, reuse status |
| F-IPI-* | Failure before sending, delay before remote application, missing/delaying of application, target hart mismatch | X-06/08、DESTROY | Not allow descriptor/free as it is not complete, distinguishing, receiving, applying, or debug. |
| F-RNG-* | Zkr WAIT/DEAD, WTM valid delay/deficiency/zero/MMIO failure | A-3001、R-3001、X-11/12 | Real backend poll upper limit and error, can you free lock and progress |
| F-CRYPTO-* | provider unavailable/one-side ready/initialization failure, failure in a specific service stage | A-3002/3003、X-09/10/18 | Permission and failure transmission, workspace erasure, justification of the following request |

Injected points are P0 to the source position. Real PMP processing, IPI transport, MMIO, allocator
Put one-shot failure/delay on the boundary and do not replace false implementations or false CSR that make successful.
In the absence of Zkr state, the test-only control to the existing QEMU CPU implementation, the WTM extends the fault mechanism of the existing device.
Standard QEMU/normal firmware/normal driver is disabled, and separates them into dedicated profiles and other results.

controls include case ID, target hart/enclave, stage, fire count, and upper limit time.
"armed" and "fired" are actually different from the "fired" and the unignition is not PASS. When boot, failure is DT, etc.
Use the dedicated control path before starting and running. Do not release the private key or memory with the debug interface.

<a id="7-競合を作る方法と合否判定"></a>

## 7. How to make a conflict and judgment

<a id="71-制御と観測"></a>

### 7.1 Control and Observation

- '', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', '', '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
  affinity is fixed to another hart and simultaneously released. Since the shared area setting of the slide edgecall is process-global,
  Several enclave SDKs are run in the same process thread and do not make harness itself.
- The same fd mutex test is a worker with shared fd, and each worker opens for another file test.
  Same-enclave raw-SBI test is implemented separately with the dedicated probe of the previous section.
- The barrier only does not prove the internal overlap of SM.
  Specify entry/state-reserve/lock-attempt/lock-acquire/PMP-apply/n/return.
  console printf does not make the order of the printf to be Sync or Synchronization proof. The event ring overflow is also found,
  No successful results with essential events.
- deterministic gate is applied to the entrance/safe boundary of the target processing. The same lock is applied during SM spinlock retention.
  Don’t create a gate that will wait for you to unsubscribe from another worker or Linux you need.
  Use a limited delay and external watchdog to avoid misunderstandings with product failures.
- If you are in series after the simultaneous start, check the arrival, wait, and completion and record the "validate lock conflict".
  2Do not request that the service hash sections are in line.

<a id="72-oracle正しさの判定"></a>

### 7.2 or sampling (recognizing the correctness)

Defining the positive status of SM with P0, negative error of standard SBI, Linux errno, and enclave exit values in the other column.
Not just "non-zero"; it enumerates a legitimate series of sequences for competition and examines the pair of winners/lostors.
Example: RUN vs. RUN to the same F: 2 successes, 1 loser corresponds to the contract such as NOT_F: 2H.
RUN vs DESTROY will match the RUNNING de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-re-de-de-de-de-re-de-de-re-de-re-re-de-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re-re

SM slot ID and driver UID can be recycled. The old number ID is not always invalid in the future.
Test-sided allocation generation, in-flight reference, owner, and physical range are inspected.
The strong generation of handles are determined by P0 separately from the current contract.

Data is tracked by pattern and canary per worker/enclave/generation/ss.
ATTEST is signed and verified by independent nonce and pins, and Singing compares the expected commitment in enclave.
Don’t place the key itself on OCALL/log/dump. Don’t guarantee entropy quality with uniqueness or statistics of RNG output.
Determine each output, state, and collection contract without pre-denied, failed or succeeded.

Do not assume that timer will interrupt the processing in any position within SM M-mode service.
ServiceThe time of execution, lock wait, and S-mode return interruption are divided, and the bounded processing and other hart progress are observed.

PMP isolate is extended to the existing edgecall sampling support probe and check it at the same time.
Inspect that the host or another enclave actually attempts to load/store to another owner's EPM and is not allowed.
VA is mapped correctly to the PA and then the cause of access fault etc. is checked.
page fault does not make PMP success proof. Probe exceptions don't catch and panic Linux.
UTM/backing host-visible as a contrast can be referenced as designed and backing after host return
Check that NO_PERM is not included. Keep the page reference during the inspection and free PA
Not for discriminatory reading harness. Use only known pattern, which is not confidential.

<a id="73-回収とfail-stop"></a>

### 7.3 Recovery and fail-stop

The number of resources ledgers is alloc/free, bytes, EID/PMP descriptor, driver IDR/file,
IPI/sampling, timer owner/deadline, andquarantine.
KSB-035 tracks separately and does not claim to release all resources with backing_bytes alone.
CmaFree is a auxiliary indicator that changes even in Linux and other processes, and does not make strict differences.

After successful/reversible failure, recreate normal enclave to confirm the actual data round-trip, end, and destruction.
If the page is unprotected, it is not necessary to recover it and the target page is not recycled.
The current code has sbi_hart_hang and DESTROYING retention when the protection status is unknown.
classify the expected behavior as fail-stop and recoverable errors with P0.

**timeout is not a PASS of fail-stop.** Injected ignition, last reach stage, to S-mode
Check the observation of unrecovered/reuse prohibited by QEMU monitor/GDB etc.
Records the heartbeat of other hart. If it is unobservable, INCUSIVE,
FAIL is the purpose of stopping or misuse of injectables. fail-stop case is executed in another guest and ending.

<a id="74-有限stressのcase"></a>

### 7.4 case of a limited stitch

| ID | The combination of the target function | Result |
| --- | --- | --- |
| S-01 | 2001/2006→2003→3004→2005→3006→2002 | Multiple worker/small-size repetition. Consolidate the resource ledger and normal recreation on each cycle |
| S-02 | 3001/3002/3003/4000 × 2003/3004/2005/3006 | A/B/C to run another service. Check the number of times each worker progresses with the owner of nonce/commitment/s |
| S-03 | S-01/02 × F-ALLOC/PMP/IPI etc. | First, only 1 breakdown is fired and confirmed recovery or isolation after injection. Complex breakdown is after a single case is complete |
| S-04 | C client init/de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de-de | Iteratively observes the collection of FD/resources and driver of C client in the same process. It is not counted for direct verification of KSK-035 in C++ SDK |

S-01-Series raw driver worker for SM/driver and short-lived worker, and C client long-life worker are distinguished.
Specify the maximum number of iterations, the maximum resource amount, and the maximum wall-clock limit, and do not apply to the indefinite load code.
KSB-035 is not treated with the success of C client.
The SDK-specific iteration init/de-de-de-test requires a route to call existing SDKs, leaving the C-only new client to a different range.
You can run the existing C++ executable file from the Comoor, but it is only possible to run the recursive file inside the SDK
It does not cover long-term iteration or new conflicts. When known malfunction is observed, it is recorded as known FAIL.

<a id="8-作成するコードと配置案"></a>

## 8. Code and layout

The following is the initial layout. The current implemented file, the available CLI and the unexpired part are[INTERMALLING README](../../verifications/robustness/README.md)Not all the values are defined.

```text
verifications/robustness/
  README.md                  対象、実行、必要profile、既存caseとの対応
  Makefile                   guest/kernel-module、C用SDK資産/runtimeを再利用
  cases.yaml                 A/R/X/F/Sのcase台帳と期待status・資源条件
  coordinator.c              process起動、barrier、affinity、deadline、結果照合
  workers/lifecycle.c         driver経由のCREATE/RUN/RESUME/DESTROY
  workers/services.c         別enclaveのRNG/crypto/multimem/edgecall
  common/client.c            ioctl、file配置、mmap、RUN/RESUME、明示cleanup
  common/report_check.c      共通report型と既存C暗号primitiveで検査
  enclave/workload.c         pattern、nonce、commitment、yield、bounded computation
  runtime/probes.c           raw引数・不正文脈・page table境界の専用hook
  kernel/probe.c             制御されたSM直接競合、所有権/寿命観測
  kernel/abi.h               version付きの固定case制御とevent取得
  run-guest.sh               guest前提、個別/有限stress/破壊試験の選択
  run-qemu.py                disposable overlay、profiles、host watchdog、manifest
  source-review.md           各caseと製品関数・lock・状態遷移の対応
  evidence/                  入力hash、結果、秘匿情報を含まないevent/ログ
```

The one-shot sampling is placed in SM/driver/QEMU and references the position from the case ledger.
Reuse normal package and common extractor such as 4000 without duplicate existing test programs.
New coordinator, worker, client, report inspection, enclave/runtime sampling, kernel module.
C follows the rules of braces in existing K&R, 4-column, tab8, and single sentences.

Normally limited and recoverable cases in the future `make -C verifications guest kernel-modules`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`run-all.sh` Include. fail-stop, long st, and fault-profile requiredcase are executed separately,
standard suite does not make configuration to stop guest.
Don't overwrite the fault profile to the normal workpiece.

<a id="81-cで実装する際の境界"></a>

### 8.1 Boundary for implementing with C

The first .cpp is a convenience choice for using the Enclave/Params API of the existing host SDK,
C++ is not required for process startup, barrier, affinity, deadline, and competing control.
The new validation code is C and does not hide C++ wrapper.
Python is used for QEMU startup and log counting, shell is used for build/guest operation, and the client body that verifies functions is C.

- The C API is used fork/waitpid, executable/eventfd, ssper_setaffinity, clock_gettime, etc.
- lifecycle client calls open/ioctl/mmap/close from existing ABI of shared/keystone_user.h and sm_call.h.
  libkeystone-host.a or Enclave.hpp do not depend on it. Check version/size, booking arguments, errno/SM status.
- C client can read files of loader/runtime/eapp, page round, area layout, FI, RUN/RESUME,
  OCALL delivery and cleanup are required. See the actual placement contract of the existing SDK to implement the minimum.
  Determine the normal measurement, data round-trip, and destruction with QEMU first without substitute the real ELF loader of the Eyrie side.
  No new client placement failure as SM failure.
- edgecall reuses common structs with existing C libraries. The process-global shared area configuration is
  The design to separate the worker of independent enclave is maintained because it remains in C implementation.
- The report test reuses the SHA3/Ed25519 implementation of shared/crypto_abi.h and existing C.
  C++ Report.hpp/Report.cpp/json11.cpp is not linked to new client.
  Determine the signature target, chain, pins, nonce, and length conditions with source-review and test the regular/modified report.
  The C archive is used or C-only library is confirmed with P0, and the encryption method is not built.
- Makefile builds and links new client with $(CR)_COMPILE gcc.
  explicitly, not make g++ or libstdc++ as a required dependency for new client. Also check the Groongabol/link result.

The existing C++ SDK, samples, and verification implementation will not rewrite all of the language for the reason.
The driver/SM/Eyrie, which is directly tested by the new C code, clearly distinguishes the behavior of the existing C++ SDK.

<a id="9-実装順序と完了条件"></a>

## 9. Implementing Order and Completion Conditions

| TEAM | RECRUIT | Result and Completion Conditions |
| --- | --- | --- |
| P0: Contract/observation design | C client's normal placement/measuring/C verifier contract confirmation, all 11 FID, driver, standard SBI status/lock order/resource/expected status. Isolate existing cases and unmounted amounts | cases ledger, source-review, legal order, observation method, and position of the program are confirmed. Undetermined contracts are not imminent to the existing implementation |
| P1：lifecycle/driver | A-2001/2002/2003/2005/2006/3004/3006/4000, each group, the lifecycle of R, X-01-08/14-17, priority. First, driver series is in line, and then SM competence. | Causes to be executed/recovered, rejected, regenerated, and actual overlapping. New bugs are recorded in KSB and retested after fixing. |
| P2: Failure injection and service conflict | F-ALLOC/COPY/PMP/IPI, R-3001/02/03, X-09-12/18/20, RNG/provider fault implementation | Real fire, bound failure, workspace isolation, recovery/isolation. Fail-stop of another guest is also available |
| P3: Mixing and Expansion | X-13/19, All hart combination, limited stamping and complex fault | Recreated seed, iteration count, coverage, resource tendencies, and last regular suite recursives |

P1 is required to control the simultaneous execution of P0.
The PMP failure details test is completed after the P2 fault process is introduced.
The critical PMP/property/rollback bug is fixed earlier than the st
The problem that you discovered is[Bug Book](keystone-bug-report.md)Registration and test ID, origin, modification,
Add the re-run result to the same entry. Only the risk on the plan is not registered as a fixed bug.

<a id="10-実行matrixと記録"></a>

## 10. executing matrix and recording

First, create a repeatable conflict with 2 hart and then extend to K3 default 16 hart.
Sstc on/off, usually crypto unavailable/qemu-dev, multimem on/off, is only a case combination.
RNG 3 Backend, no matter how long it is, no matter what case is.
EPM/backing separates small capacity, TOR non-NAPOT boundary, 256 MiB class, upper/depletion.
2 Check the hart configuration and CMA capacity and kernel command line before starting.
Real-world WTM ownership, DMA/IOPMP, unintegrated paging/hash/crypto, hotp/suspend,
The single enclave multi-thread, FP/Vector complete support is not included in the "existing function" pass.

Required fields for each result: case/category, FID set and standard SBI EID, A/B/same distinction, file/UID/SM ID/generation,
hart placement, request ssperence, legal order/real event, stage and fire count, full status, data verification,
commit/profile for collection/isolation, timeout observation, seed/repetition count, all deliverables hash.
If you return the normal end, you will not make a conflict case to PASS. If you do not reach or inject the conflict, you will be notified.

PASS / FAIL / PASS / INCONCLUSIVE / SETUP_ERROR
The reason for the above IP is to be unsupported profile, etc., and the version mismatch is required.
SETUP_ERROR does not include the host success. The case is not counted as PASS as PLANNED.

Complete judgment is shown in case, same FID conflict, X function vs., fault stage, coverage of hart/profile for each implementation function.
All PASS is not generalized to the actual machine or all combinations, with the number of cases and unimplemented range.
