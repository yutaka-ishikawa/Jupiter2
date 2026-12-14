**English** | [日本語](../ja/keystone-optee-coexistence-design.md)

<a id="keystone用opensbiにop-teeを同居させるための追加機能"></a>

# Additional features for OP-TEE to OpenSBI for Keystone

Date of investigation: 2026-11-16 (JST). Subject:`yutaka-ishikawa/public` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`main`、commit `b8e00948688c7d6d15a7f9b31a37dee51ce7905a`。
This document is a design study based on current source. It is not done with code change, build, QEMU execution, and actual machine testing.
The results of external series are referenced to existing materials, and it is not reverified the current state of the upstream.
Section 9 is a supplementary design based on the actual aircraft record of 2026-11-26 (JST).

<a id="1-結論と要件"></a>

## 1. Concluding and Conditioning

**The configuration of the same Linux process is designed with the Keystone SDK and libteec.
The keystone SM and OpenSBI domain are not established.
This is the management of common PMP management and Linux, Enclave, OP-TEE execution status and destination.**

The same residence here is the following meaning:

- One process can create and execute Enclave and execute the command to return the OP-TEE TA session.
- You can execute TA while holding and stopping Enclave and restart Enclave while holding TA session.
- In the same hart, each of the Linux is called semanticly. Concurrent execution in multiple hart is added step by step.
- The route that calls TA directly from Enclave, and the route that enters Enclave directly from TA is not included in the initial requirements.

The "Choose the CV" method is simply not to satisfy the requirements. On the other hand, two APIs are
You don’t need to integrate Enclave into a new API or reimplement Enclave as an OP-TEE TA.
Linux itself does not mean the TA session close or Enclave de

<a id="2-現在すでにある機能と不足"></a>

## 2. Current features and lacks

| RECRUIT | Facts that have been confirmed in the current source | Changes required for the living room |
| --- | --- | --- |
| OP-TEE dispatcher | [fdt_mpxy_opteed.c](../../opensbi/lib/utils/mpxy/fdt_mpxy_opteed.c)COMMUNICATE/COMPLETE, has a trusted/untrusted domain switch | No re-addition. Set up a connection to call, input, return, and common isolate management |
| Configure | [k3_keystone_audit_defconfig](../../opensbi/platform/generic/configs/k3_keystone_audit_defconfig)y `CONFIG_FDT_MPXY_OPTEED=y` | config enabled. Include config, DT, and payload. |
| domain | [sbi_domain_context.c](../../opensbi/lib/sbi/sbi_domain_context.c), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`switch_to_next_domain_context()` hangs when Keystone is enabled and usually excluded PMP reconfiguration | Holds the gate until it replaces the common transition processing of the verified |
| PMP at startup | [sbi_hart.c](../../opensbi/lib/sbi/sbi_hart.c), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`k3_keystone_root_pmp_configure()` saves the area and places the whole area at the end | Expanded to Linux/OP-TEE/Enclave |
| PMP slot plan | [k3_keystone_boot_slots.h](../../opensbi/include/sbi/k3_keystone_boot_slots.h)16 slots for QEMU,fallback 15, Minimum 3 slots for Keystone | Recalculation of capacity and priority for OP-TEE permanent and additional sampling. No fixed value is applied to the actual machine. |
| Enclave Switch | [enclave.c](../../keystone/sm/src/enclave.c)Changed the OS region authority, EPM, etc., vector, timer independently | Connect to the SM side to common management because it does not go through domain switch |
| SBI privileges | [sm-sbi-opensbi.c](../../keystone/sm/src/sm-sbi-opensbi.c), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`cpu_is_enclave_context()` host/enclave FID | Distinguished OP-TEE domain from Linux host and specify the permission |
| Linux OP-TEE | [mpxy_sbi.c](../../linux-k3/drivers/tee/optee/mpxy_sbi.c): : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : | Corresponsible mailbox setting, connection with DT, boot, CPU transfer, hotp connection, return check at the same time |
| FP/Vector | [thread.h](../../keystone/sm/src/thread.h)FP/Vector storage space is not available. | Implementing, initializing, restoring, and erasing on both switch paths, or force off unsupported functions |
| Start/Distribution | The user space single-set living configuration with OP-TEE payload is not established in the current Keystone implementation procedure | Add payload load, booking area, initialization of the program, rootfs and verification instructions |

Existing[Intake Plan](optee-opensbi-keystone-merge-plan.md)The P5 is a document that embodies this requirement.
"Remove dispatcher" and "Remove separation and move both" are handled as a separate process.

<a id="3-推奨する呼出し構造"></a>

## 3. Recommended call structure

```mermaid
flowchart TD
    P[同一Linuxプロセス] --> K[Keystone SDK]
    P --> T[libteec / TEEC API]
    K --> KD[Keystone Linux driver]
    T --> TD[Linux TEE / OP-TEE MPXY driver]
    KD --> SM[Keystone SM / SBI]
    TD --> MP[MPXY OP-TEE dispatcher]
    SM --> C[M-mode共通隔離・実行状態管理]
    MP --> C
    C --> E[S-mode Eyrie + U-mode Enclave]
    C --> O[S-mode OP-TEE core + U-mode TA]
```

M-mode is a common trust base. OP-TEE core and Keystone are also available in the same area.
policy is not accessible from S/U-mode. OpenSBI domain is not created by Linux process,
Use for Linux and OP-TEE execution and resource ownership. Enclave ID and TA session ID should be kept separately managed.

