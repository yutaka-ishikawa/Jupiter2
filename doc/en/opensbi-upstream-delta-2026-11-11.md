**English** | [日本語](../ja/opensbi-upstream-delta-2026-11-11.md)

<a id="現行k3keystone-opensbiと上流最新版の差分バックポート計画"></a>

# Current K3/Keystone OpenSBI and Upstream Orientation Differences and Backport Plan

Date of investigation: 2026-11-11 (JST). Comparison is based on source and Git history.
This time, we have updated the document and plan, and we have not modified, built, and actual QEMU/actual machine.

<a id="1-結論と差分の規模"></a>

## 1. Concluding and Difference Scale

Current**SpacemiT K3 derivative version based on OpenSBI v1.6 + Keystone original change**。
Latest releases from the upstream **v1.9**, the latest development version is **127 commit** Include
If you count the number of unapproved items by the version name, it duplicates until the revision that S-series already imported.

| RECRUIT | Result | s |
| --- | --- | --- |
| Upstream v1.6→v1.7 | 126 commit | Increase in history |
| v1.7→v1.8 | 115 commit | s |
| v1.8→v1.9 | 133 commit | .v1.6→v1.9 374 commit |
| v1.9→Latest master | 127 commit | Comparison including changes after release |
| v1.6→master | **501 commit** | All the inventory range of this survey |
| CURRENT OPENSBI/→v1.9 | **357 files、+15,761 / -10,519 lines** | The tree difference when replaced with the upstream. With rename detection |
| current opensbi/→Latest master | **390 files、+20,155 / -11,784 lines** | Same. You can delete your own features, not the amount of unapplyed p-series. |
| p.id matching with SDK history | 18 commit | The current version of the CV is not only 18. |

172 commit, which is classified as correction and defense enhancement among the scoring cases, is handled as follows:
The number of commits, not the meaning that 172 current bugs and vulnerabilities have been discovered.

| RECRUIT | Number of cases | Planned Handling |
| --- | --- | --- |
| Backport target | **111** | RECRUITMENT AND IMPLEMENT FOR CURRENT CHOICES. WORKING FOR RESTORATIONS/DEPENDANCES |
| Conditional Backport | **37** | Contains when using targeted functions or pre-functions. Includes unwanted modifications to current |
| RECRUIT | **5** | Double-applying |
| K3 Not Available | **19** | For other SoCs. Don’t import K3 |

158 functions and base changes, including 19 non-malfunction/dependencies that have been divided into 2 types of functions and specifications, and 19 items that have been unrelated after initial extraction
**Total: 190**, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,[commit inventory CSV](../opensbi-upstream-commit-inventory.csv)I recorded.
172 individual SHAs, first-come-first-served and unreserved[Backport All Book](opensbi-upstream-backport-catalog.md)..
This is a stocking of migration decisions, and is not an audit to guarantee the absence of all defects.

<a id="2-固定した比較元比較方法"></a>

## 2. Fixed source/comparation method

| RECRUIT | SHA |
| --- | --- |
| RECRUIT | `main` / `779fb85a764e678a3c9bbbac1450e4c434cb319d` |
| Part that actually compared | commit `opensbi/`. Not a survey that collected BIN of the machine during operation |
| SpacemiT | `k3-br-v1.0.y` / `ad6091fd16c4d4a445168f6a479e1b8aadb4931c` |
| Upstream v1.6 | `bd613dd92113f683052acfb23d9dc8ba60029e0a` |
| Latest Version v1.9 | `cbf9f6734dd85a982c63e3cb5db7ffe09da839ca`(Published on 2026-01) |
| Latest | `ed70256dd22c09962d146e433834239825ef0616`（2026-11-10 commit） |

The upper and S-fluence merge-base was v1.6. The current version header is 1.6, but the
The SDK includes MPXY new specification, OP-TEE dispatcher, RPMI/K3 unique driver, etc.
The current and S-tree difference is 35 files, and the direction is "current -> S-" +62/-2,012 lines.
This includes the removal of Keystone’s protection processing, timer/HSM changes.

Comparative steps are all commit subjects, body, and change paths, upstream `Fixes:` stable patch-id, with SDK
The current code was determined. The application confirmation of the original p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-
There is an example that the same defect remains in another path even if the context is not matched, so the application failure is not based on the "not applicable".
Example:`3baca100` The corrected destination is the upstream header, but the same calculation is `sbi_domain.c:is_region_subset()` ..
The application confirmation field of CSV is the result of the original p-per-one, not compile/guest PASS.

