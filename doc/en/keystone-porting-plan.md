**English** | [日本語](../ja/keystone-porting-plan.md)

<a id="k3-keystone移植状況と残作業計画"></a>

# K3 Keystone Transition Status and Residual Work Plan

Include: Linux Sstc/SM M_TIMER, and FID 4000
FID 4000 implementation completed:[2f87a9d57](https://github.com/yutaka-ishikawa/public/commit/2f87a9d5736d7653c512e050e944f17b787098e5). This is the full QEMU service.
Verification status update: 2026-11-09,`bb84fa987` After the deployment and diagnosis modification, the user receives all valid PASS for the off-reconfirmation procedure.
First Survey `8b5e1d870` Keystone
`b8c2385355b2afb5b94a4e5dc503936f1502b972`。
The old plan "unimplemented random number, attestation, sealing" is not applicable to the present.

The "implemented" of this document is determined about the specified environment and scope.
QEMU implementation completion, guest test success, and actual operation confirmation are recorded separately.
The following commit link refers to the implementation history of this repository.

<a id="1-現状と完了コミット"></a>

## 1. Current and Complete Commits

<a id="sbi機能"></a>

### SBI Function

Keystone extension ID `0x08424b45`.Number of table is FID.
BASE [Default](../../keystone/sdk/include/shared/sm_call.h)、
[OpenSBI adapter](../../keystone/sm/src/sm-sbi-opensbi.c)、
[SM Service](../../keystone/sm/src/sm-sbi.c)。

| FID | Function/Current status | Commits to Implement and Correct | Validation range and residual work |
| --- | --- | --- | --- |
| 2001 | YAMAHA: Connected to measurement, PMP setting, and EPM securing. | The first time survey has already been connected. [6c32be5b3](https://github.com/yutaka-ishikawa/public/commit/6c32be5b3)TOR PMP support for all hart [59a848b72](https://github.com/yutaka-ishikawa/public/commit/59a848b72)Non-NAPOT EPM compatible,Eyrie [87efe630c](https://github.com/yutaka-ishikawa/public/commit/87efe630c)。 | QEMU tested the 2/256 MiB free-memory configuration. Concurrent execution and resource depletion cover testing remain. |
| 2002 | DESTROY: Connected. The ownership, PMP failure processing, ID width are displayed. | [cc885e6ad](https://github.com/yutaka-ishikawa/public/commit/cc885e6ad).Example DESTROY and reuse tests on real guests [0977df6be](https://github.com/yutaka-ishikawa/public/commit/0977df6be)。 | QEMU suite checks the repetition and release. Additional DESTROY features that compete. |
| 2003 | RUN: Switch from OpenSBI frame to enclave. | '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' [75f5c0377](https://github.com/yutaka-ishikawa/public/commit/75f5c0377)ID width: 2 [cc885e6ad](https://github.com/yutaka-ishikawa/public/commit/cc885e6ad)。 | QEMU suite does not mean all extension status of the optional command line. |
| 2005 | RESUME: OCALL has been connected. | Same Frame Switching Base [75f5c0377](https://github.com/yutaka-ishikawa/public/commit/75f5c0377).The current guest recursive test is [0977df6be](https://github.com/yutaka-ishikawa/public/commit/0977df6be)。 | Receives a report of all current PASS programs including STOP→RESUME by OCALL and real timer. The migration and conflicts remain unconfirmed. |
| 3001 | RANDOM: Zkr, Jupiter2 WTM, and interface+ development counter for other models have been implemented. | Features, QEMU models, and 7 cases [867a23e57](https://github.com/yutaka-ishikawa/public/commit/867a23e57).native SDK stop fix [2c99fb066](https://github.com/yutaka-ishikawa/public/commit/2c99fb066),native inlet fix [9455ab462](https://github.com/yutaka-ishikawa/public/commit/9455ab462)。 | 7-case PASS with QEMU in user environment. The actual machine WTM and the actual machine Zkr are not available and the quality is not confirmed. The counter is not a citologic random number. |
| 3002 | ATTEST: Common provider, report generation, signature chain, and external pin verifier are implemented. | First implementation [9bdd68447](https://github.com/yutaka-ishikawa/public/commit/9bdd68447).native crypto archive separation [08f0ac69c](https://github.com/yutaka-ishikawa/public/commit/08f0ac69c), the point of arrival including the start failure correction is [9455ab462](https://github.com/yutaka-ishikawa/public/commit/9455ab462)。 | QEMU checks the normal and unavailable rejection of qemu-dev. The actual key provider and the authenticated boot are not implemented. |
| 3003 | GET_S-S-ING_KEY: Connected existing sef and signature to the common base. | 3002 simultaneous implementation [9bdd68447](https://github.com/yutaka-ishikawa/public/commit/9bdd68447), the point of the naative execution correction [9455ab462](https://github.com/yutaka-ishikawa/public/commit/9455ab462)。 | QEMU confirms known values, identifier separation, restart consistency, etc., and remains the actual machine permanent key, update operation, and encrypted storage sample. |
| 3004 | STOP: 0/1, pre-denied invalid request, host status/a1 and switched processing have been implemented. | Existing Switching Base [75f5c0377](https://github.com/yutaka-ishikawa/public/commit/75f5c0377).Return ABI and add a dedicated real guest test [9b7285ae5](https://github.com/yutaka-ishikawa/public/commit/9b7285ae5). timer path correction [e4a736519](https://github.com/yutaka-ishikawa/public/commit/e4a736519)11 OCALL tests with Sstc coexistence and independent MTIMER [bff3e8dcb](https://github.com/yutaka-ishikawa/public/commit/bff3e8dcb)。 | The QEMU all valid PASS including Linux after coexistence has been verified to the user. The current suite includes direct yield, fraudulent claims, normal timer section, guest timer cancellation, and host sleep/ sup. The actual and competing coverage is still valid. Details are [3004 mount record](keystone-sbi-3004-implementation.md)。 |
| 3006 | EXIT: Connected to host return with exit value. | Frame Switching Base [75f5c0377](https://github.com/yutaka-ishikawa/public/commit/75f5c0377), Real guest test [0977df6be](https://github.com/yutaka-ishikawa/public/commit/0977df6be)。 | Check the normal end of suite. The full end value and abnormal end condition cover test remains. |
| 4000 | CALL_PL: multimem: K3 has been integrated. | [2f87a9d57](https://github.com/yutaka-ishikawa/public/commit/2f87a9d5736d7653c512e050e944f17b787098e5)。 | Valid/disabled in real QEMU, Sstc on/off, 256 MiB super CMA/TOR, abnormal system and recovery. paging is another process. |
| 2006 | K3 extension : ATE_ENCLAVE_V2: backing registration with version. | [2f87a9d57](https://github.com/yutaka-ishikawa/public/commit/2f87a9d5736d7653c512e050e944f17b787098e5)(4000 and simultaneous implementation) | We have maintained the old 2001 and registered the duplicate of the unauthorised header, range, and other enclave. |

**2004 is not defined.** Tests rejection responses to undefined numbers without adding them as unmounted functions.
The first time investigation before the connection is not indicated as the primitive implementation commit.

<a id="共通基盤開発環境"></a>

### Common Base and Development Environment

| RECRUIT | Reach and Commit | Remaining Range |
| --- | --- | --- |
| Bianbu and Keystone | [03c05080f](https://github.com/yutaka-ishikawa/public/commit/03c05080f)。 | It is not a boot image generation of the actual machine. |
| SDK/Eyrie inlet and naative start | build-id [345f9d2bd](https://github.com/yutaka-ishikawa/public/commit/345f9d2bd),gp initialization [9455ab462](https://github.com/yutaka-ishikawa/public/commit/9455ab462)。 | Do not mean applying to full-upstream example using proprietary linker script. |
| Large capacity EPM | DMA/CMA [6c32be5b3](https://github.com/yutaka-ishikawa/public/commit/6c32be5b3) → TOR [59a848b72](https://github.com/yutaka-ishikawa/public/commit/59a848b72) → Eyrie map [87efe630c](https://github.com/yutaka-ishikawa/public/commit/87efe630c)。 | 256 MiB EPM is used for 256 MiB because it contains runtime etc. when the MiB free-memory is specified. |
| Common Keys, Measurements, Crypto Services | [9bdd68447](https://github.com/yutaka-ishikawa/public/commit/9bdd68447)。 | qemu-dev and unavailable only for development. No hardware provider. |
| QEMU verification | Removed simulated trial and moved to real guest [0977df6be](https://github.com/yutaka-ishikawa/public/commit/0977df6be), crypto-suite integration [9bdd68447](https://github.com/yutaka-ishikawa/public/commit/9bdd68447)SBI number display [d96b39cbd](https://github.com/yutaka-ishikawa/public/commit/d96b39cbd)。 | Not all competitions. |
| build/install and make by component | [12f9ca522](https://github.com/yutaka-ishikawa/public/commit/12f9ca522)。 | `make` only build,`make install`。 |
| Makefile version hello sample | RECRUIT [136207442](https://github.com/yutaka-ishikawa/public/commit/136207442)、`samples/helloworld` RECRUIT [069dd0d05](https://github.com/yutaka-ishikawa/public/commit/069dd0d05)。 | The sealing/attestation version is not added. |
| QEMU shutdown／reboot | [4011d1c9d](https://github.com/yutaka-ishikawa/public/commit/4011d1c9d)。 | Checking with the actual machine reset controller is required separately. |

<a id="2-現在の検証結果と再現方法"></a>

## 2. Current validation and reproduction methods

2026-11-09, development and diagnosis correction `bb84fa987` I just guided the
`run-qemu.py --all --sstc off` The user received a report with "All Paths" for the reconfirmation procedure.
**All validation through current Linux guest driver, OpenSBI, SM, Eyrie/enclave
Success confirmed even when re-running users**. The failure of the previous explicit off log is not recurring in the current environment.

Sstc on/off 3 boot all suites and random number 7 cases, usually on/off for 0
Verified. 3004 11 OCALL, normally suspended / RESUME, host sleep/nup,
Includes crypto and 2/256 MiB edgecall and PMP reference rejection.

This user report is a success declaration, and new serial log manifest is not attached.
The reason for the past timer cancellation is 0 times, but the staticfact match of the time is not confirmed,
Not to handle unresolved execution failure to stop current transplantation.
The actual machine, all hart fixed execution, migration, and competing cover verification is still another residual work.

History:`9455ab462` after all PASS, 3004 added timer failure,`e4a736519`,
`bff3e8dcb` Sstc Coexistence,`bb84fa987` After the deployment and diagnosis modification, I reached all PASS again.

Reproducion (default Sstc enabled profile):

```bash
git pull
make build JOBS=4
# 起動中のQEMUを正常終了してから
make install
python3 verifications/crypto/run-qemu.py --all
```

`verifications/crypto/results/manifest.json`, each serial log,`results/rng/`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
Upon execution `git rev-parse HEAD` Save.
Source placement of real tests [verification README](../../verifications/README.md) See
This is a test that passes through the Linux guest → driver → OpenSBI → SM → Eyrie/enclave, not the simulated execution of SM.
QEMU succeeds are not handled with the success of the Mirk-V Jupiter2 machine.

<a id="明示的なsstc-offログとクラウドでの追加実行"></a>

### Adding an explicit Sstc off log and cloud

then the user `--all --sstc off` In the log, the STOP timer section and package deployment failed.
The success of this off is not spread to all PASS declarations.
[bb84fa987](https://github.com/yutaka-ishikawa/public/commit/bb84fa987)3 boot all suites + random number 7 cases in new Linux environment
All PASS has been confirmed. All trace=0 version of on/off has been confirmed.
After that, check all PASS re-run in the user environment. The reason and staticfact match of the original timer canceled 0 times is
Leave it to KSB-031 as a undetermined history, and remove it from the current run-away item.
[Search and hash results](keystone-verification-off-log-followup.md)See

<a id="3-再利用方針keystoneとopensbi"></a>

## 3. Reuse Policy: Keystone and OpenSBI

We will examine the included OpenSBI first and prioritize the functions available in the same contract.
If you do not have the same value, you should transplant Keystone’s existing implementation and not recreate cryptographic algorithms.

- 3001 recycled OpenSBI Zkr detection, timer API, and DT processing and Sync processing.
  WTM transplanted the CPU MMIO access function of the OP-TEE K3 of the vendor.
  Not implementing mailbox RPC to a secure processor.
- 3002/3003 Keystone compatible report and sealing service to OpenSBI included
  Reuse Keystone’s encryption implementation because SHA3/Ed25519/EDF libraries were not found.
  Use the supported load/store, spinlock, memory operation and ecall base of OpenSBI.
- paging enclave-specific ownership, measurement, and swap management are not altered in general memory operations of OpenSBI.
- HSM/timer/IPI/reset extensions connect to existing OpenSBI systems and do not increase their own management system.

This survey conclusion is about the bundled version, and does not claim the future version or the entire implementation of other companies.

<a id="4-未実装未統合検証待ちの区別"></a>

## 4. Unmounted, Unintegrated, Waiting for Validation

| RECRUIT | CATEGORY | Sources and current limitations |
| --- | --- | --- |
| Provider for 3002/3003 of real machine | Unmounted | `security/security.c` qemu-dev `k3_b1_platform_provision()`''' is a failure. The key supply is not completed only by the description inspection. |
| Jupiter2 WTM RNG | Unchecked and actual machine | `rng/rng.c` CPU MMIO path. You need to add DT, adjust ownership with Linux/OP-TEE on clock and RNG. QEMU is part register model. |
| hart PMP, IPI, timer | Needs to wait for verification and conform work | Even if K3-based OpenSBI is common, the match between FSBL/FIT, input DT, real PMP/PMACFG, and actual interrupt configuration is not confirmed. |
| CALL_PLUGIN／multimem | K3 Integrated QEMU Verified | P0〜P2 complete.[IMPLEMENT & VERIFICATION](../../verifications/sbi-4000/README.md).PMP failure and simultaneous execution is not included.[Aberration and Competition Planning](keystone-abnormal-concurrency-verification-plan.md)A-2006/4000, X-ray/08, F-PMP/IPI etc. |
| paging | Code: K3 Unintegrated | FID 4000 P3. PAGING of runtime is default. |
| PAGE_HASH／PAGE_CRYPTO | Codes and Unintegrated | The connection to paging, swap, or random number supply is assumed. It is not paging completion only by random number transplant. |
| Upstream attestor.ke/tests.ke equivalent | Integrated into a sample | Makefile with samples/attestation and samples/tests. Fits to external pins, regular reports, and expectretval.[Integrated Recording](keystone-examples-integration.md)。 |
| samples/attestation | Add to cart | challenge/report Makefile version. Check with qemu-dev profile. |
| samples/sealing | Unadded independent app | The sample data-sealing example of samples/tests is integrated. It is not a cryptography example with a restore/authentication after saving/rebooting. |
| IO/LINUX/NET syscall options | optional, wait for the range | Eyrie has an existing implementation. It is divided into all Linux syscall porting requirements and select the necessary API. |
| CPU hotplug／suspend | Not covered by current fixed online policy | PMP and HSM are not guaranteed to be matched with the denied. |
| Linux Sstc/SM M_TIMER | [bff3e8dcb](https://github.com/yutaka-ishikawa/public/commit/bff3e8dcb)'User PASS' is now available. | [Collaborative implementation](keystone-sstc-coexistence.md). Check on/off with minimal execution, and then receive all PASS reports for all Linux suites. Check all on/off options for additional cloud Linux execution. All PASS even after the offer off log fails. No past causes. Sstc direct release to enclave is not applicable. |
| FPU/Vector status management | Survey and wait for expansion | The FP/Vector is saved and restored from the general integer context operation. |
| DMA／IOPMP | Unmaintained for real machines | CPU PMP testing can not verify device DMA isolation. |
| single enclave multi thread | Constraints that can be upstream | `MAX_ENCL_THREADS=1`. Not only K3 porting leaks with multiple enclave execution and another extension. |

<a id="5-今後の実装計画"></a>

## 5. Future implementation plan

The following is a plan for residual work. All current suite PASS is achieved and is divided into undelivered extensions and additional validation.
Add implementation commit, target profile, execution result and unconfirmed range to this document at each stage.
QEMU work column and actual machine work column can be arranged in a line, but it does not handle the part that does not have actual machine materials in a guess.

<a id="n0現行機能の回帰残る検証を先行"></a>

### N0: Precedents the recursive and remaining validation of current functions

The specific code creation plan for abnormalities and conflicts is[Aberration and Competency Verification Plan](keystone-abnormal-concurrency-verification-plan.md)See
Classify fault injection, vs. function between single FID failure, same FID conflict, different FID/driver/timer.
New cases listed in this plan are not implemented and unrun, and are handled separately from all existing PASS.

1. Save HEAD and staticfact manifest based on all current suites.
2. The current 3004/Sstc coexistence suite has been verified by all users.
   Added Linux execution record for both profiles in the cloud. All PASS is also used to rerun users. The following is the scope of all hart and migration etc.
   Next, add non-0 EXIT, multi-enclave alternating, RUN DESTROY, resource depletion recovery.
3. One-side ready/initialization failure of cryptoprovider, expected behavior of key/root change, SM update,
   Check the abnormal path that does not pass the existing matrix such as Zkr WAIT/DEAD with a dedicated profile.

Completion conditions: You can check the expected status, data, return, and resource reuse in each condition.
Displays the target SBI number and test name, and does not make PASS. Simulate SM test is not added.

<a id="n1アプリ開発用サンプルexample統合済みsealing利用例は残る"></a>

### N1: Sample for application development (example integrated, sealing example remains)

commit the integration:[8d8fd5b9c](https://github.com/yutaka-ishikawa/public/commit/8d8fd5b9c8e52f54169064548dad074e20ac5186)。

hello(samples/helloworld), hello-native, attestation, upstream tests
Integrated into a sample. The same value, expected end value, and external metadata inspection and
We prepare guest execution script and leave the original keystone/examples without changing.
The difference between the old fixed key, fw_jump padding, and the native entry is[Integrated Recording](keystone-examples-integration.md)See

Remaining:`samples/sealing` Add a data storage and restoration example by the acquired key.
Investigate the authenticated cigarette library and check for reconstruction and reconstruction after restart.
The integrated data-sealing example is a confirmation of the key acquisition, not the completion of this storage and restoration example.
SBI 3002/3003 is not the stage to implement new implementation.

<a id="n2sbi-4000multimemの登録照会解放完了"></a>

### N2: SBI 4000/multimem, queried, and released (completed)

[FID 4000 implementation plan](keystone-fid-4000-plan.md)P0 to P2
Secure another backing area with SDK/driver and register to SM with Extend '' '' '' '' '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '
4000 returns the registration value to EPM and releases it when DESTROY/close.
Reuse the ecall/sampling inspection of OpenSBI and existing IPI/PMP mechanism.

QEMU, registration of duplicates to other enclave, OCALL/RESUME/timer interrupt/CPU switch,
256 MiB + 4 KiB CMA/TOR, confirm the recovery of the driver retention after the repetition and process.
Result and hash[RECORD](../../verifications/sbi-4000/results.md)See
The lack of host resource release such as fd of the SDK is not completed by KSB-035.

### N3：paging→PAGE_HASH→PAGE_CRYPTO

N2 has been completed. Start as the next step. Reuse existing Keystone paging/Mer-swap implementation and
First, evict/swap-in, then hash, and finally enable encryption.
PAGE_CRYPTO requires random number profile and key/counter management available.

Complete condition: read and write data beyond real EPM, match after swap-in, reject external data modification,
Check the process of failure and recovery after the completion of the event with QEMU guest.
Distinguished test reuse and real enclave route testing.

<a id="h0jupiter2実機の起動条件を確定"></a>

### H0:Jupiter2 actual machine start condition is confirmed

GET IN [RECRUIT](../../hardware/jupiter2/jupiter2-hardware-compatibility.md) , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
[Inventory](../../hardware/jupiter2/jupiter2-hardware-inventory.json) Reuse
What you need is OpenSBI, OpenSBI, DTB, and actual vendor commit.
defconfig・build method, FSBL/FIT load specification, PMP/PMACFG etc. value in M-mode.

Work: Separate QEMU and the build profile of the actual machine, and match the boot container area and DT override.
Complete condition: Linux and full hart are launched on the intended firmware and hello is completed on the board.
This condition is not met only that the existing OpenSBI is the same K3 branch.

<a id="h1全hartwtmshutdownの実機適合"></a>

### H1:Full hart・WTM・shutdown real machine fit

Follow H0 to specify PMP/TOR update and Groonga, IPI, timer interruption, recovery, and reset for each CPU type.
WTM uses existing MMIO implementation to confirm DT and clock ownership.
Prioritize the OpenSBI existing IPI/timer/reset mechanism.

Complete condition: The actual machine has a basic suite and 3001 applicable case.
Zkr selects the actual machine based on the extended detection and CSR access results.
Reading data with WTM and recording random number quality and isolation guarantees.

<a id="h2実機用鍵測定providerと30023003"></a>

### H2: Provider and 3002/3003

1. Defining the pre-boot stage and trust, the permanent device key, and the key delivery and erasure.
2. Add a hardware provider to the common security base. Even if you use B1 descriptor,
   Connect to the actual processing that meets the authenticated handoff, area protection, and all hart ownership.
3. Defining the authentication and measurement range of boot image according to actual machine load/relocation method, distribute the external pin.
4. Test the key and signature matching at 3002/3003 normal system, unprepared, restarted, and updated.

Completion condition: Validate the report with the actual device identity without using qemu-dev, and at the expected lifetime of the permanent key
You can restore the seal data. Keep unavailable when lacking information.
QEMU also has a provider's normal/fail profile, but the reliability of the actual hardware is confirmed separately.

<a id="n4h3要求する用途に応じた拡張"></a>

### N4/H3: Expanded according to the required application

- IO/NET syscall: Select the required API and enable existing Eyrie implementation to test success, error, and OCALL return.
- FPU/Vector: Defining the target value, saving and restoring between host/enclave, initial value, and calculation result after interruption.
- hotp-n/suspend: Enabled after matching the return of OpenSBI HSM, PMP generation replay, and offline hart.
- Directly published Sstc to enclave: Linux coexistence is implemented. If you use stimecmp to Eyrie, you can design additional independent state management and interrupt delivery.
- DMA/IOPMP: Defining the model of the actual device first, check with IOPMP setting and real DMA access.
- Single enclave multi-thread: independent from normal transplantation as an additional design beyond upstream constrain.

These terms of completion are embodied at each design. All current PASS does not mean these completions.

<a id="6-推奨する次の順序"></a>

## 6. Recommended next order

```text
QEMU: N0 回帰拡充 → N1 サンプル統合 → N2 multimem → N3 paging
実機: H0 起動条件 → H1 全hart/WTM/reset → H2 鍵・測定/3002/3003
用途別: N4/H3 syscall・拡張状態・電源管理・DMA（必要な項目から設計）
```

Use normal Makefile, existing build/install configuration and approved K&R style for each implementation.
The problem that you discovered is [Result](keystone-bug-report.md) Register and implement commits
Add the validation range. Do not make the evidence of success, only execute the commit.

<a id="関連資料"></a>

## RECRUIT

- [SBI 3001](keystone-sbi-3001-implementation.md)／[3Mold design](keystone-sbi-3001-three-backends.md)
- [3002/3003 Common Plan](keystone-sbi-3002-3003-joint-plan.md)／[RECORD](keystone-sbi-3002-3003-implementation.md)
- [cumulative correction](keystone-cumulative-changes.md)／[Result](keystone-bug-report.md)
- [verification and source placement](../../verifications/README.md)／[build/install](make-build-install.md)
- [Real-time fit](../../hardware/jupiter2/jupiter2-hardware-compatibility.md)／[WTM Survey](jupiter2-security-engine-rng.md)

<a id="sbi-3004の追加ログ対応"></a>

### SBI 3004

[e4a736519](https://github.com/yutaka-ishikawa/public/commit/e4a736519)Fixed a 4-byte sequence shortage of vectors that have not yet been applied to Sstc suppression in QEMU.
The original 3boot stops with the STOP test and is not the subsequent crypto/edgecall PASS.
I checked M_TIMER→STOP→RESUME→EXIT→DESTROY after modification on the minimum real QEMU SM/Eyrie route,
I have not confirmed that Linux suite re-run was unchecked. I have received all PASS reports after coexistence.[RECORD](keystone-sbi-3004-implementation.md)See

<a id="linux-sstcsm-m_timer共存の実装到達点"></a>

### Linux Sstc/SM M_TIMER

[bff3e8dcb](https://github.com/yutaka-ishikawa/public/commit/bff3e8dcb)I updated to the Linux system.
independent 10ms SM timer, save/restore host status, enclave, choreography,
QEMU `--sstc on|off` and 11 OCALL dedicated tests.
The minimum real SM/Eyrie route confirmed both profile interruptions and host expiration restoration.
[Design and verification range](keystone-sstc-coexistence.md) See all Linux-only suites that are compatible with all users.
After that, all users have received a PASS report for the off-reconfirmation procedure. The actual machine is not confirmed.