The minimum operating example of the app is the following order (the API concept procedure and not the executed code).

1. Create Enclave with Keystone SDK.
2. `TEEC_InitializeContext()`、`TEEC_OpenSession()` Open TA.
3. Run Enclave and return to Linux with OCALL etc.
4. Same process `TEEC_InvokeCommand()` Call and use Linux through the required RPC.
5. RESUME the same Enclave and continue to use the TA session.
6. close/finalize session/context and deny Enclave.

If you want to use TA from Enclave, you can use OCALL to return to host and add the host to the configuration that calls libteec.
Data via UTM and TEE shared memory can be seen from Linux.
If you have additional requirements, you can design a mutual authentication and encrypted message separately.
The same PID is not the same as TA and Enclave cilitary identity and trust.

<a id="4-必須追加機能"></a>

## 4. RequiredAdditional Function

<a id="41-共通pmp-policy管理最優先"></a>

### 4.1 Common PMP policy management: top priority

Consolidate the final authority to rewrite PMP CSR to one management layer in M-mode.
SM and OpenSBI are not able to reset all slots independently.
Existing slot bitmap split is reusable, but it is only possible to apply for the re-switch authorization.

OpenSBI/SM permanent area, OP-TEE core/ static pool, EPM, UTM, and
backing area, TEE shared memory, MMIO, and Linux RAM.
Retains the status of the application to the owner, duration, R/W/X, slot, generation, and all hart in each region.
The internal separation of each TA is carried by OP-TEE, and M-mode isolates the entire OP-TEE private pool from the outside.

| RECRUIT | Linux running | Enclave E | OP-TEE running |
| --- | --- | --- | --- |
| OpenSBI/SM private | Default | Default | Default |
| OP-TEE core/private pool | Default | Default | R/W/X only required |
| EPM | Default | E-mail | Default |
| EPM of other Enclave | Default | Default | Default |
| E UTM/backing | Permits according to host-side applications | Permits to existing contracts | Initial design rejects |
| TEE Shared Area | RECRUIT | Initial design rejects | RECRUIT |
| Normal RAM/MMIO | Linux | Only the scope specified | OP-TEE only required |

This is not the page table permission of individual TAs in the S/U-mode circumference policy table.
If you want to use TEE shared areas to dynamic pages on RAM, the registration will also be reflected in policy.
In the initial version, the validation range is reduced when limited to fixed shared pool.

PMP**Small number matching priority**OP-TEE RAM allow is greater than EPM deny
If the first match, the slot owner will break the protection even if it is separate. Enter the OP-TEE while leaving the slot for Linux,
or the method of using existing processing to switch OS allow only for Enclave is insufficient.
TOR is also dependent on the lower limit address of the neighboring slot, so you can book as a pair you need instead of a single slot.

slot number is calculated from the actual DT and the area. In concept, it is used for permanent SM/firmware, OP-TEE,
Determine the dynamic EPM deny/sampling, UTM/backing, shared area/MMIO, and fallback.
NAPOT requires 1 entry and TOR, so you can get up to Enclave.
Do not assume it in a uniform manner. Insufficient capacity is expressly rejected when executing ATE or configuration, and does not interfere with the protection rules.

