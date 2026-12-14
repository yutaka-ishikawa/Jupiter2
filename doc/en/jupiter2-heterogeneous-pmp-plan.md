**English** | [日本語](../ja/jupiter2-heterogeneous-pmp-plan.md)

<a id="jupiter2のx100a100混在pmp構成への対応計画"></a>

# Jupiter2 X100/A100 Mixed PMP Configuration

This document reflects the confirmed plan and implementation status. On November 21, 2026, the candidate was implemented. The actual machine of the modified firmware is not executed.
Related Issues[KSB-071](keystone-bug-report.md#ksb-071-x100a100のpmp数混在を16個固定の移植処理が拒否)Manage as:

<a id="1-実機ログで確認できたこと"></a>

## 1. What I've seen in real-world log

UART records provided on November 21, 2026 `log.txt` includes multiple startups.
The following is an extract from the start of Linux and hello failures at the end.
Distinguished from the past PMP capacity shortage.

| Hart | CPU Type | Detection PMP number | This time |
| --- | --- | ---: | --- |
| 0〜7 | X100 | 16 | Configure root PMP and automate Hart's SM initialization |
| 8〜15 | A100 | 32 | PMP Settings `-2` Linux CPU startup failure |

CPU type[Real-time compatibility survey](../../hardware/jupiter2/jupiter2-hardware-compatibility.md)and provided by DT definition.
The PMP number is based on the Hart detection result of this OpenSBI.

```text
[K3-PMP] root-config PASS hart=7 root=13 Keystone-free=3
[SM/K3] SM initialized (see SM/CRYPTO capabilities; no hardware attestation or DMA proof; see SM/RNG quality)
[K3-PMP] configure-start Hart=8 count=32 log2gran=12 addrbits=38
[K3-PMP] configure-return Hart=8 rc=-2
[    2.638707] CPU8: failed to come online
...
[    9.808982] CPU15: failed to come online
[    9.809968] smp: Brought up 1 node, 8 CPUs
```

`opensbi/lib/sbi/sbi_hart.c` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `k3_root_pmp_layout_build()` :
`count != K3_BOOT_PMP_COUNT` In case `SBI_ENOTSUPP` . . .
`K3_BOOT_PMP_COUNT` is 16 and explains the failure of this A100 directly.
This is not the standard OpenSBI detection process, but the deficiency of processing for Keystone added in this transplant.
The source environment has 16 CPU startup records, but it is different from the comparing tests of the same binary configuration.

hello will be sent to SBI function 2001, but `sm_is_ready()` to request STARTED of all 16 Hart.
`SM not initialized` is a common display for multiple reception conditions, and SM initialization itself is not limited to unrunning.
All Hart requirements are not changed even if you set CPU3 to taskset.

<a id="2-最初に実装する方針"></a>

## 2. First implementation policy

**Separate the number of PMPs and common entries used by Keystone.**
In the initial response, both X100/A100 and entry 0-15 are used as a common arrangement.
A100 16-31 does not assign to Keystone and checks and maintains the invalid state.
This is not an operation to change the number of PMPs of the hardware to 16.

| RECRUIT | Roles in common placement |
| --- | --- |
| 0〜11 | Current root domain protection rules |
| 12〜14 | Keystone Common 3 Entry |
| 15 | root domain wide area S/U permission rules |
| 16-31 (A100 only) | Unusual. Read all numbers and check A=OFF and L=0 |

This arrangement is when it can configure 12 regular rules from the current command line.
If the number of rules changes, the number of rules will be rejected by the capacity and order inspection as before, and the fixed table cannot be pushed.
There is also a lock to the previous PMPA logo by TOR,
It is not "I can ignore because it is low priority".

If you have an active rule or lock for the additional range, you can disable the boot in the initial response and specify the Hart, index, and reasons.
No undo or overwrite without the initial state. If you find additional rules that the seller needs,
Let’s look at this plan by looking at the owner and the need.

Since the same Keystone entry number can be Synced to all Hart, you can do so without installing any other Hart dynamic assignment.
The function to increase the number of simultaneous Enclave using the addition of A100 is not eligible for this modification.
No limits made by common 3 entries, no guarantees any memory placement or simultaneous execution of multiple Enclave.

<a id="3-修正箇所"></a>

## 3. Fixed location

| RECRUIT | Scheduled modifications |
| --- | --- |
| `opensbi/include/sbi/k3_keystone_boot_slots.h` | 16 common assignments and 16/32 implementations per Hart. Unidentified numbers are expressly rejected. |
| `opensbi/lib/sbi/sbi_hart.c` | Substitute 16 matching conditions for root construction. Pre-examinate and set up readback for all implementation entries and not to slice additional ranges |
| `opensbi/include/sbi/sbi_hart.h` | PMP snapshot is a new field. |
| `opensbi/include/sbi/k3_a1_csr_preflight.h` | Isolated 16 placement tests in common with 32 status tests. Isolated unusable additional range of fraud |
| `opensbi/include/sbi/k3_pmp_partition_evidence.h` | 16/32 Expressing mixed evidence. Both requests for common alignment matching and additional range validation |
| `keystone/sm/src/pmp.c`, `pmp.h` | 16 allocator and number of implementations are not mixed. The scope of SM writing is still only verified masks such as 12-14 |
| `keystone/sm/src/ipi.c` OpenSBI HSM | Audit and Determine where additional contracts are not lost in all routes of START, STOP, and resume and PMP |
| `keystone/sm/src/sm.c`, `sm-sbi-opensbi.c` | Added diagnosis to identify uninitialization, partition unprepared, Sync failure, Hart shortage, and non STARTED. |
| Building and verification | QEMU 16 fixed settings and actual machine mix settings are differentiated to prevent confusing compile conditions |

The PMP entry group expresses the type of 32 bit or higher, or clearly separates the common 16 bit mask and the evidence of the additional part.
`1U << 32` Check the undefined behavior, the upper bit loss in type conversion, the array upper limit, the CSR number and the sampling 64 pmpcfg placement.
, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`k3_e2_hart_quarantine.h` The 16-bit Hart set, such as 16 CPUs, does not extend the PMP number only for reasons.

<a id="4-保護上の成立条件"></a>

## 4. Protection Conditions

1. Check the number, particle size, address width, and Smepmp state of each Hart implementation.
2. Check the meaning, permission, and ownership of 0-15 common in all Hart by each Hart's readback.
3. A100 16-31 will be checked all the numbers before and after the initial setting.
4. GETATE is not accepted until all Hart's validation and HSM preparation is complete.
5. Enclave, IPI Update, STOP/START, keep consistency of protection with iso separation at failure.
6. Unmatched, readback failure, and Sync timeout stop processing and not handle successfully.

Even if A100 is STARTED, it is important that the difference between X100 has been eliminated.
If the difference between the expansion of the program and CSR becomes a problem with subsequent processing, it will be recorded separately.
Also, if Hart is non-STARTED on Linux idle/suspend, the reception and the Sync will be measured.
Only because all CPUs have started once, it does not omit validation of this state transition.

<a id="5-実装と検証の順序"></a>

## 5. Implementing and Validation Orders

<a id="段階1診断と契約の実装"></a>

### Stage 1: Diabetes and Contracts

Disable the above type, snapshot, root placement, and additional range inspections along KSB-Series1.
Failure diagnosis includes Hart ID, number of implementations, common number, and reason for rejection.
After implementation, create an image for RAM testing by specifying the difference and build result.

<a id="段階2ビルドとqemu回帰"></a>

### Stage 2: Build and QEMU recursion

```bash
make firmware
make -C verifications guest
make -C verifications kernel-modules
```

Run in the corresponding K3 QEMU guest.

```bash
bash verifications/run-all.sh
```

Make sure that the existing 16 PMP configuration does not have any protection, Sync, or rejection routes.
The same QEMU is used to verify the X100/A100 mix.
If the mixed environment cannot be reproduced, the actual machine test is required and the compilation succeed is not described as "guest PASS".
No additional tests that have been removed from the Mock or body function of SBI/PMP/CSR are added.
The test script to add is `scripts/tests/jupiter2-ram-boot/` Put the purpose, place, and validation limit in the comment.

<a id="段階3実機でram起動し16-cpuを確認"></a>

### Stage 3: Start RAM on actual machine and check 16 CPU

[RAM Startup Guide](jupiter2-ram-boot-guide.md)Follow the Editing Integration FIT to RAM.
NoR is rewritten for the modified version. It holds the original image and log.

After confirming the success and SM initialization of all Hart PMPs in UART, check it on Linux.

```bash
uname -r
lscpu
cat /sys/devices/system/cpu/possible
cat /sys/devices/system/cpu/present
cat /sys/devices/system/cpu/online
cat /sys/devices/system/cpu/offline
```

The expect value is `0-15`,offline is empty.
A100 does not start, additional PMP inspection fails, and if there is a synchronous error, it will not go to hello.

<a id="段階4helloとcpu種別ごとの確認"></a>

### Stage 4: Checking by hello and CPU type

```bash
sudo modprobe keystone_driver
ls -l /dev/keystone_enclave
sudo /opt/keystone/$(uname -r)/hello.ke
echo "hello終了コード=$?"
sudo /opt/keystone/$(uname -r)/hello-native.ke
echo "hello-native終了コード=$?"
```

Stop with the first failure and save UART and dmesg without running the following apps.
After both succeed, fix each X100 and A100 in order.

```bash
sudo taskset -c 3 /opt/keystone/$(uname -r)/hello.ke
echo "X100終了コード=$?"
sudo taskset -c 8 /opt/keystone/$(uname -r)/hello.ke
echo "A100終了コード=$?"
```

taskset is not a way to modify, but it is used for each CPU type of test after modification.
Success condition is 0 exit code, expected app result, PMP/readback/no Sync error.
Then check the failed route with hotp connection in the repeated ATE/RUN/DESTROY, CPU move, idle, and verification environment.
Normally, it is not proof of isolation, attestation, and DMA protection only by Hello success.

<a id="段階5結果記録と復帰"></a>

### Stage 5: Result Record and Return

Source commit, FSBL/FIT/kernel/DTB, SHA-256, Hart different implementations and verification results, UART, dmesg,
Save the end code of each app. No keys, seeds, etc. are included in the public log.
Stop testing when a problem occurs, and destroy the candidate on RAM by re-input, and return to the known normal startup configuration.
If you change the saved Linux startup file or startup settings, you can backup it.

<a id="6-今回の確認範囲"></a>

## 6. This confirmation range

When the book was created, the location of the refusal was confirmed directly by the UART record and the source.
The actual initial contents of the 32-side additional 16 entries are not collected and the invalid entry is not yet determined.
Fixed implementation and cross-build link for SM/OpenSBI. All 16 Hart launches are confirmed for QEMU dedicated S-mode guest. Linux/S-related integrated testing and fixes are not performed.
Add QEMU mixed profiles and lack of remaining[Difference between QEMU and actual machine testing](jupiter2-qemu-hardware-test-gaps.md)See


<a id="7-修正候補の実装結果"></a>

## 7. Result of the implementation of the candidate

- Separation of 16/32 implementations. The number of unknowns and the validity rules and locks of the additional range are rejected.
- Snapshot holds up to 32 pieces. The active/locked collection of evidence is 32-bit, and the masks owned are limited to 16 pieces.
- Before and after root setting, check the additional range before sending IPI before initializing, setting, and deleting local preflight, and SM PMP.
- warm start/resume receives the same additional range inspection as it passes through existing readback and permission routes.
  The stoppage of the HSM start is not loose.
- Shows the reason for SM reception failure. All 16 Hart STARTED conditions are maintained.
- Remove the QEMU16 de-de-de-de---de----de----de----de----de-----de------de-----de----de-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
- QEMU adds a mixed PMP profile of optional choice. It reproduces the number of PMPs 16/32 and the particle size 4096 bytes, but it is not reproduced the full specification of CPU and the actual machine.

Example of UART display that you expect on actual machine (if the number is the current root rule):

```text
[K3-PMP] root-config PASS hart=0 implemented=16 common=16 extra-off=0 root=13 Keystone-free=3
[K3-PMP] root-config PASS hart=8 implemented=32 common=16 extra-off=16 root=13 Keystone-free=3
```

If the condition of the additional range is different from the contract `extra rejected hart=... index=...` Stop
In that case, do not remove the number of limits or lock inspections.
If SM is refused `admission denied:` to collect specific reasons.

<a id="ビルド確認と未実施の試験"></a>

### Build confirmation and unimplemented testing

- The default mixed and diagnostic qemu16 SM successfully compile and relocatable link all 30 translation units for RSC-V.
- Link the mixed SM to OpenSBI,fw_dynamic.elf/bin generation and Enclave mtvec successfully inspected 4 bytes.
- `make -C verifications guest` stops because there is no necessary SDK libkeystone-eapp.a.
- `make -C verifications kernel-modules` stop because there is no module.
- Uploaded by guest, 16 CPUs, 2 hello, idle/hotp, and negative routes are not verified.

In actual machine, pass the raw bin of OpenSBI to the same reference RAM boot creation script as the previous one.
Use a new output directory that is distinguished from the original version of the vendor- .
[Build procedure for real machine](jupiter2-build-install-test.md#ram-boot-images), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,[RAM Startup Guide](jupiter2-ram-boot-guide.md)Follow us
Linux sampling is 0-15[hello test](jupiter2-keystone-app-test.md)Contact Us


<a id="qemu追加試験の実測結果"></a>

### QEMU Additional Test Results

The QEMU body was built and confirmed in the following two configurations.

| Test | uniform16 | mixed |
| --- | --- | --- |
| QMP to match the number and particle size of 16 CPUs after realize | PASS: 16 pcs., 16 bytes | PASS: 16 pieces / 32 pieces / 4 KiB |
| : OpenSBI+SM | 16 Success in Hart | 16 Hart successfully verified, additional 16 pieces OFF |
| Real SBI HSM S-mode | 16. Success in Hart | 16. Success in Hart |

The latter is a boot test run by a dedicated small S-mode guest, not run-all in Linux guest.
QEMU has 7 roots, 9 Keystone free, and 54 bits of PMPA.
13 roots, 3 free, and 38 bits of PMPA are not verified only by this test.

```bash
# 開発PC、publicルート。新しい出力先を指定する。
python3 scripts/tests/jupiter2-ram-boot/check_qemu_pmp_profile.py \
  --qemu install/keystone/bin/qemu-system-riscv64
python3 scripts/tests/jupiter2-ram-boot/run_pmp_hsm_smoke.py \
  --qemu install/keystone/bin/qemu-system-riscv64 \
  --firmware .build-k3/firmware/build-opensbi-k3-keystone/platform/generic/firmware/fw_dynamic.bin \
  --output work/ksb071-pmp-hsm-smoke
```

SM/OpenSBI test bin:SHA-256
`14d45be6777a63cc650571b3fb7d410c628fde297a28eed35266d6e62e983441`。
If the build conditions and tools differ in the same source, hash will change, so the user's results will be recorded separately.
43 host packing tests using existing real tools.
Enclave’s ''' '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '


<a id="8-その後の実linux-guestでのsample確認ksb-073"></a>

## 8. Sample confirmation on Linux guest (KSB-Series 3)

Fixed a bug in UTM host return that was not detectable only by launch confirmation, and with QEMU + real Linux + real driver,
Performed hello/hello-native provided by users. In total, 16 and 16/32 mixed configurations, 8 fixed Linux CPUs
I confirmed normal output, end 0, and DESTROY. The end 139 before the correction was reproduced in both configurations.
"Linux/S Program Unrunning" before this document is the record at the time of initial verification,
The current two test results[KSB-Series 3 comparison test and trail](jupiter2-utm-host-access-issue.md#6-実qemuでのsample回帰試験結果)See.
Negative testing of all verification suite, actual equipment equivalent root configuration, EPM access denied, hotp, etc.,
The two types of amended version of hello are still unconfirmed.
