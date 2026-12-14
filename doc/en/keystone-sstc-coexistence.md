**English** | [日本語](../ja/keystone-sstc-coexistence.md)

<a id="linux-sstcとkeystone-sm-m_timerの共存"></a>

# Linux Sstc and Keystone SM M_TIMER

Implement Commit:[bff3e8dcb](https://github.com/yutaka-ishikawa/public/commit/bff3e8dcb)。

''' is a ''' version of ''.'.'.'.''.''.''.''.''.''.''.''.''.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'.'
SM pre-emptions with independent M_TIMER. Conventional "Remove Sstc"
Milk-V Jupiter2 is a registered trademark of the Milk-V Jupiter2.
I have confirmed that the change is not yet executed on the board.

<a id="実行モードと状態"></a>

## Run mode and status

| GET IN | stimecmp / STCE | MTIMER |
| --- | --- | --- |
| Linux, Stc | Keep MENVCFG.STCE compared to Linux. Don't remove sstc from the above information. | Normally OpenSBI handling. |
| enclave/Eyrie | Save the comparison value of Linux and leave UINT64_MAX. Direct access from S-mode is prohibited by setting STCE to 0. | The deadline for SM execution and the deadline for enclave requests are earlier. |
| Linux | Restores the saved comparison and STCE. If the expiration time is, the hardware will regenerate the STIP. | Stop events for enclave and restore host permission status. |
| Linux, without Sstc | stimecmp/STCE | Save and restore the host's SBI setting expiration date, MTIE, and Pending STIP. |

Don't write STIP back to Sstc as a simple snapshot. In Sstc, it is from the comparison value restored with the current time.
The state is determined. When the switch is switched, the STIP caused by the software is also cleared, and enclave is interrupted
Don't transfer it incorrectly as a timer interrupt on Linux.

```mermaid
sequenceDiagram
    participant L as Linux (Sstc)
    participant S as OpenSBI / SM
    participant E as Enclave / Eyrie
    L->>S: RUN / RESUME
    S->>S: Linux timer保存、stimecmp退避、STCE無効
    S->>S: MTIMERのSM実行期限を設定
    S->>E: 実行再開
    E->>S: TIME要求はMTIMERへ振り分け
    S->>S: M_TIMERで中断、要求期限の満了処理
    S->>S: Linux timerとSTCE復元
    S->>L: INTERRUPTED (100002)
    L->>S: RESUME（新しいSM実行期限）
```

<a id="実装の分担と既存機能の利用"></a>

## Use of existing functions and sharing of implementations

- `opensbi/platform/generic/spacemit/k3_keystone_timer.c`:Coexistence management.
  Holds a host state of hart with OpenSBI's scr...
  Do not change the entire extension detection bit for each run.
- `opensbi/lib/sbi/sbi_timer.c`: from the common entrance of the existing TIME/legacy set_timer,
  Transfer to coexistence management only during enclave. Linux side uses the usual OpenSBI processing.
- MTIMER setting and stopping existing `sbi_timer_device` Callback, time and frequency use OpenSBI API.
  Do not implement physical MMIO addresses or clock drivers independently. `sbi_timer_process()` ..
- SM context switch: PMP settings successfully save host timer and after vector/context switch
  Set the SM timer. In STOP/EXIT, restore the timer to match the existing host context restore.
- `thread_state.enclave_timer_deadline`:enclave will keep the required absolute deadline in SM.
  Keeps even if it stops by OCALL etc., and refers to the same time period when RESUME is done by another hart.
  host timer saves and restores the state of the hart that actually called RUN/RESUME, not the source of the hart.

SM execution time is 10ms per RUN/RESUME (timer_freq/100, minimum 1tick).
The actual M-mode processing time may delay the interruption process, and it is not the exact actual time limit.

If the request of enclave is earlier, it will be suspended at its due date. The past deadline will be immediately suspended and
RESUME will not interrupt infinity at the same time as the expiration request is consumed when M_TIMER is processed.
If the expiration time is over, the consumption will be suspended at RESUME.
`set_timer(UINT64_MAX)` will not cancel the execution time of SM by simply revoke the enclave request.
Eyrie's timer interrupts are not changed to the method to deliver to S-mode directly.

<a id="前提失敗時の扱い"></a>

## Premises and failures

- The MTIMER driver and frequency available for SM is required even for Sstc-compatible CPU.
  If MTIMER is not available, RUN/RESUME fails with NOT_RUNNABLE and returns PMP.
  The boot itself of Linux that runs only with Sstc is not a configuration that fails for this reason.
- Hosts without Sstc use the usual SBI-oriented/legacy timer route.
  The configuration that hosts can directly return MTIMER MMIO without using OpenSBI is not covered by this shelf life tracking.
- 'enclave', 'enclave', 'enclave', 'enclave', 'enclave', 'enclave', 'enclave', 'enclave', 'enclave', 'enclave', 'enclave', 'enclave', 'enclave', 'enclave', ', 'enclave', ''', 'enclave', '', '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
  Existing online policy and unvalid ranges such as FP/Vector remain a different problem.
- The conformity of the actual MTIMER wiring, DT, clock, and IPI and PMP are confirmed based on actual equipment.
  The same K3 branch does not guarantee the operation.

<a id="buildとqemuでの確認"></a>

## Build and QEMU check

Updates the normal version, crypto version, RNG version of the firmware, SDK, dedicated runtime, and validation module.

```bash
git pull
make build JOBS=4
# 起動中のQEMUを正常終了してから
make install

# Linux Sstc + enclave M_TIMER
python3 verifications/crypto/run-qemu.py --all --sstc on \
    --logs verifications/crypto/results/sstc-on

# Sstcなしの従来経路
python3 verifications/crypto/run-qemu.py --all --sstc off \
    --logs verifications/crypto/results/sstc-off
```

Manual startup `bash scripts/run-k3.sh --sstc on` } else { `--sstc off`。
The default value of the CPU model when specified omitted. The default value of the automatic debug is on, and the same specification is passed to the random number matrix.

Start display:

```text
[SM/TIMER] host=sstc enclave=mtimer slice-us=10000
# または
[SM/TIMER] host=sbi-mtimer enclave=mtimer slice-us=10000
```

`verifications/sbi-errors` は、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、
Shows the profile without Sstc. Because the timer information was added to the ioctl structure,
Do not mix old validation .ko and new test. Rebuild QEMU with full response kernel output.

`verifications/sbi-3004` timer and guest timer are canceled.
OCALL, stack/global, and
Also check sleep/sup by nanosleep before/exit of Linux.
Maintains an existing fraud request, host prohibition, and direct yield trial.

Automatic mount `--all` is a success of the host, but also the timer profile and Linux side of the selected
If the Sstc confirmation display is not matched, it will not be PASS.

<a id="確認結果と限界"></a>

## Result and Limit

- Build SM/OpenSBI, normally/exclusive runtime and full guest verification package.
- In the initial stage, check to kernel object. Then use the same image vm.
  I linked driver/verification.ko and confirmed to run full suite on Linux.
- In real QEMU survey S-mode sampling + real SM/Eyrie/native eapp, both on and off Sstc
  M_TIMER interruption and RESUME were repeatedly reached to EXIT/DESTROY.
- Sstc on confirms the expiration STIP and restores to the original absolute value of host stimecmp.
  I checked the STIP pending of the host expiration even if it is off.
- [RECORD](../../verifications/sbi-3004/evidence/sstc-coexistence.md) See

The above minimum radar is actually SBI survey route that does not use Linux and driver.
2026-11-09, the user received all current validity PASS after coexistence.
Update the success of all suites and 11 OCALL trials including Linux as a user-confirmed.
This declaration does not attach commands/logs, and does not have any commands/logs.
`--sstc off` Both profiles including Linux full suite success, and multiple enclave conflicts and real console PASS are not spreading.
Save the HEAD, manifest, and serial log of the profile and log the target profile.

<a id="追加のlinux実行確認"></a>

## Additional Linux executing confirmation

The specified off log failed in timer interval and deployment, so it was divided into old PASS declaration.
All PASS is available on/off on new cloud Linux with the deployment reader.
Normally, all of the on/offs of trace=0 was confirmed. The original timer failure is not reproduced and the fact matching is not completed.
[Survey and Result](keystone-verification-off-log-followup.md) See the actual machine.

<a id="修正後のユーザー再実行結果2026-11-09"></a>

## User Re-execution Results after Corrected(2026-11-09)

`bb84fa987`, after the response `--all --sstc off` Receive all PASS from the user for the reconfirmation procedure.
The failure in the current environment is not recurring, and it is removed from the waiting item of the porting work.
The cause of the failure of the past timer and the simplification of the simplification of the simplification of the timer remains as a undetermined history.
It does not mean the completion of the actual machine, all hart fixed execution, and the completion of the competing cover verification.
