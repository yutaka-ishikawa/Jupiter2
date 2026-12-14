**English** | [日本語](../ja/keystone-fid-4000-plan.md)

<a id="fid-4000call_plugin--multimem実装計画"></a>

# FID 4000 (CALL_PL

Created: 2026-11-09. Status: P0-P2 has been implemented, query and release. P3 (paging) and P4 (hash/crypto) are not integrated.
Implementing details and tests[Source Verification](../../verifications/sbi-4000/source-review.md)、
[Result](../../verifications/sbi-4000/results.md)See

<a id="目的と範囲"></a>

## Purpose and Scope

K3 Linux → Driver/S.A. → OpenSBI → Keystone SM → Eyrie
Enables the registration, inquiry, and release of additional memory areas safely.
FID is 40% decimal. A0= Keep ID, a1=call ID, a2/a3= Keep existing ABI arguments.
multimem ID=1, call ID=1, size, 2 query physical start address.
The output pointer is passed with a2. Success and failure are matched with the existing Keystone ABI.

Completed and completed PGING of FID 4000. 4000 is the entrance of the area inquiry,
It is not to perform swap, encryption, and dynamic EPM expansion in itself.
The first version of this plan is fixed at TESATE, and the area added/resize in RUN is not eligible.

<a id="実装前に調査した既存実装"></a>

## Existing implementations investigated before implementation

- `keystone/sm/src/sm-sbi-opensbi.c`: There is a dispatcher from 4000 to SM.
- `keystone/sm/src/sm-sbi.c`: Pass the current enclave ID to the left side.
- `keystone/sm/src/plugins/plugins.c`:multimem enabled compile-time.
- `keystone/sm/src/plugins/multimem.c`：`REGION_OTHER` Search for a size and physical address.
  The return value, the successful handling of unknown call ID, and the handling of output pointer are corrected when integrated.
