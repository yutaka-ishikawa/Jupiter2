**English** | [日本語](../ja/jupiter2-pmp-granularity-issue.md)

<a id="jupiter2-ram起動rpmi領域とpmp粒度の不一致ksb-058"></a>

# Jupiter2 RAM start: FIXED PMP PARTICLE RANGE (KSB-05)

Registration date: 2026-11-21. Status: After passing the particle size inspection of KSB-058, confirm the capacity denied by actual machine. KSB-059/ / 061/ 062 candidates have been implemented and cross-builded. The actual machine launch after modification and the consistency of another Linux DT, and the simultaneous operation of Enclave is not verified.

<a id="1-確認できた到達点と停止箇所"></a>

## 1. Checked arrival points and stop locations

FSBL and OpenSBI+Keystone SM are transferred to RAM.
OpenSBI v1.6, SM/TIMER, and platform information of the actual machine were displayed on the board UART.
Thus, the development version is reached to initialization processing rather than hangs for the reason only USB loss after transfer.
The U-Boot migration, Linux startup, and Enclave run are not yet in this test.

```text
[SM/TIMER] host=sstc enclave=mtimer slice-us=10000
Platform Name               : spacemit k3 pico itx board
Firmware Base               : 0x100000000
Firmware Size               : 662 KB
Boot HART PMP Count         : 16
Boot HART PMP Granularity   : 12 bits
Domain0 Next Address        : 0x0000000102000000
Domain0 Next Mode           : S-mode
[K3-PMP] region base=0xcac90c00 order=8 flags=0x80000003 pmp=0x0
[K3-PMP] REJECT unrepresentable region base=0xcac90c00 order=8 gran=12
[K3-PMP] configure-return Hart=0 rc=-2
init_coldboot: PMP configure failed (error -2)
```

Next Mode indicates the transition schedule. It does not mean that you have moved to S-mode.
Firmware Size is also about this candidate build, and it is not a guarantee of another build.

<a id="2-問題の内容"></a>

## 2. Problem Content

| RECRUIT | What you can see from real-time surveys and logging |
| --- | --- |
| Registration | 0xcac90c00–0xcac90cff、256 bytes（order=8） |
| PMP | 16 entries, minimum particle size 4 KiB(gran=12) |
| Default | openbi/lib/sbi/sbi_hart.c k3_keystone_root_pmp_configure |
| RECRUIT | MMIO, M-mode, R/W, S/U are unauthorised. The permissions converted to legacy PMP are 0 |
| Causes of direct | The order of the registration area is smaller than the actual PMP particle size, so it is not possible to express the protection setting |
| Candidates of conforming in-containing pages | 0xcac90000–0xcac90fff : KiB. The adoption is determined after the surrounding authority investigation |

Handles M-mode access and S/U privileges of normal entry that are not locked in legacy PMP.
pmp=0 is not just a good idea to delete the area.
The MMIO is protected from S/U by applying the MMIO to the address S/U in the second step.

We do not use any methods to remove the K3 integration rejection inspection, throw away static entry, and round all static areas unconditionally.
If you want to spread the small area to 4 KiB, you need not to deprive other S/U permissions or other areas of the same page.

<a id="3-調査と修正の手順"></a>

## 3. Survey and modification procedures

1. Fixed a bug in this record and co-signal. Identify actual aircraft evidence and estimate.
2. Identify the RPMI queue or doorbell, etc., by keeping the source of 0xcac90c00 from the reg/reg-names of the DT used.
3. Check the actual window offset used by the driver and the protection window to register with PMP.
4. 4 Check the permissions of register, DT node, and other refugees and PMP in the same KiB page.
   DTs for Linux and U-Boot are not identical, so it is not possible to use.
5. Correct the effect to the extent confirmed. Consider the proposal corresponding to the actual particle size with K3-specific original.
   If you are unclear about the additional prohibited area or the duplicates with the existing S/U permission area, the condition will keep rejection.
6. Leave a diagnosis that can explain the set particle size, the range before and after conversion, and the original M/S/U authority.
7. We will verify the cross-build and the required static checks and if the corresponding real guest is available.
   Do not replace the simulated SBI/PMP/CSR test.