Reproducion command (preparation of upstream repo and book repo for separate checkout):

```bash
# upstream checkout内
git rev-list --count v1.6..v1.9
git rev-list --count v1.9..ed70256dd22c09962d146e433834239825ef0616
git log --reverse --format='%H %s' v1.6..ed70256dd22c09962d146e433834239825ef0616
# SDK履歴の同一patchはSHAの一致ではなく git patch-id --stable でも照合する
```

tree difference is the book repo `779fb85a:opensbi` tree and upstream tree in the same object search range
`git diff --shortstat` value. Includes metadata, docs, build, and platform additions/deletes.
Do not directly convert the number of lines to the risk of changing or backport man-hours.

<a id="3-機能面の違い"></a>

## 3. Differences in function surfaces

| RECRUIT | Current K3/Keystone | What is the upstream v1.9 and master? | RECRUIT |
| --- | --- | --- | --- |
| SBI/MPXY | MPXY new specification and static separate state, K3-specific RPI, and former OPTEED already have | mailbox attribute/notification, additional service, channel owner/nifier, etc. | Check the response with the existing one and precedes the common fix. |
| hart/sampling base | v1.6 API and proprietary PMP management. Keystone enabled when the game is switched off | hart protection abstraction, PMP/ePMP backend separation, initialization order, notifier, fixed region sequence | not bunch update. Design Keystone ownership adapter |
| PMP | K3 original slot assignment, full hart Sync, TOR readback,quarantine | Supports common encoding/CSR access helper, FW slot protection, protection reconfigure/ID | Candidates. Cannot include the slot release of the upstream |
| FP/Vector context | Keystone is not completed with GPR/CSR related products | v1.9 eager FP/V storage and restoration between radars | Continued P2/P3 for the previous plan. Connection to SM original switch is required. |
| trap/ISA | Preflight and old sampling implementation for K3 | Double-CTR, Zaamo-Free AMO, Smoothmi/RNMI, hart-exclusive Expected Bullet | Isolation of function addition and modification of existing radar. Evaluation of different types of hart |
| IRQ | Existing APs/IMSIC/Ps、Keystone mtvec/mideleg | New framework integration of wired/MSI handler registration, line sensing, affinity/reservation, and IMSIC | Determining the need to introduce stages. Not to RISE VIRQ itself |
| timer | Unique Linux Sstc and SM M_TIMER coexist | timer state and event list/callback | Do not replace existing coexistence. In the case of induction, the subsequent modification of event list is required. |
| PMU | PMU/SSE, K3-specific access limits | Improvement of normal system, error code, counter management, various boundary correction | Prioritize bug fixes. Recursive tests for Linux perf and SM boundary |
| firmware/build | Original SM object/linker/mtvec alignment inspection | Stack protector, Zkr guard, UBSan, TSA, firmware header, build detection improvement | Check linker/boot argument compatibility. Zkr guard is not SM RNG |
| driver/platform | Unique processing of bender K3, WTM/PMU/idle/suspend etc. | K1, K3, Andes, SiFive, MIPS, etc. | Even if the upstream K3 is supported, it is not considered a replacement for all the functions of the vendor K3 |
| OP-TEE/Keystone | With old OPTEED, Keystone EID/FID, HSM admission, etc. | There are many upstream FP/Vs, but there is no keystone integration or RISE topic in this time. | In exchange to upstream BIN, current function can not be maintained |

commit `809df05c`/`42139bb9`(protection abstraction/API change),
`21461156`/`718e1d19`/`22d7e99e`（FP/V）、`00fec20b`（RNMI）、
`b7fa8a24`（timer events）、`1854901a`/`f83d6a73`（firmware header）、
`cca12105`(K3 platform). You can track individual SHA and path with CSV.

The upper K3 addition is not the same file name and configuration as the bender implementation.
Bender clock/power management, RPMI/WTM, protection area, boot arguments and Keystone link
Make the difference review conditions that you don’t lose.

<a id="4-バグ修正現行へ優先するもの"></a>

## 4. Bug fix: priority to current

The following "remaining" means that the unmodified condition on the source was confirmed.
It does not mean that the actual machine reproduces the use, destruction, and leakage.
The fire conditions differ depending on the setting, setting, setting, DT, and communication partner.