OP-TEE private area is EPM/UTM/backing both SM 's ''s ''s ''' ''s ''' preflight' and 'PMP allocator'
Include Linux `reserved-memory` You can't specify malicious SBI arguments only.
On the other hand, you need to refusal duplicates with EPM/SM/OP-TEE private to register shared memory on the OP-TEE side.

<a id="42-全hart同期と原子的な遷移"></a>

### 4.2 All hart-synchronous and anatrical transitions

Expands existing PMP IPI Sync and HSM admission. Also, stop, start, and hart to return suspend
Don't put S-mode until you apply the latest policy. Even if you simply fix the CPU affinity of Linux,
No access to the area of the hart.

The following is the contract for common transition.

1. Check the source, destination, return to the source, and resource generation and book transitions.
2. Pre-verify the new policy slot capacity, duplicates, priority, and target hart.
3. Deprive the required permissions first and check the application, CSR readback, and the scope of the application by the target hart.
4. Save old state and introduce new permissions and context. Perform necessary TLB/instruction Sync.
5. commit and mret the allocation and execution status of the uterus after the establishment of protection.

Manage the creation and release of global EPM and the execution privileges of single hart separately.
Even when you create an EPM during the OP-TEE execution of other hart, you must be able to specify the EPM in all hart.
When PMP update, IPI sampling, and context securing fail, rollback or fail-stop to the confirmed old state.
Pages that are unclear in the protection state are not released or recycled. Do not hold locks that are required by the other party while waiting for IPI.

<a id="43-三種類の実行状態sbi認可復帰先"></a>

### 4.3 Three types of execution status, SBI approval, and destination

`LINUX`、`KEYSTONE(eid, thread)`、`OPTEE(domain, call)` Add a hart state to distinguish.
As the pod on OpenSBI can be left on Linux even while Enclave is running,
Do not determine the request for Linux starting point. Check the combination of the SM execution state and the connection.

The transitions allowed in the initial version are only Linux↔Keystone and Linux↔OP-TEE.
Request to call Keystone 's 's ''s ''/RUN/DESTROY' etc from OP-TEE, MPXY TEE request from Enclave,
Send, double-complete, and old return token from the malfunction of the llute.
In principle, the rejection will return an error and will not hang the entire hart in normal fraudulent requests.
The existing gate hang is a protective measure of unsupported configuration, not the normal error processing of the finished version.

`cpu_is_enclave_context()==false` does not mean Linux.
[SM SBI](../../keystone/sm/src/sm-sbi-opensbi.c)Add permission host domain inspection to
Adding authorizations for MPXY channel for OP-TEE, execution status, and message type.
Copy/map/unmap via MP-based is also matched with the current zip code and owner.

Do not own the same Linux frame for domain CSR and SM thread storage.
Linux context is per execution hart, Enclave is per EID/thread, OP-TEE is static/hart and
OP-TEE Internal thread contract management. Linux scheduler task state storage and
M-mode world context saves.
`a0/a1`、`mepc` Keystone status, positive `skip_regs_update` ABI is a
Make PC addition and static frame selection only one time on each route.

<a id="44-rpc割込みタイマー"></a>

### 4.4 RPC, interrupt, timer

OP-TEE is RPC to Linux with TA load and file access, and TA is later.
The Linux return on the way is also possible even with the Sync TA call, so the final completion and RPC wait are separate.
If another process/separate thread calls Enclave while waiting for RPC, do not override the original TA-called context.
The initial version can be serialized with M-mode state machine, but it can be used to process RPC on Linux.
Do not hold basin locks. Avoid circulating waiting with resources supplicant is waiting for.

Save and restore the following with both Keystone and OP-TEE enter/exit, RPC, timer interrupt, and crash.

- satp with s-mode CSR.
- Linux Sstc `stimecmp`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`menvcfg.STCE` SBI timer
- Keystone’s interruption and OP-TEE’s timer request. Arbitrate the M_TIMER deadline at the shortest time if necessary.

Current[k3_keystone_timer.c](../../opensbi/platform/generic/spacemit/k3_keystone_timer.c):
It is possible to save between Linux/Enclave, but it is not supported by the implementation of the timer for the third person.
[Sstc Co-design](keystone-sstc-coexistence.md)keep the competition in full disable.

You don’t need to install VIRQ/SYSTEM_IRQ/Yield/WorldGuard in the initial version.
The external IRQ notification and return route required by the OP-TEE configuration to be adopted are mandatory,
Fixed the series and dependencies at the time of asynchronous notifications and the registration of a dedicated device.
Keystone does not flush the existing processing of IRQ to Linux unconditionally.

<a id="45-fpvectorとその他のcpu状態"></a>

### 4.5 FP/Vector and other CPU status

Connect the helper common to both switch routes, assuming that the usual RSC-V Linux and libraries use FP.
All FP registers and FCSR, Vector registers, vl/vtype/vstart/v-s, FS/VS are eligible.
Initializes the initial state and deletes the storage area when it is destroyed. Only Dirty bit set by unreliable S-mode
Do not omit the storage on the basis. Move to the hart with VLEN and radar differently will be refused until the response is disabled.

Not only does it hide in DT, but also can be prohibited by execution or permission.
Not supported. You can add FP/Vector helper to OpenSBI, and it is not effective for your own SM switch.
We also stock out the status and access rights of PMU/debug/other active expansions, and prevent leakage and destruction.

<a id="46-mpxy共有メモリーの境界と寿命"></a>

### 4.6 MPXY/Shared Memory Boundaries and Lifetime

Add or audit the following inspection and life management while using existing MPXY state by radar/hart.
This is a confirmation item to enable the same residence, not a new problem.

- COMMUNICATE/COMPLETE, minimum and maximum length, word alignment, subtraction/overflow, response capacity.
- domain, OP-TEE initialization completed, attributable to enter vector and executable range.
- The shared memory range, the registration generation, the reference during use, and the permissions at copy.
- Unduplication and non-duplication of UTM, EPM, backing, and TEE SHM. Rejected RPC/COMPLETE references after release.
- Reconfiguration of call/thread identifier, CPU movement, and per-hart channel when CPU offline is used for RPC co-coordination.

[Known KSB-045](keystone-bug-report.md#ksb-045-mpxy共有メモリーのサイズ丸めがpage数になる), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
MPXY round is fixed first. The maximum length of the current dispatcher is PAGE_SIZE, so only this known problem is
This is not the direct cause of the inability. Pass the boundary test before extending to multiple pages.

<a id="47-bootdtlinux配布物"></a>

### 4.7 boot・DT・Linux・Distribution

The OP-TEE body must be added to the current configuration of this repository.
The initial plan is used by fixing the OP-TEE/boot series that matches the existing K3 MPXY ABI.
The transition to RISE new TEE/REQFWD series is a separate process, and Linux, OP-TEE and DT are available simultaneously.

The following are the things that you add:

- Non-duplicate inspection with OP-TEE payload load destination, entry, FW/SM/Linux/Image/initrd.
- OP-TEE private pool, TEE shared pool, MMIO, trusted/untrusted domain, MPXY channel DT description.
- Create and transfer the information you want to pass to OpenSBI and the reservation area to Linux/mailbox/TEE node.
- OP-TEE initialization → enter registration → probe order from Linux, secondary hart initialization, invalidation at failure.
- align the TEE/OPTEE, RSC-V MPXY/mailbox related config and Keystone driver of Linux with the same Image.
- libteec, tee-supplicant, TA, TA development kit, test app and service launch.
- build/install/run scripts do-it-profile, fixed manifest, executable hash.

QEMU[Existing Jupiter2 Model](../../qemu/hw/riscv/jupiter2.c)check the boot/FDT generation path,
Add payload and static DT generation if needed.`--bios`/`--kernel` Only the specification
OP-TEE is not assumed to be loaded or initialized. The OP-TEE method is to decide whether U-Boot is required in QEMU.
RECRUIT[Existing OP-TEE Introduction Materials](optee-milk-v-jupiter2.md)FSBL/SPL/U-Boot
Check the matching. This design review does not make flash or eFuse changes.

<a id="5-セキュリティ基盤の扱い"></a>

## 5. Security Platform

CPU PMP and DMA isota. Defining DMA to both OP-TEE private and EPM
Check the actual machine settings such as IOPMP/IOMMU and device ownership and permission MMIO separately.
WorldGuard does not estimate the K3 public information. The success of partial QEMU models is recognized as a proof of real DMA protection.

Minimizes the function call and the product’s Secure Boot, HUK, TA signature, secure storage,
Keystone attestation/sealing guarantees are also divided. The existing QEMU development key/provider is not promoted to the product key in the same room.
OP-TEE: No need to share the Keystone key and use separate design for shared use.

<a id="6-実装順序と変更先"></a>

## 6. Implement order and destination

| TEAM | Units and Major Changes | Next |
| --- | --- | --- |
| C0: Standard fixed | Fixed the results of existing Keystone suite and OP-TEE alone. Determine known KSB-042/043/044 and MPXY related | Disclose known FAIL and scope of execution and solve the problem of lifecycle/rollback |
| C1: Common policy | `sbi_hart.c`、boot slot/evidence、`sm/src/pmp.c`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , | Checking the three-state policy, slot capacity, full hart, duplicate, failure rollback with real-firmware |
| C2:switch and authorization | `sbi_domain_context.c`、`enclave.c`、`sm-sbi-opensbi.c`、OPTEED、thread/context、timer | GPR/CSR/FP/V storage, call-up inspection, RPC co-ordination, and return to the game. |
| C3:Boot | OP-TEE fixed source, DT, QEMU boot/FDT, build/install/rootfs/run scripts | Initialize both services on one firmware/Linux. Invalid payload/config fails safely |
| C4: Same process semantics | `samples/` S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-`verifications/` Real guest testing | Enclave and TA sessions are held simultaneously, and RPC, resume and release are successfully completed. |
| C5: Parallel and actual machine | Multi-hart, migration/hotp, IRQ notification, DMA/IOPMP, real machine boot | Check the separating of concurrent load, failure injection, and surface, and declaration the corresponding range |

C1/C2 is interdependent, so we review the initial design together and the implementation commit is small.
If C2 FP/Vector is later applied, it is assumed that the C4 target value can be restricted.
OP-TEE TA is not disabled for static gate or existing PMP audit.

The OpenSBI domain of the large Keystone will be a future plan, but dynamic EPM, measurement, OCALL, and SBI ABI are
The redesign range is wide. This first choice is to connect to the common policy manager by holding the original SM.
The plan to fix OP-TEE to the dedicated hart requires memory protection and call forwarding from Linux.
It is not a solution that can omit the design of PMP conflict.

<a id="7-受入試験"></a>

## 7. Acceptance Test

The test is through real Linux guest → real driver → real OpenSBI/SM → real Enclave/TA.
No host extraction of Mock SBI/PMP/CSR and product functions.
The following case is not included in existing suites, so new implementation is required.

| Test | RECRUIT |
| --- | --- |
| Same PID | Open/create both processes, and iterate Enclave→TA→Enclave with the same resource. Each result matches the expected value |
| Reverse direction・RPC | TA→Enclave→TA,TA-Road storage RPC,Enclave OCALL, return to correct session/thread |
| Fluorine Isolation | Linux→EPM/TEE private, Enclave→TEE private/other EPM, OP-TEE S-mode test payload→EPM. |
| Positive Contrast | UTM/TEE SHM/Regular permission RAM can be accessed as expected and can be distinguished from just all access failures |
| RAMME/MPXY | OP-TEE to host FID, Enclave to TEE communication, False COMPLETE, Duplicate completion, Invalid entry/length/PA without side effects |
| Boundary/Lifetime | shared pool boundary : GIB super PA, TOR, max EPM, slot depletion, duplicate, safe processing of free SHM/RPC |
| CPU status | All GPR/CSR/FP/V pattern and calculations are kept, and other context values are not visible in the first and recreated |
| timer/IRQ | All people progress after Sstc on/off, Linux sleep, Enclave interrupt, OP-TEE/RPC interrupt, and no pending notifications misdelivery |
| Abnormal/recovery | TA panic, process kill, session close, Enclave EXIT/DESTROY, supplicant stop to complete the resource and destination |
| Default | Injected the failure of PMP update, IPI sampling, and context, restored or fail-stop. Do not reuse unknown areas |
| hart | 2→16 hart performs TA and Enclave worker in a line. It maintains iso separation even during ATE/DESTROY. Migration/hotp sampling confirms the declaration range |
| RECRUIT | executing existing Keystone suite, robustness, and OP-TEE xtest. Individual recording of failure/skip/not supported |
| RECRUIT | Separate validation of boot route, PMP implementation, DMA, IRQ, and key providers. |

First, narrow down the operation by 1 hart and semantic call, then expand to 2/16 hart.
However, 1 hart success does not guarantee the protection of 16 hart configurations. The limitation of TA/Enclave simultaneous call is
Force the M-mode inspection instead of the app’s practice.

commit, config/DTB, OP-TEE/TA/libteec version, toolchain, staticfact hash, QEMU command, in each run
Save Groonga/VLEN, guest kernel, PID, test ID, expected, actual, and exit status.
Link inspection and compile of documents are not included with the integrated PASS.

<a id="8-今回の判定"></a>

## 8. This is the judgement

In the scope of this review, the necessary thing is not the new OP-TEE dispatcher, but the existing dispatcher.
Keystone SM is a common isolation management that connects safely. It does not complete with the modification of OpenSBI,
Includes SM, boot/DT, Linux configuration driver connection, OP-TEE payload, rootfs, and same process testing.
The patch only removes the existing gates does not meet the requirements.

All implementation and acceptance tests of this document are not implemented. The result of the execution in the existing document is not recycled as a result.
If you do not reproduce or confirm a new problem, the known problem is[bug ledger](keystone-bug-report.md)See.

<a id="9-jupiter2実機の全域pmp枠の統合"></a>

## 9. Jupiter2 PMP Framework Integration for Real Machine

2026-11-26(JST). Integrated design of frame 14-15 based on actual results of KSB-092.
Keystone integrates two gamut rules for the end of the framework 15 and OP-TEE
Use for private memory protection. Use 16 common frames for real X100 and A100.
The following table is the goal, and the remaining area arrangement required for the actual aircraft is not confirmed.
[Analysis of real machine log of KSB-092](keystone-bug-report.md#ksb-092-実機の同居ram起動でopensbiのドメイン初期化が停止する)

<a id="91-枠の所有と実効権限"></a>

### 9.1 Ownership and validity of the frame

| RECRUIT | Use | Linux/U-Boot | Enclave E | OP-TEE |
| --- | --- | --- | --- | --- |
| 0–11 | OpenSBI. Sharing memory required by OP-TEE with existing protection | Host Rules | Existing Enclave Rules | OP-TEE Rules |
| 12–13 | Keystone SM. Secures one frame for EPM and UTM | You can use existing EPMs. UTM follows the host rules | Allow EPM/UTM and enable EPM in other Enclave | EPM : Don't set permissions for Enclave to UTM |
| 14 | OpenSBI. OP-TEE | Default | Default | RWX required for core startup and execution |
| 15 | OpenSBI. Total area, NAPOT, L=0 | RWX | Default | Default |

In the old arrangement, the address that does not match the individual rules matches the frame 14 with the host and Enclave,
When OP-TEE is executed to define the frame 14, the frame 15 is matched. In the above table,
You can check the same S/U authority as the whole rule in each state.
PMP evaluates from small numbers, so the Core area of the frame 14 `0x171000000` from 16 MiB
In contrast, the precedent rule will check that the Core protection is not hidden.
EPM, UTM, Backing and OP-TEE
Reject before executing '' '', and align DTB' and OpenSBI' tests for Linux to the same extent.
Keep the condition that ESOS locks and RPMI accesses and eFuse enabled.

EPM and UTM are minimally configured when one frame can be expressed. TOR and additional backing areas are
The required request can be checked for existing capacity inspection and error processing according to the required number of frames.
The validity authority including priority is also confirmed even when the PMP readback is started.

<a id="92-opensbiとop-tee-coreを同じ枠に置く案"></a>

### 9.2 Proposal of OpenSBI and OP-TEE Core to the same frame

FIT Integration `tee.bin` is already stored as a firmware image.
When running, the M-mode OpenSBI itself is rejected from S/U-mode and the S-mode OP-TEE Core is
RWX is used in its own area. For this reason, if you always handle both in the same PMP rule,
You can not meet the permissions required for OP-TEE or the isolate of OpenSBI.

Current OpenSBI Range `0x100000000–0x1000fffff` and Core Range
`0x171000000–0x171fffffff` The minimum NAPOT range to cover `0x100000000–0x17fffffff`
2 GiB. This range is the entrance of U-Boot. `0x102000000` ESOS
OP-TEE shared memory is included. If you set a common rejection, it also affects host-side startup and shared access.

To set a common deny to host and Enclave in reposition, deny OpenSBI during OP-TEE execution
OP-TEE link load reservation range,
The ESOS is assumed to confirm the validity and number of frames in each state.
In this design, Core is handled as a separate range of frame 14.
[FIT Configuration Settings](../../scripts/build-jupiter2-ram-boot-image.py) · [DTB generation for real machine](../../scripts/prepare-jupiter2-optee-opensbi-dtb.py)

<a id="93-切替と起動時の検査"></a>

### 9.3 Inspection at switch and start

1. OpenSBI determines the address range and ownership of the frame 14 and 15.
   Consolidate to OpenSBI and connect to the same processing from the RUN, RESUME and return route of Keystone.
   SM's K3 configuration removes the reservation of separate whole area, and the EPM/UTM a localizer
   Check that the OpenSBI framework 14 and 15 are not assigned.
2. Read the transition rules in M-mode, with the target hart specified interrupt and MP value.
   After the inspection is completed, the frame is 15 times.
   Unauthorized transferring the original, and set individual permissions for the transition destination.
   If you register a host, check that the host is rejected and the existing EPM denyed,
   Finally, return the frame 15 to RWX. Keep the frame 15 times in Enclave and OP-TEE.
3. Check the address, mode, R/W/X, lock, and then Sync the transition destination
   Switch the execution context. If the configuration and inspection fails, restore the valid transition.
   hart stops returning to S/U-mode.
4. Perform the same condition inspection even in cold boot, HSM start and return, and OP-TEE pre-start.
   The whole hart Sync of EPM creation and release remains in the existing route, and the change of the execution state is done by the target hart.

The point seen in the implementation is fixed frame plan and read back, Keystone OS control, OP-TEE
Domain Switching
[FRAME RUCTURE](../../opensbi/include/sbi/k3_keystone_boot_slots.h) · [PMP Switching and Inspection](../../opensbi/lib/sbi/sbi_hart.c) · [Keystone OS Control](../../keystone/sm/src/sm.c) · [Switching Enclave](../../keystone/sm/src/enclave.c)

<a id="94-枠数の判定と受入条件"></a>

### 9.4 Determination of the number of frames and acceptance conditions

The current log is equivalent to 17 frames, and the host is used to duplicate FDT and PMU APs.
15 normal areas are required even if we assume that we have organized them.
The maximum limit is 13 (16 - 1 - EPM / UTM 2), including Core, so it is not enough.
The integration of Core placement and all-round rules to the frame 14 counts as the same effect.
PMU AP organizes the register protection in existing M-mode.

| RECRUIT | RECRUIT |
| --- | --- |
| Capacity and priority | Check the validity and number of frames in all status and fit into 16 common frames. Check the A100 additional frames to be disabled |
| QEMU | Reload PMP with actual OpenSBI and SM to check host, Enclave, OP-TEE, return, and restore when anomalies are occurring. Normally, Linux access, Core and other Enclave isoquiation, protection when securing EPM while running another hart, and deniation of capacity |
| Jupiter2 | Check the PMP settings for both clusters with USB RAM. OP-TEE Core and U-Boot are reached, and the sample of Keystone and OP-TEE is executed on Linux while running the same |

This section is designed to eliminate the shortage of remaining frames, change code, and QEMU and actual machine testing are not carried out.

<a id="10-secure-aiaをまとめる実機用16枠案"></a>

## 10. 16 slashes for real machines that summarize Secure AIA

Based on the 19 domains of hosts in UART, the actual KSB-092 aircraft, the following five are reduced from the current 21 frame.
The Fiction Section is a comparison of the number of frames for eFuse, which is currently FIT DTB.
The RTC, TE200, PRNG, and IOPMP are stored in the FIT Core.

| RECRUIT | RECRUIT |
| --- | ---: |
| M-mode IMSIC, AP, CLINT, and CLINT are summarized in one of Secure AIA. | 2 |
| Comprehensive OpenSBI and Keystone Comprehensive Rules in Frame 15 | 1 |
| Copy FDT to OP-TEE's private area at startup and handle it with Core's PMP frame | 1 |
| Use existing PMU AP protection framework to intermediate the necessary register operation with M-mode | 1 |

SpacemiT `0xf1000000–0xf7ffffff` 'Secure AIA' window.
The DTB of the seller U-Boot DTB and Keystone FIT alone describes three devices to the top 16 MiB of the window.
RECRUIT LINK `iomem.txt`、`dmesg.txt` Linux interrupt device
IMSIC `0xe0400000`、APLIC `0xe0804000`、SSWI `0xe081c000` is located outside of the integration candidate.
The integration frame does not lock with the same normal PMP as the current, and disables access from all state S/U-mode.
M-mode can access the conventional IMSIC, AP, and CLINT. Integrations allow for access to three areas in the top 16 MiB.
S/U is denied. Check the actual machine interrupt and timer operation with the start test.
[SpacemiT K3 address map](https://github.com/spacemit-com/docs-chip/blob/main/en/key_stone/k3/k3_docs/k3_usermanual/06_address_map.md#61-main-cpu-domain-address-mapping) · [Linux Start Log](../../hardware/jupiter2/captures/20261108-075700/dmesg.txt) · [Configurable src-v psm](https://docs.riscv.org/reference/isa/priv/machine.html#physical-memory-protection)

<a id="101-efuse向けの領域での枠数"></a>

### Number of frames in the domain for sampling eFuse

The following is a design proposal of fixed frame 0–12, Keystone frame 13–14, and all frame 15. The rejection and permission in the table indicate S/U authority.

| RECRUIT | RECRUIT | Address/Size | Permissions and Priority |
| --- | --- | --- | --- |
| 0 | RPMI doorbell | `0xcac90000`、4 KiB | denial. Use M-mode |
| 1 | RPMI Shared CUES | `0x100800000`、16 KiB | Reject. Evaluate ahead of the frame 6 and maintain M-mode queue access |
| 2 | Secure AIA | `0xf1000000`、16 MiB | denial. Use M-mode |
| 3 | OpenSBI Keystone SM | `0x100000000`、1 MiB | Rejected. M-mode firmware |
| 4 | ESOS RCPU0 Code Data | `0x100200000`、2 MiB | denial, lock. Force M-mode |
| 5 | ESOS RCPU0 Heap | `0x100400000`、2 MiB | denial, lock. Force M-mode |
| 6 | ESOS RCPU1 | `0x100800000`、4 MiB | Denied, locked. Prioritize the queue of the precedent 1 |
| 7 | DTB for ESOS | `0x100d00000`、1 MiB | denial, lock. Force M-mode |
| 8 | PMU AP | `0xd4282000`、4 KiB | Direct access is available. Allow register operation is M-mode |
| 9 | GEU | `0xf0702000`、4 KiB | OP-TEE is RW. You can access Linux/Enclave directly |
| 10 | PMU MAIN | `0xd4050000`、16 KiB | Direct access is available. Allow register operation is M-mode |
| 11 | OP-TEE Core | `0x171000000`、16 MiB | OP-TEE is RWX. Linux and Enclave are rejected. |
| 12 | OP-TEE shared memory | `0x172000000`、16 MiB | Linux/OP-TEE is RW, not run. Enclave is rejected. |
| 13 | Keystone EPM | Determined at ' '' '' | Allows Enclave running. Deny from Linux, OP-TEE and other Enclave |
| 14 | Keystone UTM | Determined at ' '' '' | Allows Enclave running. When returning to host, follow the ending rules and OP-TEE rejects |
| 15 | All | All physical addresses | Linux/U-Boot is RWX. OP-TEE/Enclave is rejected. |

Based on the board UART, the NAPOT boundary of the fixed area and 4 KiB grain size were matched. The weight of the fixed area is not increased.
RPMI shared queue and ESOS RCPU1 are used to make queues first. EPM and UTM assume that each one request can be expressed.
Re-enables existing duplicate inspections and full hart protection at runtime. Frames in TOR and additional paging areas
The required request includes a capacity error. SHM and UTM have separate frameworks.
[Range inspection at existing sate](../../keystone/sm/src/enclave.c#L461)

<a id="102-起動時fdtとクロックefuseアクセス"></a>

### 10.2 FDT and clock eFuse access when starting

OP-TEE is used for external DTB when startup. `fdt_open_into()` call OP-TEE nodes and
Write memory reservations. FIT for the attached residence permits reading of OP-TEE.
In this case, OpenSBI inspects the DTB delivered and overlaps with the running data and the measurement boot log.
Copy the buffer you booked in Core and copy it to OP-TEE `next-arg1` Pass to. With buffer capacity
OP-TEE `CFG_DTB_MAX_SIZE` and matching the linker arrangement.Core initialization and
Defend the buffer from the TA memory allocation.
Attached FIT DTB is 59,450 bytes, default capacity of the adopted K3 `0x11000` . . .
Check the start-up test to keep the nodes and reservations by OP-TEE.
U-Boot receives the original DTB, and Linux starts with the generated DTB.
[KSB-093](keystone-bug-report.md#ksb-093-実機同居用のop-tee起動dtbが読み取り専用) · [Reservation of measurement log](../../opensbi/include/sbi/k3_measured_boot.h)

The K3 version OP-TEE, which enabled eFuse, uses the clock reset of PMU AP and PMU MAIN in addition to the GEU.
PMU AP has a CPU startup and return register, which is protected by existing M-mode brokerage.
PMU MAIN is a system controller for Linux DTBs that are already collected,
Linux required clocks also use OP-TEE `MPMU_ACGR` Operate a separate bit of the
M-mode brokerage limits the operations and bits that allow each domain and register, and resets the clock
The eFuse and TE200 are used to set the same clock, so the setting is owned by M-mode.
Keeps the eFuse value for Linux's clock operation. Only the registered item can be checked for Linux's temperature compensation and SoC identification.
[K3 Version OP-TEE Clock Control](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/k3_ccu.c#L63) · [PMU AP](../../opensbi/platform/generic/spacemit/spacemit_k3.c#L325) · [Linux Clock Settings](../../linux-k3/drivers/clk/spacemit/ccu-k3.c#L265) · [Linux eFuse Cell](../../linux-k3/arch/riscv/boot/dts/spacemit/k3.dtsi#L2676)

RCPU0 PMP protection to 8 MiB `0x100600000` ESOS shared buffer.
Core `0x101000000` 16 MiB is also overlapped into the reserved area for the display of the collected Linux DTB.
[ESOS shared buffer](../../linux-k3/arch/riscv/boot/dts/spacemit/k3.dtsi#L158) · [Reservation area for display](../../linux-k3/arch/riscv/boot/dts/spacemit/k3.dtsi#L262)

If you want to reduce the scope of Secure AIA, you can use AP-Series and CLINT. `0xf1800000–0xf181ffff` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
128 Put the frame into KiB and leave it to IMSIC. In this case, it becomes 17 frames, and the PMP frame of SHM and UTM is
The design is added according to the hart's execution state. The physical buffer of SHM and UTM is ensured individually.

<a id="103-実機のop-tee既定機能を維持する割り当て"></a>

### 10.3 Assignment to maintain the OP-TEE default function of the actual machine

Attachment `keystone-optee-geu-20261126-184408` FIT（SHA-256
`b3731e1de5e5d7c767b792369cdc66085017292d5ce7845e00335139a9cc1d64`).
The included Core includes eFuse, RTC, TE200, PRNG, and IOPMP drivers, which match the default value of the adopted version K3.
In the configuration that enabled these, deny the Secure AIA and the protected perience device in the Linux side and switch to OP-TEE
hart uses the same PMP index for the permission of the MMIO. Control of eFuse, TE200, PRNG and IOPMP is
OP-TEE
[Build conditions of real machine Core](jupiter2-build-install-test.md#12-op-tee入り構成の共通準備) · [K3 default](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/conf.mk) · [IOPMP Initialization](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/k3_iopmp.c#L16)

| RECRUIT | Linux/U-Boot | OP-TEE | Keystone Enclave |
| --- | --- | --- | --- |
| 0 | RPMI doorbell `0xcac90000` YAMAHA KiB | GEU・PRNG `0xf0702000` RW,8 KiB | singer |
| 1 | RPMI Shared CUES `0x100800000`, 16 KiB | Same as left | Same as left |
| 2 | I²C3 `0xf0614000` YAMAHA KiB RW | TE200 `0xf0718000` RW, 16 KiB | Default |
| 3 | OpenSBI・SM `0x100000000`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , | SEC_CIU `0xf0580000` YAMAHA KiB RW | OpenSBI・SM |
| 4–7 | Locks to 4 areas of ESOS | Same as left | Same as left |
| 8 | PMU AP `0xd4282000` YAMAHA KiB | RTC `0xf0615000` YAMAHA KiB RW | PMU AP |
| 9 | Secure AIA and perience devices `0xf0000000`, 32 MiB | IOPMP `0xf0800000` 512 kiB | 同RANGE32 MiB |
| 10 | PMU MAIN `0xd4050000`, 16 KiB | IOPMP `0xf0880000`,64 RW KiB | PMU MAIN |
| 11 | Core/Private DTB `0x171000000`, 16 MiB | RWX | Attachment |
| 12 | SHM `0x172000000` RW, 16 MiB | Same as left | Attachment |
| 13 | EPM Technology | EPM Technology | RWX your own EPM |
| 14 | DCIU `0xd8440000`, 64 KiB | Default | RW Your UTM |
| 15 | RWX | RECRUIT | RECRUIT |

Rejecting and permission of the table indicates S/U permission. `iomem.txt` , ,
I2C3 and eFuse are used by Linux in the window.
I2C3 keeps the RW positioning the frame 2 before the frame 9. Clock for I2C3 in APBC2, Clock for OP-TEE RTC,
M-mode is the licensing operation of PMU AP, PMU MAIN, and DCIU. HSDMA control of DCIU is also necessary for IOPMP initialization.
Limit clock and reset operations with the caller and application, and keep the state of IOPMP.
[I/O Fields](../../hardware/jupiter2/captures/20261108-075700/iomem.txt#L116) · [Linux I2C3 Clock](../../linux-k3/drivers/clk/spacemit/ccu-k3.c#L1455) · [OP-TEE clock reset request](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/k3_ccu.c#L57)

Direct access from doorbell, Secure AIA, and OpenSBI, which are not used in OP-TEE, is blocked by the end of the operation.
The end is not locked and M-mode is maintained. The RTI queue is evaluated earlier than the ESOS lock in all conditions.
The physical range of Core and SHM is fixed. Keystone maintains the whole hart protection of EPM in common frame 13 and is running Enclave
UTM is used only for hart. It assumes that EPM and UTM are included in each NAPOT.
TESATE does not have a frame, but returns an existing capacity error.

Fixed area 4 KiB particle size, NAPOT boundary and duplicates statically matched. Linux with EPM 16 frames, OP-TEE and Enclave are
Use each 15 frames. Use the frame 0–15 in both clusters and disable the additional frame 16–31 in A100.
In the implementation, the fixed frame inspection that requires the same address with the current host and OP-TEE is changed to the inspection of the table by state.
The address by state is first explained in the B-definition to the K3 code of OpenSBI.
[Conditions to change to decision and A](jupiter2-coexistence-16-pmp-plan.md#状態別pmpアドレスの定義先)

OpenSBI and SM share the last frame 15 and switch the variable barrier of the target hart in closed state. Read back all frames and then
Move to new state and restore the state of verified when failure. Maintain locked ESOS frame and other hart PMP state.
[Current PMP inspection](../../opensbi/lib/sbi/sbi_hart.c#L619) · [Current Keystone Number](../../opensbi/include/sbi/k3_keystone_boot_slots.h#L12)

The actual aircraft layout of the table was statically aligned with DTB, real-machine log, and the number of frames, borders, and priority.
IOPMP configuration is independent of CPU PMP. `INT2` The policy has rules that make Core RW, so
Check the response with the actual DMA requester and the effective authority to Core. Protecting Keystone dynamic EPM with existing IOPMP settings
Check the bounds, set necessary protection, then determine the isolation of both TEEs.
[IOPMP `INT2` Configure](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/k3_iopmp_policy.c#L453)

After implementation, the PMP readback and startup FDT on both clusters, I2C clock and eFuse on Linux,
Check the activation and return of ESOS/RPMI, the effective authority of IOPMP, and the concurrent execution of fTPM and Keystone using eFuse.
The above-mentioned Pico-ITX configuration was implemented in the K3 code of OpenSBI. In K3 QEMU, GEU and DCIU and UTM are shared.
I read back the address and authority of the framework 14 and confirmed the return to Linux. I conducted a collation of FIT generation and input for Pico-ITX.
Added a clock reset and eFuse brokerage to OpenSBI and confirmed the return of the same or alone in QEMU.
Next, the FIT version of the modified version starts the actual machine with USB RAM, and confirms the operation of the mediation and the effectiveness of the IOPMP.
[Pico-ITX fixed frame definition](../../opensbi/lib/sbi/k3_pico_itx_pmp.h) ·
[Pico-ITX MMIO Permit](../../opensbi/platform/generic/spacemit/k3_pico_itx_mmio.c) ·
[Order and acceptance conditions of implementation](jupiter2-coexistence-16-pmp-plan.md)

Related materials:

- [OpenSBI Changes for OP-TEE](optee-opensbi-keystone-merge-plan.md)
- [Jupiter2 OP-TEE introduced](optee-milk-v-jupiter2.md)
- [K3 Keystone Transplantation Plan](keystone-porting-plan.md)
- [PMP/TOR](keystone-tor-pmp.md)
- [Sstc Coexistence](keystone-sstc-coexistence.md)
- [Anomaly/parallel test plan](keystone-abnormal-concurrency-verification-plan.md)
- [How to verify real guest](keystone-verification-methods.md)
