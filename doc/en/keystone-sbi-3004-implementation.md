**English** | [日本語](../ja/keystone-sbi-3004-implementation.md)

<a id="sbi-3004-stopの実装完了範囲"></a>

# SBI 3004 STOP implementation completion range

STOP has been connected to the OCALL route. This change organizes the request inspection and return ABI,
Added a dedicated QEMU guest test. Implementing commits [9b7285ae5](https://github.com/yutaka-ishikawa/public/commit/9b7285ae5). Implemented code and wait for new test execution.

<a id="最新の検証報告2026-11-09"></a>

## Latest Verification Report (2026-11-09)

Sstc Co-op `bff3e8dcb` After the response, the user received all current validation PASS.
All suites including Linux and 11 OCALL additional tests have been confirmed successfully.
The previous unrunning/failing description remains as the history at each time of the revision.
The report does not contain commands or log attachments, and does not have any commands or log attachments.
It does not mean until the actual machine, the whole hart, the competition is successful, and the independent re-running in the cloud.

<a id="変更点"></a>

## Changes

- SM accepts only request=0(interrupt/yield), 1(OCALL).
  Before changing the state, PMP, and host frame, I will go to enclave in LILLE_ARGUMENT.
- Check the number of EIDs, RUNNING, and threads in the lock.
- If you switch to framehost on the enabled STOP, the helper will notify the apter to switch successfully.
  host a0 is 100002/100011, a1 is 0, host mepc is only one time.
- Use the method to maintain interrupted PCs with existing timer interrupt → STOP → RESUME.
  Reuse the OpenSBI timer/IPI and Keystone context switch to replace it with HSM hart_stop.
- SDK `registerStopDispatch` Add. Auto OCALL dispatch/RESUME is as usual.
- syscall 1100 is available only for verification runtime, and the request is issued directly and timer is set.
  Normally, don't add the test API to runtime.

This change will be used to return to host by UNKNOWN_ERROR.
Changed to the method to continue enclave in ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE ILLE .
The origin and origin of the problem [KSB-027](keystone-bug-report.md#ksb-027-stop要求の事前検査と戻り値の明確化)。

<a id="検証環境と結果"></a>

## Validation Environment and Results

[PARTICIPATION README](../../verifications/sbi-3004/README.md) build, start, and execute steps,
[source review](../../verifications/sbi-3004/source-review.md) The contents of each source are described.
Code `verifications/sbi-3004/eapp.c`、`host.cpp`. Do not use simulated SM.
root `make build` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `run-all.sh`、`crypto/run-qemu.py --all` built in.

Verified: S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S
SM/OpenSBI trace version of firmware, build kernel object of S-mode rejection test.
nm checks that there is no dedicated connection to runtime and it exists in dedicated runtime.

**Linux integration and .ko link of additional tests were not confirmed at the initial implementation.**
Then, we have prepared the corresponding Image/rootfs and core symbol information. See the last search for the latest results.
All previous PASS is not reported to the STOP test.

Asynchronous INTERRUPTED/RESUME is counted between timer settings.
status is common with M_TIMER and M_SOFT, so if you check the cause, you can check the trace version.
`STOP asynchronous cause a=7`(M_TIMER)
This test does not cover all hart, full interrupt cause, actual machine.

<a id="最新ログに基づくtimer修正ksb-028030"></a>

## Timer fix based on latest log(KSB-028/030)

Fix Commit:[e4a736519](https://github.com/yutaka-ishikawa/public/commit/e4a736519)。

In all 3boot users, PASS is the case of illicit request3, direct yield3, and host 3004.
timer intervals were interrupted by 0, and the hosts stopped there. The subsequent crypto and edgecall were
This log does not handle PASS. The random number is 6 PASS, buttm-not-ready is unmatched at the time of deployment.

2 causes. Sstc suppression is connected only to K3 actual machine override, and applied to QEMU generic DT
not. Also, ''' '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '
Normally OpenSBI handler was processing M_TIMER.

Move the existing timer executable to the generic common path when Keystone is enabled, and vector is 4-byte aligned,
Added final ELF symbol alignment inspection. Do not force the actual machine's early/final init to QEMU.
I checked M_TIMER→STOP→RESUME→EXIT→DESTROY at the minimum execution of real SM/Eyrie.
[RECORD](../../verifications/sbi-3004/evidence/timer-preemption.md) See
All PASS of Linux suite is not confirmed, so rerun all firmware after build/install.

Cause unmatched (KSB-029). The guest pods locally package on the shared
snapshot and checksum check and expand. Checksum mismatch will continue to fail.

<a id="linux-sstcとsm-m_timerの共存への更新"></a>

## Update to coexistence of Linux Sstc and SM M_TIMER

Whole Sstc Deterrent Keeps Sstc on Linux [Collaborative method](keystone-sstc-coexistence.md) replaced.
Set the independent MTIMER in RUN/RESUME and restore the host timer with STOP/EXIT.
The first 9 OCALL exam extends to 11 OCALL, including interrupts after the gest timer cancellation and host sleep/sup.
QEMU minimum run on/off check and all unrun Linux suites are recorded separately.

<a id="明示offログの追加調査と実linuxでの確認"></a>

## Explanation of the addition of the off log and confirming it on Linux

The provided off log usually failed between timer sections or after cancellation.
On/off 3 boot all suites and random number 7 cases on new cloud Linux and all hosts on/off for normal trace=0 are PASS.
The SM timer code is not changed, and the original failure is not reproduced, so the slabs are left in KSB-031.
Short reading at the time of deployment was changed to dedicated reader as KSB-029.
[Search](keystone-verification-off-log-followup.md)See