- `keystone/sm/src/platform/sifive/fu540/fu540_internal.c`:scr, when you transfer EPM to scr,
  Original EPM `REGION_OTHER` to change the structure. However,`use_scratch`''' is 0,
  K3 is not a general-purpose registration route that can be used for normal sate.
- `keystone/runtime/call/sbi.c`、`mm/paging.c`、`mm/page_swap.c`：
  Reuse existing codes for query, mapping, and page recession.
  Check the actual area of the start position and size separately.

There is no implementation equivalent to the multimem registration and query of Keystone in the existing ecall group of OpenSBI.
`include/sbi/sbi_heap.h` heap is for M-mode internal and for Linux large capacity backing area
Not used as a stakeholder.`sbi_domain.h` OpenSBI domain
Do not alter the ownership and PMP switch for each enclave.
We reuse the existing OpenSBI ecall dispatch, lock, and hart/IPI mechanism prioritize
Keystone's existing PMP update routes are combined. No second IPI/PMP management system is created.

<a id="メモリとabiの設計方針"></a>

## Memory and ABI design policy

backing store is a non-reliable memory that host can reference and modify. It is separately secure from EPM,
It is not a domain that can store the secrets of plain text. Only hash does not provide confidentiality.
To revoke the secret data of the production, you need to verify the subsequent encryption, integrity, and replay measures.

Linux driver secures and retains the area, SM manages the registration range and enclave owned.
Do not register any physical address from the SDK user.
The first version is a physical continuous area, and check whether the existing CMA securing process can be re-usable.
The limit depends on the CMA capacity and fragmentation, and the success of any size is not guaranteed.

Design an extension with version/size in '' '' ATE' information, and make the combination of old SDK, old driver, and old SM.
I don't interpret it silently. I keep the unexpected behavior of the old ATE.
The required new FID/IOCTL number confirms the crash with the existing definition and confirms it.
Registration is completed before Run and is duplicated with size 0, addoverflow, unaligned, EPM/UTM/SM,
Defining duplicate assignments to another enclave. Can you handle as a non-reliable area similar to existing UTMs, or
Review and confirm PMP priority, TOR/NAPOT and all hart reflection.

The query only permits enclave running and refuses direct call from host.
Set the unknown value/call, unregistered, and invalid output pointer to an explicit error.
The output reuses the existing copy path with an inspection and limits it to the enclave area that can be output.
The domain is held beyond STOP/RESUME and the driver will release after DESTROY success.
rollback in reverse order when executing '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '
Clear the retention status and retry path. Prohibition of running release.

<a id="実装順序と完了条件"></a>

## Implementing Order and Completion Conditions

<a id="p0abiと保護条件を確定"></a>

### P0: ABI and protection conditions are confirmed

IOCTL, S, SM structure and return value, PMP/copy helper, Eyrie
Tracks the backing area boundaries. Creates a rollback table when transitioning or failure of the ABI table, ownership status.
When you confirm the above question `keystone-bug-report.md` Register
The completion condition must be determined before changing the code, the registration API, and the release responsibility.

<a id="p1sm-dispatcherと照会の整備"></a>

### P1: Maintenance of inquiry with SM dispatcher

Add an explicit multimem build profile. enclave context, static/call ID,
Check output range, unregistered. Pre-existing 1/2 query ABI maintains.
The complete condition is to be set to the error in the guest and the host will continue to work.

<a id="p2driversdkcreate登録解放"></a>

### P2: Driver, SDK, TESATE registration and release

Implement ensuring separate areas, executing ATE extensions, SM inspections, and ownership records.
Implement the process failure rollback, DESTROY, process failure termination, and double release prevention.
The completion condition can be queryed from enclave, and multiple enclave is not mixed,
Restore the number of drivers and CMA usage by repeating and destroying.

<a id="p3eyrieとの接続と基本paging"></a>

### P3: Connection with Eyrie and basic paging

First, verify the query with PAGING disabled. Then, enable PAGING only in dedicated profile,
evict/swap-in is returned by validation data. The rounded area, free space depletion,
Check the PMP permission, page table area, and metadata required amount.
The completion condition is the round-trip matching of data exceeding the available EPM and the explicit termination and collection at the time of depletion.
The encryption paging for the production is not completed at this stage.

### P4:PAGE_HASH・PAGE_CRYPTO

Re-examine the existing Merr/AES implementation and the encryption functions available in OpenSBI, avoiding duplicate implementations.
SBI 3001 random number failure, key generation and destruction, nonce/counter reuse, alteration and replay.
The completion conditions must be documented and demonstrated to be revoked or re-reuse.
Handled as a subsequent process corresponding to N3 and divided as the completion condition of FID 4000 alone.

<a id="実qemuでのverification"></a>

## Verification in QEMU

`verifications/sbi-4000/` enclave/runtime/host C-code, Makefile,
Configure the executable script, and set the README. The simulated SM test is not added.
OVERALL `make`,guest deliverables install,`run-all.sh` and QEMU auto-run.
PASS/FAIL displays FID 4000, CV/call, test name, and profile.

| Test | Check |
|---|---|
| plugin disabled, unknown ID, host direct call | Reject and host co-operation |
| Unregistered / Unauthorized output destination | No explicit error, write to outside EPM |
| Frequently asked questions | Matching with the registered size and PA, matching the area end |
| RECRUIT | Overflow, duplicate, unaligned, and owner differences |
| STOP/RESUME/timer | Keeping registered values and continuing to use both on and off |
| Multi-enclave・hart move | other enclave cannot use the value and memory |
| Failure, End, Repeat | 'DESTROY', 'DESTROY', 'DESTROY', 'DESTROY', 'DESTROY', 'DESTROY', 'DESTROY', 'DESTROY', 'DESTROY', 'DESTROY', 'DESTROY', 'DESTROY', ' |
| paging-specific profile | Despair and recovery of data exceeding EPM |
| hash/crypto | Reversal of alteration and replay, and ending safely when random numbers fail |

re-run all existing verifications. Commit, firmware/kernel/module/package
save hash, profile, and QEMU commands. Distinguished build success and guest PASS.
QEMU results are not verified to the PMP, CMA, and cache integrity of the Jupiter2 real machine.

<a id="完了の記録"></a>

## Recording of completion

After the guest test of inquiry and release with P0 to P2 is completed, the FID 4000/multimem registration is completed.
P3 and P4 are differently reflected. Each process implementation commit and test trail are written and
[Transplantation Plan](keystone-porting-plan.md)Add to: P0 to P2 implementation commit:[2f87a9d57](https://github.com/yutaka-ishikawa/public/commit/2f87a9d5736d7653c512e050e944f17b787098e5)。

<a id="p0p2で確定した仕様"></a>

## Specifications determined by P0 to P2

- The new K3 extension 's '' '' ''' is FID 2006, and the structure version=1. The old FID 2001 is not changed.
- Driver B: B: B: B: B: B: INIT IOCTL is 0x08. It returns the real length and PA. It does not add any PA specified API to the SDK.
- `REGION_BACKING` FU540 `REGION_OTHER` It is different from the rolling.
- Maintain 4000 existing virtual output pointer ABI and only apply static EPM format.
- The PMP of the host-visible backing is returned to OFF when the host is returned, and the DESTROY checks the cancellation of all the hart.
- K3 is enabled by default.`KEYSTONE_MULTIMEM=0` and also test the invalid profile with the different firmware output.

This complete does not mean page revocation, encryption, and actual operation to backing.