8. Re-create the same configuration integration FIT with the correction BIN, and verify it with the RAM startup without writing to NOR.
9. After completing the pass conditions, expand the verification to Linux/Enclave. The unrunning items are not confirmed on the board.

<a id="4-次のram起動で確認すること"></a>

## 4. Check the following RAM startup

Build OpenSBI+SM on the development PC,[RAM activation procedure](jupiter2-ram-boot-procedure.md), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
Use the SM version generation example. ESOS maintains --esos-configuration conf_dual and U-Boot conf_11.
The output destination is a new directory, and saves the previous BIN, FIT, SHA-256, build commit, and configuration.

Transfer FDL to FSBL to FIT for integration. UART is saved before power on.
Check the response to the getvar version of your PC only if you enter Fastboot after U-Boot reach
Get out of the fastboot wait with the last co.e. If you are stopping with PMP settings, this additional co.e will be set to the solution.

| Check | RECRUIT |
| --- | --- |
| Target area | Rejecting particle size is eliminated as intended by the scope and authority to be modified |
| Other Areas of Rehabilitation | Existing S/U permissions and bans are maintained and there is no separate unexpressable area or slot shortage |
| PMP Settings | readback and validation successfully and configure failed |
| Next | Realize U-Boot banners and UART prompts |
| Linux | Start with the same new kernel, check CPU, storage, and network |
| Keystone | Runs the same as SM initialization, such as hello, etc., not pass only by reaching U-Boot |

<a id="5-試験の制約と失敗時の対応"></a>

## 5. Test Constraints and Responses to Failures

The current evidence is provided by the user UART log. The actual machine launch after the modification is not verified.
The RAM start and UART operation of the seller U-Boot alone are confirmed, but it is not a guarantee of operation of the SM version.

The NOR automatic storage of static training information is observed at the seller U-Boot.
Even if you are not running flash command, you can use automatic writing of the startup software separately.
This survey does not update firmware to NOR or saveenv.

When the UART is failed, the power is turned off and the FDL is not pressed, and the normal start is returned.
Even if the RAM content of the development version is destroyed, the permanent writing that has already occurred is not restored.

<a id="6-調査修正結果"></a>

## 6. Survey and correction results

The following is the result of the investigation of the registered source, the periminary page, the changes adopted, and the results of the build/real machine verification.

<a id="61-登録元と隣接レジスター"></a>

### 6.1 Registered and neighboring register

registration is opensbi/lib/utils/mailbox/fdt_mailbox_rpmi_shmem.c
rpmi_shmem_transport_init(), reg-names db-reg windows
sbi_n_root_add_memrange(reg_addr, reg_size, reg_size, M-only MMIO flags)
The public U-Boot K3 DT is the last reg of the RPMI node
0xcac90c00/0x100, reg-name is db-reg. It matches the actual user's information.
This is not validated as the same as all the binary of the user.

