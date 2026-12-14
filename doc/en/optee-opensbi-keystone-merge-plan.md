**English** | [日本語](../ja/optee-opensbi-keystone-merge-plan.md)

<a id="risc-v-op-teeのopensbi変更とk3-keystoneへの取り込み計画"></a>

# OpenSBI Changes in the OP-TEE and Import Plans to K3 Keystone

Date of investigation: 2026-11-11 (JST). This document is a plan for source research, implementation and testing.
This change is only document, and does not implement OpenSBI/SM functional merge, build, QEMU, and actual machine testing.

The requirements for the same Linux process calls Enclave and TA,
[Keystone・OP-TEE](keystone-optee-coexistence-design.md)P5 added and accept conditions were embodyed.

<a id="1-結論"></a>

## 1. RECRUIT

**There is a change to OpenSBI for the OP-TEE. Some of the changes have already been added to this repository.
Keystone can be changed to backport of function, but it is not recommended to merge OP-TEE branch.**

- SpacemiT K3 SDK MPXY OP-TEE dispatcher, MPXY status per sampling, and sampling APIs have already been imported.
  You don’t need to add dispatcher again.
- MPXY size round fix `d32afa86c` Include (not validated). The following candidates are FP/Vector state storage and restoration parts of OpenSBI upstream.
  FP/Vector must be connected to Keystone’s proprietary context switch.
- RISE VIRQ/SYSTEM_IRQ/Yield, HWISO/WorldGuard, OP-TEE for RISE TEE/REQFWD
  have another purpose. Instead of the keystone normal enclave execution requirements, it is determined by separating the need and dependencies.
- **The current Keystone and OP-TEE are not supported.**
  `CONFIG_K3_KEYSTONE_SM` to stop OpenSBI domain switch for PMP ownership.
  This limitation is not a simple conflict resolution, but it is redesigned in isolation.

The "intakeable" here is the judgment of the implementation policy, and does not mean the patch application success or the operation confirmed.
Distinguished the story of rewriting the OP-TEE body and reusing the common functions of OpenSBI supporting OP-TEE.

<a id="2-調査対象と再現点"></a>

## 2. Target and Reproduction Point

In addition to the updated branch name, fix the commit you have obtained.

| RECRUIT | ref / commit | RECRUIT |
| --- | --- | --- |
| RECRUIT | `main` / `8ce25d283e19c02cdf2e08727460473b8408882a` | Keystone Transplant |
| SpacemiT OpenSBI | `k3-br-v1.0.y` / `ad6091fd16c4d4a445168f6a479e1b8aadb4931c` | Comparison of K3 SDK version OP-TEE |
| OpenSBI | `master` / `ed70256dd22c09962d146e433834239825ef0616` | Check merged common functions and revisions |
| RISE OpenSBI | `dev-optee-mpxy-v9` / `a1cdb6f4c7f511e3d0d41fc89495aefbd559e0b7` | New TEE/REQFWD dispatcher series |
| RISE OpenSBI | `rp016_m4` / `cfd13a06b1bba51a1e120c89e389b48a7daaa092` | HWISO |
| RISE OpenSBI | `rp016_m5` / `f2b8264d71d98fbf64f4bc423de07bab5ee34739` | WorldGuard |
| RISE OpenSBI | `rp016_m6_v2` / `d881e53c0c1dbe8a6a52fe0f3db804477b6c81a7` | Supports initial FP/Vector series |
| RISE OpenSBI | `rp022-m1` / `3762b42346d0804721766c1c2a1a3bac2bc788c9` | SYSTEM_IRQ / Yield / VIRQ |
| RISE OpenSBI | `rp022-m8-pmp-data-perms` / `e7eb5436b70de3693147200a41da56830b0bbc2c` | DT description of OP-TEE core area |

Repositivity `opensbi/include/sbi/sbi_version.h` . . .
However, it is not "upstream v1.6" because it contains the change of the bender and Keystone.
Since the Git history has a separate repository OpenSBI expression, the RISE branch is
directly to root `git merge` How to do is not suitable.`opensbi/` Selective backport to the subordinates.

<a id="3-op-tee向けには何が変更されているか"></a>

## 3. What is the influence of OP-TEE?

<a id="31-k3-sdk系列mpxy経由のop-tee-dispatcher既存"></a>

### 3.1 K3 SDK series: OP-TEE dispatcher via MPXY (existing)