| RECRUIT | Upstream SHA | Current status and required response | Booklet/Test |
| --- | --- | --- | --- |
| P0 | MPXY byte rounded `2de7dfb6`, attribute range overflow `2afa7775` | u32 endpoint calculation remains. | KSB-045/046、BP01 |
| P0 | PMU index overflow `0dfe6be0`、class mismatch `9f37e25f` | `cbase + fls(mask)` のoverflowを受け付けていません。Added a upper/class inspection to the SKIP_MATCH | KSB-047、BP02 |
| P0 | PMU event info `f45b9433` | Before inspection `num_events * sizeof(...)`. Pre-multiplication inspection transplanted | KSB-048、BP02 |
| P0 | DBTR range overflow `a14e4d24` End-of-end fixes `ed70256d` | Adding comparison `>=` boundary remains. Two sets of elements are allowed to make legitimate demands for the final element | KSB-049、BP03 |
| P0 | RPMI queue size `95c79808`、index `9bc84122` | No pre-capacity inspection for header `queue_id == queue_count` Accept | KSB-050/051、BP04 |
| P0 | Groonga/SBI extension string boundary `d2166a9d`/`f95648d3` | Fixed capacity inspection of another function. The hash column is sbi_hart.c, and SBI column is sbi_ecall.c. The auxiliary test part is aligned with the current rule. | KSB-052、BP05/07 |
| P0 | PMU unallocated counter index inspection `ac16c6b6` | When FW counter search fails, write to the array before inspecting the negative index. Transplant to the current array ownership | KSB-056、BP02 |
| P0 | HSM start context `131bda94` | Before STOPPED is confirmed, write '''_addr/arg1/mode. Holds K3 admission/cancel processing. | KSB-053、BP06 |
| P1 | domain subset shift `3baca100` | RECRUIT `is_region_subset()`} else { `BIT(order)` は、order=XLEN | KSB-054、BP08 |
| P1 | MPRV cleanup `fbb5fe81`、hart CSR reset `009f77a9`、direct xtvec `6e0338f4` RECRUIT | expected Determines the initialization of sampling and hstatus/stateen. Also includes CSR detection and 64bit helper. | BP07 |
| P1 | PMU start/stop/read/error codes | Determination of a series of revisions such as return value ignorance, FW counter state, counter31 sign shift | BP02 |
| P1 | DBTR CSR read/tdata inspection | `6a1f53bc`、`3afe63d4`、`548518e6`、`27d95453`. Handling unmounted CSR/slot capability | BP03 |
| P1 | RPMI CPPC field order `33279821`、warm reboot `fde5dfe9` | Compatibility confirmation with server side is required. Only structure/number can be changed first | KSB-055、BP04 |
| P1 | FDT/regmap/serial | ranges conversion, disabled/non-contiguous hart, FDT space, AP, MSI/lock, Plug signed context, syscon stride, etc. | BP09・All book |
| P1/P2 | string/CSR macro/build/ABI | string copy uninitialized part, strchr(NUL), swap type, FW payload alignment, etc. | BP05/07/12 |

P0 is the priority of the adopter. It is not meant to omit dependency and guest verification to rush corrections.
How to restrict debug/PMU API from SM, please keep the existing K3 policy and check it.

<a id="41-既に取り込み済み重複させない5件"></a>

### 4.1 Already imported: 5 unduplications

| Upstream SHA | RECRUIT | K3 SDK SHA / Current Verification |
| --- | --- | --- |
| `30437eb2` | MPXY capability bit | `e522eba9` Same p-p-app-reverse application confirmation |
| `033e0e23` | DBTR shared memory layout | `5b966295`,union layout exists |
| `32402142` | DBTR UPDATE ABI | `a778a435`,trig_count argument exist |
| `9595829a` | domain | `d8ff6346`!size || max <= addr` also deny zero-size |
| `69a0f024` | PMU zero mask | `8bd2cbdf`,zero mask denial exists |

I confirmed that the patch-id match does not mean "currently enabled", and the subsequent local changes have not been canceled.

<a id="42-新機能と必ず組にする修正"></a>

### 4.2 Corrections to be paired with the helper

- FP helper:`718e1d19`} else { `7774b82e`(FS enable) is included.
- : 's 's 's 's 's ''`a8be5e94`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `663786ed`. . .
  **The latter mask overflow does not exist in the same form in the current old implementation**。
  current mask read `vlenb` Bytes is passed and the new implementation has no bit count error.
- timer event `b7fa8a24`} else { `5930665a`(restart list)
  `bcf587a9`(Deadline order insert) is included. The current SM timer does not confuse with these problems.
- IPI Inspection:`37eaca4a` RFENCE, including STOPPED hart, is recursive.
  `110f2851` Determines the affiliation and the interruptible state of the affiliation.
- PMU-bit `d97cfb33` When you insert `0ce50ae8` のunmap cleanup
  error-code `c5077d49`: `827f8bf2` Include STOP/SET recovery.
- HSM wait `d844dead`: `7dd09bfe`,hartid inspection `5e90e54a`:
  `9f64f061` necessary. Only the precedent p-sampling is used.
- RNMI, irqchip MSI, RPMI MM/lo, etc. are subject to conditional modification when the function is inserted.
  19 K1/MIPS/Andes/OpenPiton/ESWIN/JH7110 etc. are excluded from the backport for K3.

<a id="5-バックポート計画への追加"></a>

## 5. Adding to Backport Plan

Previous[OP-TEE/Keystone Plan](optee-opensbi-keystone-merge-plan.md)P1,
Expands MPXY rounded to common modifications as shown below. It is used in branch, apart from P2/P3 and OP-TEE combination design of FP/V.
111 candidates for all ledgers and 37 candidates for mandatory screening at the time of introduction of functions.

| RECRUIT | RECRUIT | RECRUIT |
| --- | --- | --- |
| B0: Standard fixed | Save all current staticfact/config/DTB/hash, usually K3/Keystone suite, robustness known FAIL | Identify the known FAIL such as new recursive and KSB-042/043/044 |
| B1:Input and capacity inspection | BP01/02/03/04/05. Overflow/range/string is divided into small commits and included with each subsequent modification | Denied input and boundary normal input, mapping restore, existing suite success |
| B2:hart/protection contract | BP06/07/08. Transplant HSM scratch, MP, CSR reset, and sampling calculations | admission and PMP ownership are maintained and the status of failure is matched |
| B3:driver/ABI matching | PMU/DBTR/SSE, FDT/AP, regmap/serial, RPMI protocol compatibility | Real guest test of corresponding driver. Items that need real sampling clearly indicate the actual machine pending |
| B4: build and feature dependencies | BP12, 37 conditional, FP/V/timer/IRQ/RNMI etc. | Pre-function + corrections are tested in a unit, and the unfunctioned object remains deferred |
| B5: cumulative verification and import | Sstc on/off, 2/16 hart, 2/256 MiB, provider each profile, st. | Update and import real guest log, differential review, bug ledger and adoption SHA |

`バックポート対象` is not the meaning of putting all in unconditional condition.
Check the predecessor API and subsequent modification of each p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p--p-p--p--p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-p-
Leave the reason and alternative defenses to all cases in case of unrecredited.
Do not introduce large framework only to apply functions that are not present.

<a id="保持するローカル契約"></a>

### Local Contracts to Retain

- OpenSBI domain gate. Normally, don't turn Keystone SM/EPM off in PMP reconfiguration.
  `ea459237`'disable' of the "remaining PMP" is not applied to K3 as it is.
- HSM begin/cancel/finish, all hart PMP generation/ sampling, and sampling.
- `sbi_hart_map_saddr()` Holds unmap/MP sampling cleanup that is paired with failure processing.
- `skip_regs_update` and the positive Keystone status, keep the number of times the mepc/a0/a1 update.
- Linux Sstc and SM M_TIMER coexist, maintain vector align, SM link/boot arguments.
- CPPC wire ABI checks the firmware server side. It does not assume upstream compatibility for reasons.

Disable upstream SHA, required dependencies, change path, conflict resolution, and corresponding test IDs for each adoption commit.
merge directory replacement is not done,`opensbi/` Transplants meaning to the sub-arrangement.
Revert the commit group and retest it with the matched firmware/Image/rootfs.

<a id="6-テスト計画"></a>

## 6. Test Plan

Use real Linux guest→driver/verification module→act OpenSBI/SM→Eyrie/enclave.
No additional Mock SBI/PMP/CSR or test to extract product functions to host.
If you need to check the firmware internal helper, use the dedicated validation build to call the processing. It does not leave it as a product API.

| ID | Test stimulation | RECRUIT |
| --- | --- | --- |
| T-MPXY | maxlen=4096/4097/8192, ending attribute/overflow/zero-count, unauthorised share address, init failure | correct bytes notification, non-reach, unreached driver, maintenance of normal transfer. Map/unmap matching after abnormality |
| T-PMU | ULONG_MAX near base/count,zero mask, reserved event bits,SKIP_MATCH HW/FW unmatched,counter31,FW read failure, iteration perf start/stop/sep | OOB/CSR : No CV/Uninitialized Return. Matches error/recovery contracts and Linux perf continues |
| T-DBTR | total_trigs=0/1/N, final element,exact-end,ULONG_MAX, unmounted tdata CSR, fraudulent slot/type | boundary permit, overflow, BAD_RANGE/INVALID_PARAM/NOT_ ED |
| T-RPMI | Small queue DT, queue_id=count, minimum valid queue, warm reboot, CPPC probe/read/write | Default or normal operation at startup. No div0. CPPC also matches the radar wire field |
| T-CORE | Real-firmware configuration, string termination/shock copy, scr-up upper limit | Real M-mode memory guard no destroy, NUL/return function correct, normal startup maintenance |
| T-HSM | STARTED/START_PENDING/STOPPED to start, concurrent start, failure retry, stop hart including RFENCE, warm boot | scr-free, cancel, deadlock/no leakage. Use only allowed stop |
| T-CSR | H/Smstateen, CSR probe failure, MP/Smstate fault, cross-type hart expected handler | MP/mtvec restore, low privilege state initialization is correct without unconditional operation of unmounted CSR |
| T-PMP | order=XLEN, include/covered region, PMP slot shortage, failure rollback, stc on/off | shift UB avoidance, SM/EPM protection retention, whole hart consistency. |
| T-FDT | disabled/non-contiguous hart, hierarchical ranges, tight FDT, AP, syscon stride, UART | FDT fixes successfully and the DT range is correct. Linux startup, IRQ, and reset are normal |
| T-SSE | Injustice event/Condition/Attribute,H or not,Interrupted injection | error, correct SPV/status. Distinguished the key to additional features |
| T-EMU | scalar/FP/V, misaligned load/store, mask, multiple VLEN, VS-mode | No normal command result and correct static redirect, M-mode stack. New Vector implementation + subsequent fix are verified by pair |
| T-BUILD | Clang/GCC, usually K3/Keystone, verbose/silent, payload/link/mtvec | Build and ELF check. No CSR/instruction required for feature invalidation configuration. |

Standard and cumulative verification `verifications/run-all.sh` and run the dedicated robustness in real guest.
Sstc on/off × 2/16 hart, 2/256 MiB EPM, 4000 backing/no, check unavailable/qemu-dev.
HSM and PMP hazard conditions are divided into dedicated guest and are not passed through the test by disabling existing fail-stop.
K3 RPMI/CPPC/suspend/IRQ is not substitute for QEMU.

host build procedure and executing steps in guest[Existing verification method](keystone-verification-methods.md)Follow us
SHA, full-fact hash, config/DTB, toolchain, QEMU command, uname/n,
Defining test ID, expected/actual measurement, and ending status, and not converting the function invalid, unenforced, and known FAIL to PASS.
New-specific cases are implemented in the future, and do not claim that current run-all covers all candidates.

<a id="7-今回の確認結果と資料"></a>

## 7. This confirmation result and materials

- Completed: Upstream/S-hermetic history, 2-3 classifications, tree differences, same p-hermation, priority code confirmation, document reference and consistency check.
- Not implemented: implementation of candidate p-sampling, build, QEMU, and actual machine testing. Application confirmation of original p-sampling is read-only `--check` . .
- bug registration[Keystone bug ledger](keystone-bug-report.md)KSB-045 or later.
  Distinguished malfunction and Keystone specific malfunction and compatibility limitations.

Primary Materials:

- [Latest release v1.9](https://github.com/riscv-software-src/opensbi/releases/tag/v1.9)、[v1.7](https://github.com/riscv-software-src/opensbi/releases/tag/v1.7)、[v1.8](https://github.com/riscv-software-src/opensbi/releases/tag/v1.8)
- [Stack master tree](https://github.com/riscv-software-src/opensbi/tree/ed70256dd22c09962d146e433834239825ef0616)
- [Fixed S](https://github.com/spacemit-com/opensbi/tree/ad6091fd16c4d4a445168f6a479e1b8aadb4931c)
- Primary materials for individual modifications[All List](opensbi-upstream-backport-catalog.md)'commit' link.