ref:[U-Boot K3 DT](https://github.com/spacemit-com/uboot-2022.10/blob/k3-br-v1.0.y/arch/riscv/dts/k3.dtsi)。

The following configuration is available in ''' '' '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '' ' ' '''' ' ' ' '

| Physics Range | RECRUIT |
| --- | --- |
| 0xcac90000–0xcac903ff | mailbox0 |
| 0xcac90400–0xcac907ff | mailbox1 |
| 0xcac90800–0xcac90bff | mailbox2 |
| 0xcac90c00–0xcac90fff | mailbox3. Include windows 0xcac90c00–0xcac90cff |
| 0xcac91000–0xcac913ff | mailbox4. Another 4 KiB page |

rcpu0 refers to mailbox3 in the same Linux DT, but status is disabledd.
rcpu1 is okay, refer to mailbox4, and is outside this page.
The controller of mailbox 0-3 is okay, and the Linux driver is IRQ when probe.
If the consumer is disabled, it cannot be guaranteed that the MMIO access such as IRQ processing is not generated.

**Please make sure that you can express S/U permission in the same page only with KiB particle size PMP at the same time as 256-byte prohibition.**
If you own M-mode of the entire page, S/U access is prohibited for the remaining 3840 bytes.
The interpretation of "Round to 4 KiB without changing the original S/U access rights" is incorrect.
In the configuration that does not match this agreement, it is necessary to change the placement of RTI/ESOS and other design such as access via SBI.

<a id="62-実装した修正候補と守備範囲"></a>

### 6.2 Supported modifications and scope of defense

K3 and CONFIG_K3_KEYSTONE_SM only, known db-reg=0xcac90c00/0x100
Register with 0xcac90000/0x1000 protection range. The actual access destination, size,
Offset and message format are not changed. Other small areas and other platforms are not changed.

- If there is a duplicate with explicit S/U permission in the current root domain, it will be rejected.
  Only S/U fallback of all addresses is distinguished as a target overwritten by M-only protection.
- valid spacemit,k3-mailbox or using the same page for the delivered firmware DT
  If spacemit,k3-rmailbox, it will be rejected.
- If domain is successfully registered, the following diagnosis is issued.
- General-purpose PMP particle size inspection, slot placement, readback, SM admission to keep.

```text
[K3-RPMI] doorbell 0xcac90c00/0x100 protected by M-only page 0xcac90000/0x1000
```

This candidate is limited to "mailbox 0 to 3" for M-mode.
If you find a conflict with DT at startup, it is not a modification that guarantees the start in all configurations.

**If you load DT for Linux separately, you need to apply the same condition to that DT.**
The firmware cannot be inspected to the contents of the DT selected by Linux in the future.
mailbox 0 to 3 for Linux and remote mailbox on the same page, and the consumer is not directly accessible
Verify the actual startup DT and explicitly consider the necessary disable and separate route.
This fix will not automatically rewrite existing Linux DT.
Until this is confirmed, the following tests are taken by confirming the U-Boot.
Do not overwrite DT for Linux or stop using active remoteproc.

<a id="63-ビルドと検証の記録"></a>

### 6.3 Build and Verification Record

K3 Keystone audit実際のSMオブジェクトをリンクしたfw_dynamic.elf/BIN
Checked 4-byte align of the smart SC-V ELF, SM symbol, and enclave mtvec.
The actual QEMU guest also runs the target route, but this is not implemented.
Host simulated PMP trials are not added.

SMなしのk3_defconfigでもfw_dynamic.elf/BIN generation successfully.
This confirmation is a conditional compilation and link confirmation, not proof of compatibility with PMP placement or Linux.

<a id="64-開発pcで再ビルドしu-boot到達まで再試験する"></a>

### 6.4 Rebuild on the development PC and retest until the U-Boot reach

Run from the root of the public repository on the development PC that has already been deployed.

```bash
set -euo pipefail
mkdir -p work/jupiter2-pmp-retest
# 通常のprovider-unavailable設定でOpenSBI＋SMを再ビルドする。
KEYSTONE_SM_TRACE=0 make opensbi JOBS=4 \
  2>&1 | tee work/jupiter2-pmp-retest/build.log

# 実測したSPLの受信上限。NOR区画容量ではない。
SPL_DOWNLOAD_BYTES=0x20000000
# 前回の同系ビルドではFirmware Size=662 KBだった。
# 再ビルド後も必要量と配置を確認する。1 MiBを無条件に実測済みと扱わない。
KEYSTONE_SBI_RESERVE_BYTES=0x00100000

python3 scripts/build-jupiter2-ram-boot-image.py \
  --fsbl hardware/jupiter2/vendor/FSBL.bin \
  --uboot-itb hardware/jupiter2/vendor/u-boot.itb \
  --esos-itb hardware/jupiter2/vendor/esos.itb \
  --opensbi-bin .build-k3/firmware/build-opensbi-k3-keystone/platform/generic/firmware/fw_dynamic.bin \
  --configuration conf_11 \
  --esos-configuration conf_dual \
  --board k3-pico-itx \
  --variant keystone \
  --opensbi-reserve-bytes "$KEYSTONE_SBI_RESERVE_BYTES" \
  --max-download-bytes "$SPL_DOWNLOAD_BYTES" \
  --output work/jupiter2-ram-boot/keystone-pmp-retest
```

Specify the alias if the output destination is existing. If you do not take the original FIT, check fit-list.txt and manifest.
This is a candidate generation that assumes that firmware DT and Linux DT are fulfilled.
It is not a procedure to delete an existing node simply to cancel the DT conflict.

Enter FDL and execute the following from the development PC with the UART log saved.

```bash
sudo fastboot devices
sudo fastboot stage work/jupiter2-ram-boot/keystone-pmp-retest/images/FSBL.bin
sudo fastboot continue
```

After confirming the initialization and USB re-recognizing process, execute the following:

```bash
sudo fastboot -s HW4MPK3321280144 stage \
  work/jupiter2-ram-boot/keystone-pmp-retest/images/ram-boot-keystone.itb
sudo fastboot -s HW4MPK3321280144 continue
```

The expected change is K3-RPMI page registration diagnosis, target region order=12, PMP verification success,
and U-Boot reach. If you are rejected by another region or slot number, you will save the log without denying it.
Only when U-Boot is in the fastboot wait after booting, check the response and exit the wait.

```bash
sudo fastboot -s HW4MPK3321280144 getvar version
sudo fastboot -s HW4MPK3321280144 continue
```

When you reach the U-Boot prompt in UART, stop it first.
Check the actual Linux DT before going to Linux.

<a id="65-今回のクロスビルド結果2026-11-21"></a>

### 6.5 Cross-build results (2026-11-21)

| RECRUIT | BIN size | BIN SHA-256 |
| --- | --- | --- |
| K3 Keystone audit | 270248 bytes | 925102f4af61902bcfa17e8e791d1b60f1c565b87b6cad944a38e46f1c3d9549 |
| k3_defconfig(without SM) | 269600 bytes | 941f32c66ebf89e2fb6a3934ebee8633735a0155022ce960d12eb61c76bd3093 |

These are the records of build results in the development environment, and are not the user's actual machine.
No real-world log after regenerating and modifying the FIT integration. No new QEMU guest PASS.

<a id="7-修正後の実機結果粒度を通過しpmp容量で停止ksb-059"></a>

## 7. Fixed actual machine result: Passing particle size and stopping with PMP capacity (KSB-059)

2026-11-21, I checked the following with the user-provided retest UART log.

```text
[K3-RPMI] doorbell 0xcac90c00/0x100 protected by M-only page 0xcac90000/0x1000
Domain0 Region00 : 0x00000000cac90000-0x00000000cac90fff M: (I,R,W) S/U: ()
[K3-PMP] region base=0xcac90000 order=12 flags=0x80000003 pmp=0x0
...
[K3-PMP] REJECT root PMP capacity/order regular=13 broad=1 count=16
init_coldboot: PMP configure failed (error -2)
```

<a id="71-前回からの変化"></a>

### 7.1 Changes from the previous

The order=8 of the 256-byte area changes to 4 KiB order=12 and the denying of unexpressable is not occurred.
The target area of KSB-058 has been improved. However, it is not successful until the PMP setting, readback, and SM admission.
Stop position is a slot plan inspection before programming PMP hardware entry.

<a id="72-なぜ容量不足になるか"></a>

### 7.2 Why the capacity is short

| RECRUIT | Required number of entries |
| --- | --- |
| root domain | 13 |
| S/U fallback | 1(final slot 15) |
| Minimum number of current Keystones | 3 |
| Total | 17. 16 actual machines are missing one |

K3_BOOT_keystone_boot_slots.h
The minimum of 3 keystone/sm/src/pmp.c k3_pmp_boot_partition_admit().
2 pieces of real machine. Even if you change only the number of header to 2, it does not match the contract of SM side, and it is suitable for the solution.
The current rejection is not a fault of the test, but because the number of root areas of the actual machine does not meet the current assignment conditions.

<a id="73-次に進める調査"></a>

### 7.3 Next Research

1. Save 14 static areas as evidence and check the necessary protection and priority.
2. Check whether there is a completely redundant entry when converting to real hardware PMP while remaining metadata in domain.
3. The first candidate is the same base/order=20 for the Firmware RX 0x100000000/order=18 and its incomparation area.
   This log has no L, with the valuepmp=0, which has both converted to legacy PMP.
   However, since M rights on this website are different, it is not a simple idea to cancel the registration itself.
4. If you do not have the same value on the hardware, you can use first-match priority, S/U permission, M-mode handling, L,
   Check the consistency of mask passing to other entry, readback and SM between Smepmp and not.
5. Incomparation of RCPU reservation area with RPI shared area and ENF_PERMISSIONS,
   The latter is a locked entryry that prohibitions M-mode and differs from the meaning of protection.
6. A limited amount of allocation is specified to the extent that the same value is explained, and a real guest who reproduces the subject condition if possible,
   Finally, check the same actual RAM. Do not change to run only by weakening the inspection.

Chapter 7 is a record of the first retest. The candidate for the subsequent capacity issue is shown in Chapter 8.
Save current log and proceed to consider capacity allocation because it is not stopping to solve with getvar or additional cospee.


<a id="8-ksb-059060061062の修正候補とenclave数の制約"></a>

## 8. KSB-059/ YAMAHA/061/062

<a id="81-16個という上限と実機ログの割当要求"></a>

### 8.1 Maximum of 16 and actual machine log assignment request

The actual machine detects 16 PMP entries. The number of physical CSR is determined by hardware.
Even if you change the configuration and array limit of OpenSBI to 32, the entry of the actual machine is not affected.
The software can be changed by the 16 assignments, placement and representation of the protection area, and management methods.
QEMU model is modified to increase the number of entries and changes to the actual machine are different.

Since the capacity rejection is the pre-written plan stage, the next is the breakdown of the assignment request rather than "14 written".

| RECRUIT | CATEGORY | Number of requests |
| --- | --- | --- |
| Firmware | Total area integrating with RX from 0x100000000. S/U prohibited, no L | 2 |
| ESOS／RT24 | RCPU0 DTB for runtime, RCPU1 runtime, RCPU. L-based protection for M/S/U | 4 |
| RPMI | 0xcac90000 doorbell page, 0x100800000 shared memory | 2 |
| RECRUIT | 0xf1800000 AP-mount, 0xf1000000, M-mode IMSIC | 2 |
| UART | Pages 0xd4017000. Allows R/W to S/U | 1 |
| K3 Register Storage Area | 0xd4282000 pages | 1 |
| MMIO | 0xf1810000–0xf181ffffff. This application is still under review | 1 |
| fallback | S/U R/W/X permission of all addresses. | 1 |
| Total | | 14 |

14 pieces are not used only for the protection of OpenSBI code itself. ESOS, communication, interrupts, etc. are included.
Do not delete undefined MMIOs by guessing that they are not used.

<a id="82-firmware用pmpを共有できる条件"></a>

### 8.2 Condition to share PMP for Firmware

The domain RX/RW metadata remains intact and shares only the allocation to the PMP of the real hardware.
Only when the following conditions are met:

- The RX and incomparation area are located in the same array, starting with the same scr-->fw_start.
- RX flags are M-readable+M-executable only, and the infection area is M-readable+M-writable only.
  MMIO, S/U, ENF_PERMISSIONS
- The length of the RX matches the scr-->fw_rw_offset, and the incompatibility region contains the entire scr-->fw_size.
- The RX has a larger in-containing area, and the unexpressable or unfair order is refused before sharing.
- There is no active theme. If MML/MMWP/RLB is enabled, it will be rejected.

Legacy PMP does not have R/W/X and L.
If you don’t have a small RX to the hardware, then the next entry will be blocked from the same S/U.
If there is another entry between the two, it is not applicable, so it is not possible to show another high priority rule.
The outer range and other root entry order are not changed.

This explanation is about the S/U protection of legacy PMP and the contract of unlocked trusted M-mode.
M-mode does not claim the same as the partial fault when internal access to the old RX boundary.
The configuration that requires M-mode RX/RW separation by PMP is not applicable, and it does not synthesize for Smepmp.

<a id="83-同じ配置を計画書込み検証admissionに使う"></a>

### 8.3 Use the same placement for planning, writing, validation, and permission

Opensbi/lib/sbi/sbi_hart.c
Share the placement with the program and all CSR readback. In addition to all the retention entries,
Check the location, authority, and physical address range of fallback, where slot is OFF.
In the actual readback of the entry itself that contains RX, S/U prohibition is also verified.

Reconstruct the placement of the same refugees in the admissions of the latter stage to match all CSR.
Pass only the regular root-number lock mask from the result to the dedicated preflight route.
The existing general-purpose k3_a1_preflight_local() remains unauthorised.
Unknown L, free slot L, fallback L, unmatched, less than 3 frees will continue to refuse.
SM's minimum of three contracts has not been changed.

The allocation expected from the recent configuration is as follows. This is not a fixed value.

| RECRUIT | PMP index | mask |
| --- | --- | --- |
| OpenSBI Normal Protection | 0–11 | 0x0fff |
| Keystone | 12–14 | 0x7000 |
| fallback | 15 | 0x8000 |
| Total OpenSBI owned | 0–11 and 15 | 0x8fff |

The root domain information remains in 14 regions, and the PMP is 13. The 4 RCPU protection L is also maintained.

<a id="84-3個は固定上限ではなく最小条件enclaveの能力は別途数える"></a>

### 8.4 Minimum conditions for 3 pieces. Enclave’s ability can be counted separately.

UTM is a non-reliable shared area that accepts untrusted memory, Linux and Enclave, including arguments, results, ocall, etc.
EPM is a protected area that puts Enclave Private Memory, Enclave codes and secret data.
Enclave uses UTM to verify the contents of the UTM and does not leave the EPM secrets to UTM as it is.


This implementation does not limit Keystone to three. Pass all the rest that OpenSBI does not use to Keystone.
However, this actual machine configuration only has three sets of equipment, so there is a following limitation:

The K3 version has the SM body inside OpenSBI image.
OS-wide region and UTM were switched to the end slot before the modification.
However, under the K3 rear root fallback, the sharing will lose OS-wide deny (KSB-062).
In this candidate, I will separate OS-wide region to one of the end and UTM to the previous independent entry.
The remaining three items are the minimum budget for 1+NAPOT UTM for OS and 1+NAPOT EPM for OS.
The calculation of "two in the dynamic area" and "two Enclave minutes" which are indicated as the premise of sharing is withdrawn as the ability of the safe K3 configuration.

| Single Enclave Configuration | OS Switching | UTM (NAPOT example) | EPM | backing | Total |
| --- | --- | --- | --- | --- | --- |
| NAPOT EPM, no backing | 1 | 1 | 1 | 0 | 3 |
| TOR EPM, no backing | 1 | 1 | 2 | 0 | 4. Insufficient in 3 pieces |
| NAPOT EPM＋NAPOT backing | 1 | 1 | 1 | 1 | 4. Insufficient in 3 pieces |
| TOR EPM＋NAPOT backing | 1 | 1 | 2 | 1 | 5. Insufficient in 3 pieces |
| TOR EPM＋TOR backing | 1 | 1 | 2 | 2 | 6. Insufficient in 3 |

NAPOT requires two aligns in the size and the passenger size of the two. TOR needs two digits in the non-zero base area.
If you are a UTM or TOR, you need one more.
Multiple Enclave requires reservation for EPM/UTM etc. of each Enclave, so 2 Enclave is not included in 3 pieces.
This budget is not guaranteed to work, but it is necessary to meet the actual launch, application, SMP, etc.
SMP/HSM/IPI Synchronization, Enclave Switch, App other conditions are separately verified.

The current allocator reserves slots such as EPM while maintaining Enclave.
It is not designed to automatically release slot to other Enclave because it is stopped.
If multiple Enclave and multimem goals exceed this budget, additional safe arrangements,
The design changes of the region or the assignment method are required. The ability is not affected by the minimum number of tests.

<a id="85-共有slotの解放処理ksb-061とosutmの分離ksb-062"></a>

### 8.5 Dissection of OS/UTM with Sharing Slot Release Process (KSB-061) (KSB-062)

When you release one region such as UTM while checking the above resource calculation, use the same tail slot
I confirmed the problem that the reservation disappears from reg_bitmap even if OS-wide region etc. is changed.
ANY allocation after ''' '' '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '
Determination of the release is corrected to maintain the general public shared region reservation.
For K3, the following KSB-062 support isolate the OS and UTM slot itself.

region to see the remaining region by holding the same pmp_lock when release, and refer to slot
Fix the reservation bit to drop only if it is gone. Handle the same as the two slots of TOR.
The fixation of this release process does not rewrite CSR, and does not increase or decrease the number of existing Mask and entry.

In KSB-062, if context_switch_to_enclave() set OS-wide deny, write UTM permission to the same slot,
After that, the OpenSBI fallback will be allowed to the OS memory.
In K3 's '' '' '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '
Normal OS memory matches OS-wide deny and does not fall back.
If you cannot secure an independent UTM entry, release EPM etc. on the existing failure path and define ATE.
The UTM allocation policy of non-K3’s traditional fallback is not changed.
The MMIO that root explicitly permits is another existing policy, distinguishing this OS memory fallback issue.

<a id="86-検証範囲と次の実機試験"></a>

### 8.6 Validation range and the following real-machine testing

Recompile the SM source and cross-link the SM and no OpenSBI.
In this case, there is no actual QEMU execution environment / kernel/rootfs, and integration is not executed.
No simulation SBI/PMP/CSR test is added.

In the actual RAM startup, check the following diagnosis.

```text
[K3-PMP] share firmware deny base=0x100000000 order=18 via order=20
[K3-PMP] verified shared firmware deny slot=7 base=0x100000000
K3 PMP: OpenSBI entries=12 fallback=15 Keystone free=3 mask=0x7000
[K3-PMP] root-config PASS hart=0 root=13 Keystone-free=3
```

In some cases, the same placement readback may occur multiple times.
Check that you are going to the actual U-Boot banner/UART prompt, then proceed to confirm the consistency with another Linux DT.
M-mode terms of mailbox 0-3 in Section 6.2 are not changed even in this revision.

Enclave is another stage after U-Boot has reached and at least the following are checked on real guests/deals.

- YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA YAMAHA
- ''', '', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ''', '''', ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
- Remaining the reservation when two NAPOT Enclave are held in the configuration of the required entry and DESTROY one and re-assessmentate.
- 2 Enclave 's ''' ''' ''' '' '' '' '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '
- Access and deny the normal OS memory outside the allowed area of EPM/UTM from Enclave.
- Determine the lack of configuration including TOR and backing. Distinguished the three impossible configurations without making it impossible.
- Synchronization and switchover with multiple Hart, protection of other Enclave, immutability of existing root-sampling entry and L.

There are no results for these executions. There are no general Keystone functions or multiple Enclave works in three.

<a id="87-開発pcでの再生成と転送"></a>

### 8.7 Regeneration and transfer on the development PC

Dependent and original source files are prepared according to the existing procedure.
Get the latest source on your development PC and run it from the root of the public repository.

```bash
set -euo pipefail
mkdir -p work/jupiter2-pmp-capacity-retest
KEYSTONE_SM_TRACE=0 make opensbi JOBS=4 \
  2>&1 | tee work/jupiter2-pmp-capacity-retest/build.log

python3 scripts/build-jupiter2-ram-boot-image.py \
  --fsbl hardware/jupiter2/vendor/FSBL.bin \
  --uboot-itb hardware/jupiter2/vendor/u-boot.itb \
  --esos-itb hardware/jupiter2/vendor/esos.itb \
  --opensbi-bin .build-k3/firmware/build-opensbi-k3-keystone/platform/generic/firmware/fw_dynamic.bin \
  --configuration conf_11 \
  --esos-configuration conf_dual \
  --board k3-pico-itx \
  --variant keystone \
  --opensbi-reserve-bytes 0x00100000 \
  --max-download-bytes 0x20000000 \
  --output work/jupiter2-ram-boot/keystone-pmp-capacity-retest
```

1 MiB is an example of using existing candidate values, and check the area and placement of rebuilds. The transfer limit 512 MiB is a real-time value.
Specify the alias if the output destination is existing. No. Update is not performed, save UART log and enter FDL, and run it on PC.

```bash
sudo fastboot devices
sudo fastboot stage work/jupiter2-ram-boot/keystone-pmp-capacity-retest/images/FSBL.bin
sudo fastboot continue
```

Check the initialization of the program and USB re-recognizing, then use the integrated FIT.

```bash
sudo fastboot -s HW4MPK3321280144 stage \
  work/jupiter2-ram-boot/keystone-pmp-capacity-retest/images/ram-boot-keystone.itb
sudo fastboot -s HW4MPK3321280144 continue
```

Check PMP diagnosis and progress in the next stage with UART. Only if U-Boot is entered in fastboot,
Check the response to the getvar version of your PC and proceed to the UART prompt with the additional co-e.
If you are denied in the middle of PMP, you will not solve it with additional cospere. The first test is until the U-Boot reach.

<a id="88-今回のビルド記録2026-11-21"></a>

### 8.8 This build record (2026-11-21)

The 30-translation units of SM were actually cross-compile and linked to OpenSBI.
Checked 4-byte align of the smart SC-V ELF, SM symbol, and enclave mtvec.
K3_defconfig without SM is also successful crosslink. PMP/OS protection of real machine / multiple Enclave testing is not executed.

| RECRUIT | BIN size | BIN SHA-256 |
| --- | --- | --- |
| K3 Keystone audit (including SM and multimem code) | 270248 bytes | 2ae3fa9c2fc4c28446955f864ea4b76c4980e70cb005c8a15ac82504127436ed |
| k3_defconfig(without SM) | 269600 bytes | 941f32c66ebf89e2fb6a3934ebee8633735a0155022ce960d12eb61c76bd3093 |

The multimem code is not meant to be used on the actual PMP budget.

<a id="9-ram起動後のufs通信失敗ksb-063"></a>

## 9. UFS communication failure after RAM startup (KSB-063)

2026-11-21 The scsi scan of U-Boot has been the following elapsed in the actual machine log.

```text
ufs_start: Failed setting power mode, err = -1
[RX, TX]: gear=[3, 3], lane[2, 2], pwr[FAST MODE, FAST MODE], rate = 2
Error in status:00000004
__ufshcd_query_descriptor: opcode 0x01 for idn 2 failed ... err = -1
Timedout waiting for UTP response
... err = -110
```

[Seller UFS Driver](https://github.com/spacemit-com/uboot-2022.10/blob/k3-br-v1.0.y/drivers/ufs/ufs.c), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
[s](https://github.com/spacemit-com/uboot-2022.10/blob/k3-br-v1.0.y/drivers/ufs/ufs.h), ,
0x4 of the displayed status is UIC_ERROR. In the failure of link communication, UFS descriptor is not acquired.
This does not assume the cause of PMP or determine it as UFS failure.

First, check whether the response is returned to UART without repeating scsi scan. If you can return with Ctrl+C, stop and save the log.
After prompting, check the other media from UART.

```text
nvme scan
nvme info
mmc list
```

If the required Linux is NVMe, check the partition and startup file of the medium.
If you need files on UFS, compare the RAM startup chain you are using with the following conditions:

1. Produces comparison integrated FITs including the Seller OpenSBI from the same FSBL/U-Boot/Board DTB/ESOS.
2. Both start with full power disconnection, and start RAM with the same connection and the same procedure. Record the difference between the warm reset.
3. Each scsi scan is performed on the original and development versions, and the SHA-256 of all UART log and input/output is saved.
4. If both fail, check the difference of the development version if the RAM start route, initialization conditions, and compatibility are successful only by the original version.

The test that started the U-Boot unit of the seller in M-mode and the test via OpenSBI differs from the execution mode and ESOS start.
The development version OpenSBI is not determined by the success of the genuine U-Boot alone.
This is not a sort of way to erase UFS, rewrite NOR, remove PMP protection.
After that, the user can also use the FIT integrated with the Seller OpenSBI, and the original Seller FSBL+u-boot.itb.
A similar description failure was reported. Each trial input SHA and full start log are still required to confirm, but
The current evidence does not contain Keystone-specific causes. Linux reading from UFS is not confirmed.
Next[Development procedure for reference implementation including modified FSBL and ESOS](jupiter2-reference-ram-boot-development.md), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
[Test Procedure](jupiter2-reference-ram-boot-tests.md)RAM start using the Seller OpenSBI.