[SDK Fixed Source](https://github.com/spacemit-com/opensbi/tree/ad6091fd16c4d4a445168f6a479e1b8aadb4931c), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
This repository was compared. The following dispatcher is `cmp` I confirmed the content match.

- [fdt_mpxy_opteed.c](../../opensbi/lib/utils/mpxy/fdt_mpxy_opteed.c)：
  `riscv,sbi-mpxy-opteed` Detects the DT. Handles the TEE message COMMUNICATE/COMPLETE,
  Transfer and execute the shared memory between trusted/untrusted domains.
- [sbi_domain_mpxy_state.c](../../opensbi/lib/sbi/sbi_domain_mpxy_state.c):MPXY status per sampling/hart.
- [sbi_domain_context.c](../../opensbi/lib/sbi/sbi_domain_context.c):GPR, S-mode CSR, slicing frame and slicing assignments.
- [k3_defconfig](../../opensbi/platform/generic/configs/k3_defconfig), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  [Keystone Configuration](../../opensbi/platform/generic/configs/k3_keystone_audit_defconfig):
  `CONFIG_FDT_MPXY_OPTEED=y` . .

If you have no DT support node, Groonga, payload, or Linux support, even if config is enabled
OP-TEE service is not guaranteed. Existing K3 deployment procedure is
[Jupiter2 OP-TEE](optee-milk-v-jupiter2.md)See.

<a id="32-riseの新dispatcher系列rpmi-tee--request-forward"></a>

### 3.2 RISE new dispatcher series: RTI TEE / Request Forward

[Attachment](https://gitlab.com/riseproject/riscv-optee/opensbi/-/tree/a1cdb6f4c7f511e3d0d41fc89495aefbd559e0b7), ,
Separates the TEE service, REQFWD, general-purpose dispatcher layer, and OP-TEE-specific layer.
COMMIT `065e429`（RPMI TEE）、`47efc0f`（REQFWD）、
`794ed9d`（OP-TEE dispatcher）、`1ef1a0c`（domain handling）。
`lib/utils/tee/optee_dispatcher.c`、`tee_dispatcher.c`、
`lib/utils/mpxy/fdt_mpxy_rpmi_tee.c`、`fdt_mpxy_rpmi_reqfwd.c`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`docs/optee_dispatcher_support.md` I checked it.

This is the old version of the K3 SDK. `fdt_mpxy_opteed.c` It is different from the change only to add.
Linux/U-Boot/OP-TEE and DT communication contracts must be updated.
I can not use Linux/S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-

<a id="33-rise-rp016割込み隔離fpvector"></a>

### 3.3 RISE RP016: INTERCEPTION, Isolation, FP/Vector

| RECRUIT | Actual Changes and Meaning |
| --- | --- |
| M2 wired IRQ/APLIC | abstract IRQ's claim/complete/mask/unmask and handle AP-related interrupts in M-mode. It is not considered to be the same function only with existing AP-related drivers in K3. |
| M3 VIRQ | Changed the process by interrupt routing notifications and courier per domain. A separate route from the interruption by Keystone M_TIMER. |
| M4 HWISO | The framework to connect the iso isolation mechanism other than PMP to the domain init/enter/exit/cleanup. |
| M5 WorldGuard | WorldGuard checker DT/MMIO setting and WID state setting when the game is switched. The base of K3 has the same hardware is explained. |
| M6 FP/Vector | FP register/FCSR and Vector register are saved and restored when domain is switched. Common parts exist in the upstream and become reusable candidates for Keystone. |

I checked the commit of upstream about M6:

- [21461156](https://github.com/riscv-software-src/opensbi/commit/21461156da2be4633f53a60a77fe70da1a517db4):Vector storage and restoration.
- [718e1d19](https://github.com/riscv-software-src/opensbi/commit/718e1d194f5a41c657dfe094392abdeb02356680):FP storage and restoration.
- [22d7e99e](https://github.com/riscv-software-src/opensbi/commit/22d7e99ed2f9c66012a05a82318785d80dd451a0): Connection to the auto switch.
- [7774b82e](https://github.com/riscv-software-src/opensbi/commit/7774b82e4aaa6fa98d1430b02d614eadd339a8a2):Follow FP state enable.

RP016 topic branch is not used only, but it is used as a source for upstream including subsequent modifications.
However, even if you insert the connection commit to the game switch, it will not be applied to the keystone switch.
Also, the vector context structure investigated `vcsr`、`vstart`、`vregs[]` , but
`vl`、`vtype` There is no field for the use. We define the specifications of all the conditions required by Keystone first,
Check the necessary information for additional storage including these. Do not prove complete isolate the upstream code.

<a id="34-rise-rp022system_irq--yieldとcore領域権限"></a>

### 3.4 RISE RP022: SESTEM_IRQ / Yield and core area authority

[YAMAHA022-m1 Fixed Source](https://gitlab.com/riseproject/riscv-optee/opensbi/-/tree/3762b42346d0804721766c1c2a1a3bac2bc788c9), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`2058dc9` RPMI SYSTEM_IRQ,`e35ade1` Yield ECALL,`d3af875` VIRQ
`f797082` adds the value context switch for courier.
Yield `0x0800594c` / FID `0` SYSIRQ b:
Keystone EID instead of simple replacement to Keystone’s STOP FID 3004 `0x08424b45`. . . .

Project[Publication](https://riscv-optee-docs-c9fea0.gitlab.io/rp022/project_status/)...
This series is submitted. This is confirmed to the upstream checkout `sbi_virq.c` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
Not as a feature of upstream merged.

RP022 M8 Fixed branch tip `e7eb543` Changes in DT descriptions that separate text/rodata/data of OP-TEE core.
This is a combination of OP-TEE body, DT, and build configuration, and is not a patch to automatically improve Keystone’s dynamic EPM privileges.

<a id="4-keystone側との競合と採否"></a>

## 4. Competing with Keystone

| RECRUIT | RECRUIT | Reasons and Retention Agreements |
| --- | --- | --- |
| OPTEED | No re-loading required | The dispatcher body matches the SDK. Use with Keystone profile is subject to unlimited limitations. |
| MPXY size round fix | Backported | `d32afa86c`.Refer to KSB-045 and T-MPXY for real guest verification. |
| FP/Vector Low-Layer Helper | Conditional | Connect to your own SWITCH with Groonga/toolchain dependencies and subsequent modifications. |
| OpenSBI domain FP/Vector connection | Not recrient | Keystone’s RUN/RESUME/STOP/EXIT won’t pass through the switch. |
| VIRQ/SYSTEM_IRQ/Yield | Other Processes in the Future | executing the requirements to deliver external IRQ to enclave/separate distributors. This does not replace the current timer. |
| HWISO | Future Design Candidates | Apter and failure contracts are required to unify PMP ownership. |
| WorldGuard backend | Not available at this time | WorldGuard checker/WID support for K3 is not confirmed. It is not identical to IOPMP. |
| RECRUIT | OP-TEE update and combination | Determination of communication ABI, CV, DT and all components is required. |
| OP-TEE core RX/R/RW split | Reference of design | Keystone measurement, EPM layout, TOR slot consumption and runtime writing conditions are designed separately. |

<a id="41-pmpdomain切替最も大きい障害"></a>

### 4.1 PMP/Switch: The Largest Obstient

Repositivity `switch_to_next_domain_context()` Keystone enabled
`sbi_hart_hang()` and also remove or reset PMP.
The purpose is to not shed Keystone’s SM/EPM protection with OpenSBI’s PMP reconstruction.
Overwrite this function with the RISE hash switch processing can result in loss of limitations.

If combined, the owner of all PMP slots, non-duplicate of dynamic EPM with the static OP-TEE area,
Common management of all hart applications, HSM admission, TLB Sync, isolating and collection during partial failure.
If the domain is unavailable or the context is unavailable, the domain is not restored.
The existing stop limits are maintained until the management method is verified by the actual guest.

<a id="42-keystoneの独自切替とfpvector"></a>

### 4.2 Keystone’s original switch and FP/Vector

[enclave.c](../../keystone/sm/src/enclave.c), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `context_switch_to_enclave/host()` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
[thread.c](../../keystone/sm/src/thread.c)、[thread.h](../../keystone/sm/src/thread.h). . .
There is a replacement of GPR/CSR, but the value of the switch on the K3 platform is empty, and there is no FP/Vector storage area on the thread structure.
Existing[Transplantation Plan](keystone-porting-plan.md)is also recorded as unfinished item.
Never claim that the leak or destruction of the guest has been reproduced this time.

If you add, host will own the state for each execution hart, and enclave will own the state for each EID/thread.
Please restore the host state when you move at another hart RESUME.
S-mode can change FS/VS, so it does not omit the saving by showing the Dirty of the opponent who is not trusted.
In the first enclave, do not see the value of another context, and delete the storage area with DESTROY and failure cleanup.

<a id="43-既存abitimer未解決障害"></a>

### 4.3 Existing ABI, timer, unresolved failure

- [sm-sbi-opensbi.c](../../keystone/sm/src/sm-sbi-opensbi.c), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  `skip_regs_update` Holds only one update of the positive Keystone status, mepc/a0/a1.
- [Sstc Coexistence](keystone-sstc-coexistence.md)stimecmp/STCE
  Hold M_TIMER for enclave. Do not return to the whole old Sstc.
- [KSB-042/043/044](keystone-bug-report.md)is not known.
  042 ending state, 043 competing time recovery, especially before extending the PMP/ CV/IRQ route
  044 fails cleanup contracts are eliminated and confirmed by real guests.
  No known FAIL is replaced with new patch PASS.

<a id="5-マージ計画"></a>

## 5. Merge Plan

2026-11-11 Supplementary: P1's common candidates were extended based on the comparison of OpenSBI.
[Difference between current and upstream radars and backport plans](opensbi-upstream-delta-2026-11-11.md), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
B0 to B5[All List](opensbi-upstream-backport-catalog.md)to be part of this plan.
111 commit is now backport target, 37 commit is registered as pre-function/description condition,
The number of entries is not the number of demonstrations of the commit.
In addition to MPXY round, check input range, PMU/DBTR/RPMI, HSM/MP, etc. in step.
PMP gate is maintained with the design premise of FP/V and radar combination.

This project is the final product. The following implementation will be done in the future.
Each stage is independent commit/review unit, and the previous stage passes are set to the following starting conditions:

| TEAM | Contact Us | RECRUIT |
| --- | --- | --- |
| P0:Fixed/Standard collection | Saves the hash of component SHA, toolchain, config, DTB, ELF/BIN/Image/rootfs. Pre-fix 042/043/044 with existing suites and robustness FAIL. | There is a standard log and a retest after modification, and the subject of unresolved FAIL is clearly stated. |
| P1: Small common fixes | `2de7dfb6813facba8e376897290bedb18ef38401` MPXY byte rounded `opensbi/lib/sbi/sbi_mpxy.c` Backport. Holds existing MP map/map/unmap changes. Updated KSB-045. | T-MPXY and existing Keystone suite success. Check both /Keystone config. |
| P2:FP supported | Extract static/toolchain detection dependencies of upstream helper and subsequent fixes, header, objects.mk, and Makefile. Add host-hart/enclave-thread storage area and all switch connections to SM. | T-FP, abnormal system, and existing suite success. No instruction is performed without F/D at run time. |
| P3:Vector support | Separation with P2. Implement VLENB detection, capacity/align/upper limit, all Vector CSR, different VLEN hart moving policy, initialization/ erasure. | T-V success. Unsupported refugees/i. VLEN will refuse to be safe and will not be false. |
| P4: External IRQ (After Determination of Condition) | System_IRQ→Yield→VIRQ→irqchip/FDT routing dependencies. If necessary, the AP-SR wired IRQ layer is introduced. | T-IRQ. Matches with mtvec/mideleg in Keystone and does not pass the gate. |
| P5: OP-TEE simultaneous operation (sold separately) | HWISO/PMP owner is integrated and new TEE/REQFWD is introduced as related Linux/U-Boot/OP-TEE/DT. | T-COEX, real-machine isolation test, and activation/recovery procedure are disabled until complete. |

Caluse upstream SHA, dependency SHA, local supported files, and conflict resolution reasons for each hiring patch.
`[TEST]`、`[TEMP]`, QEMU virt DT, semihosting disabled, etc., do not carry in bulk to product change.
The BSD license display and origin of the new C change follows the K&R agreement of root AGENTS.md.

<a id="51-パッチ作成手順"></a>

### 5.1 Patch creation procedure

1. Create a work branch from the main repository HEAD fixed with P0.
2. Each p-slicing is `git format-patch` extracted with `opensbi/` Contact Us
   If necessary `git apply --directory=opensbi --check` Checking the mechanical application status.
   Changes to the SM side are made to commit separately, and the principal implementation of the principal is not confusing.
3. PMP/ sampling gate,
   Compare HSM admission, MP-mapping, timer, and refugees return contracts.
4. Build and real guest testing to update the results and bug ledgers of the relevant stage.
5. Only the stages passed. FAIL reverts the commit of the corresponding stage and fixed
   Recheck using Image/rootfs that match firmware. Unprotected resources keep thequarantine.

<a id="6-テスト計画"></a>

## 6. Test Plan

**Linux guest → driver → real OpenSBI/SM → Eyrie/enclave**
No trial to extract simulated SBI/PMP/CSR and product functions to host.
The RISE SBIUNIT and QEMU virt/bare-metal trials are auxiliary evidence of the adopter and are not substitute for the K3 integrated PASS.

<a id="61-構成行列"></a>

### 6.1 Configuration matrix

| axis | Required |
| --- | --- |
| firmware | Pre-modification criteria, each stage alone, cumulative. Normally K3 and Keystone config. |
| timer | `--sstc on` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `--sstc off`.enclave check SM interruption even after timer cancellation. |
| hart | 1, 2, default 16. Parallel test is from 2 to 16. migration is from the same VLEN hart, which expresses the response. |
| EPM | free-memory 2 MiB / 256 MiB, TOR GIB Ultra RAM, FID 4000 backing / no. |
| ISA | Identify whether the F/D/V is present. Identify the QEMU specification by the actual instruction. |
| Vector | The refusal of the VLEN, VL/SEW/LMUL, vstart/v, and the different VLEN movements that can be expressed in QEMU. |
| provider | qemu-dev is also validated based on unavailable. The development key is not used for verification of the actual machine key. |

full suite runs at least on/off at 2/16 hart.
FP/Vector-specific tests are conducted in both the corresponding sampling configuration and the unsupported configuration.

<a id="62-試験項目と合格条件"></a>

### 6.2 Test items and conditions

| ID | Tests and stimulation | RECRUIT |
| --- | --- | --- |
| T-BASE | RECRUIT `run-all.sh`: Normal/Unfair SBI, 2/256 MiB,edgecall,RNG,crypto,3004,4000 | All suites are ending status and each case. Directly execute the EPM probe, and UTM/normal RAM is positive contrast. |
| T-ROB | `robustness` RESUME, ET/EXIT FID Parallel, TESATE/DESTROY Failure | 042/043/044. The resource ledger, ownership, reuse, and isolate are combined and FAIL is not hidden by skip. |
| T-MPXY | Register validation channel to the actual firmware and execute the maxlen=4096/4097/8192 bytes, duplicate ID, and shmem configuration and transfer | 4097→8192 bytes, 8192→8192 bytes. Advertised size, border, over-demand rejection is aligned and no recursive to normal channels. Only dedicated build for validation channels. |
| T-FP | Configure f0 to f31/FCSR pattern different from eapp by following the kernel FPU terms in Linux-side validation module. Run/STOP/RESUME/EXIT, timer/IPI interruption, initial/recreation | The scoring/extrasal scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring scoring s |
| T-V | Verify all of the above registers and vl/vtype/vstart/vr. Multi-SEW/LMUL, timer/OCALL, migration between corresponding hart | All status and calculation result are matched. Allocation/capacity detection failure is refused before entry. Unsupported sampling/non-VLEN does not cause fraudulent commands or destruction. |
| T-FAIL | FP/Vector area, PMP application, whole hart IPI mount, inject one-shot failure to real path of timer preparation | host frame/PC/status/timer. Don't enter in the initialization. If it is not restored, fail-stop, and unprotected pages will not be released. |
| T-ABI | All FID, Invalid/Undefined FID, Positive status, Switch success/fail, a0/a1/mepc | PC adds only once. 2004 Undefined, 2006 expanded, 3004/3006, 4000 existing contracts maintained. |
| T-TIMER | Linux sleep/sup, enclave, OCALL, OCALL, OCALL, OCALL, OCALL, OCALL, OCALL, OCALL, OCALL, OCALL, OCALL, OCALL, OCALL, OCALL, OCALL, OCALL, OCALL, OCALL, OCALL, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , | Linux and enclave are progressing on Sstc on/off. There is no missing/infinite interrupt in stimecmp/STCE recovery, SM interruption, RESUME. |
| T-IRQ | irqchip to physical IRQ injection, claim/complete/yield, fraud/route, continuous IRQ when integrating P4 | No double-completed/disposal/errory delivery. If you are running on Linux, your existing IRQ and SM timer will continue, and you will stop it as unresponsive. |
| T-COEX | P5: OP-TEE xtest/Hello World and Keystone suite are simultaneously executed, and real access to the target area from both sides | Rejected with the correct access exception, maintaining PMP ownership and re-running both TA/enclave. Separately confirm CPU isolation and DMA isolation. |
| T-SOAK | Concurrent worker and timer/IRQ/memory compression after determining case completion | Initial targets 10,000 lifecycle and 1 hour in each Sstc configuration. Explain the abnormal termination, leakage, resource increase, andquarantine reasons. |
| T-PERF | OCALL reciprocating, timer interruption, SM heap consumption before/after correction | Report median/p95/max and VLEN/report. Performance standards are agreed with P0 and do not measure numbers and make PASS. |

FP/Vector test pattern setting and reading are not left to save the ABI of compiler, and check with dedicated asm.
However, the actual processing of CSR/resister is not replaced. For details of fault injection
[Anomaly/Competitive Test Plan](keystone-abnormal-concurrency-verification-plan.md)Contact Us

<a id="63-既存のbuildguest実行手順"></a>

### 6.3 Existing build and guest execution procedure

The following is for future merge verification. This survey does not have been executed.
Run from the root repository on the host with dependency, complete response kernel output, and SDK.

```bash
make opensbi
bash scripts/build-install-keystone.sh --only sdk
make -C verifications guest
make -C verifications kernel-modules KERNEL_OUT="$PWD/.build-k3/linux"
```

Configure[build/install](make-build-install.md)Follow the instructions to verify the stopped guest.
Check the firmware/Image/rootfs that you actually loaded for each startup.

```bash
bash scripts/run-k3.sh --prefix "$PWD/install/keystone" --image keystone --smp 2 --sstc on
# guest停止後、別runとして --sstc off、--smp 16 を検証する
```

QEMU guest root shell:

```bash
mount-hostshare
cd /mnt/host/verifications
bash run-all.sh
```

`--data-only` is not used to pass the final of iso separation.
[RECRUIT](../../verifications/robustness/README.md)Also, execute the procedure separately.
FP/Vector/MPXY case is added in the future, and it does not claim that it is included in existing run-all.

<a id="64-保存する証拠と最終判定"></a>

### 6.4 Proof and Final Decision to Save

SHA, config/DTB, toolchain, all static fact hash,
Defining QEMU command, guest uname, Groonga/VLEN, test ID, expected, actual metering, and exit status.
The failure log is saved and the standard run of the same condition that can be compared before and after. The private key is not recorded.

Manage build results, real guest results and actual machine results in separate columns.
All stages of this event **Not Available**.Confirm link source comparisons not specified as the Integrated Test PASS.
K3 real machine implements PMP, Sstc, hart topology, DMA/IOPMP, IRQ controller, key provider,
Recheck the boot image and recovery path. Don’t replace WorldGuard QEMU’s success with K3 DMA protection success.

<a id="7-参考資料"></a>

## 7. RECRUIT

- [RISE OpenSBI Git repository](https://gitlab.com/riseproject/riscv-optee/opensbi)
- [RP016 build](https://riscv-optee-docs-c9fea0.gitlab.io/rp016/build/)
- [RP016 M2](https://riscv-optee-docs-c9fea0.gitlab.io/rp016/milestone2/)、[M3](https://riscv-optee-docs-c9fea0.gitlab.io/rp016/milestone3/)、[M4](https://riscv-optee-docs-c9fea0.gitlab.io/rp016/milestone4/)、[M5](https://riscv-optee-docs-c9fea0.gitlab.io/rp016/milestone5/)、[M6](https://riscv-optee-docs-c9fea0.gitlab.io/rp016/milestone6/)
- [RP022 M1](https://riscv-optee-docs-c9fea0.gitlab.io/rp022/milestone1/)
- [Upstream MPXY Round Fix](https://github.com/riscv-software-src/opensbi/commit/2de7dfb6813facba8e376897290bedb18ef38401)
- [Transplantation plan for this repository](keystone-porting-plan.md)、[cumulative change](keystone-cumulative-changes.md)、[bug ledger](keystone-bug-report.md)
