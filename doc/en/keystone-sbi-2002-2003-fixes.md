**English** | [日本語](../ja/keystone-sbi-2002-2003-fixes.md)

<a id="sbi-20022003の不具合修正と再検証"></a>

# SBI 2002/2003 Bug fixes and re-verification

Date:2026-11-08(Japan time)<br>
Commits to fix the product code:`cc885e6ad`

<a id="対象"></a>

## RECRUIT

The following five were found at the time. The old practice test was removed and the current
[QEMU Integrated Test](../../verifications/README.md)Check the linkage operation.

| SBI | First-time Issues | After modification |
| --- | --- | --- |
| 2002 DESTROY | DESTROYING/ALLOCATED is also subject to disposal. | Only F/H/STOPPED is accepted in the lock. |
| 2002 DESTROY | Global PMP release will be released and successfully restored even if the release fails. | Returns an error and keeps EID and unreleashed resources in DESTROYING state. |
| 2002 DESTROY | Cut the 64-bit EID to 32-bit. | Check the entire EID range before type conversion. |
| 2003 RUN | local PMP setting fails to complete the context switch. | Fix PMP setting before converting, and return the error by recovering permissions, state, and thread reservation when failing. |
| 2003 RUN | Cut the 64-bit EID to 32-bit. | Check the entire EID range before type conversion. |

The new SBI number and report format are not added. ABI such as ATE/RUN etc. at success is maintained. Errors to EID outside range are provided in helper `INVALID_ID=100001` I came to know.

<a id="destroy単一の破棄処理が資源を所有する"></a>

## DESTROY: Single disposal owns resources

Set the state condition as enumeration, and make the state judgment and the change to DESTROYING in the same lock. The request to destroy the enclave in the break is rejected.

The release of resources is done after the successful erasure of all the regions and global PMP release. If the release fails in the middle of the region, the descriptor of the area that has been released is not released. The error is `PMP_FAILURE=100003` avoid reusing physical pages by returning success to driver.

Check the error of the PMP descriptor release itself. There is no processing to rewind the already released scriptor, but the erasure and global release of all the hash areas are successful. The EID and remaining resources remain DESTROYING and are re-entryed and reflected in RUN/RESUME.

APIs that automatically retry from this abnormal state are not added. If you can not check the PMP state, you can not return to the original F: 2H/STOPPED by guess. The current resource reuse check is done in an integrated test including the ''' ''' ''' '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '' ' ' '''' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '' ' ' ' ' '

<a id="runpmp設定を先に完了してからcontextを交換する"></a>

## RUN: Complete PMP settings and then replace the context

Before the fix, I changed the host register and CSR, and then set PMP, and ignore the return value. After the fix, it becomes the next order.

```text
FRESH → RUNNING、thread数を予約
 → PMP/HSM状態確認
 → OS領域の権限変更
 → enclave領域の権限変更
 → 成功時だけレジスタ・CSR・trap vector・CPU contextを切替
```

If the PMP setting on the way fails, revoke the privileges of the enclave area and restore the OS area. If you can recover, return the state to F, 4H, and the number of threads to the unchanged host context.`PMP_FAILURE` Returns. Re-RUN after recovery is not confirmed in real QEMU test.

If the OS permission recovery fails,`sbi_hart_hang()` Stop. Don’t return to S-mode successfully or error in unclear PMP state. This is not a change to stop with normal RUN, but it is a process of failure that both PMP and recovery are not established.

<a id="共通関数の影響"></a>

## Common Function Impact

RESUME 2005 using the same function detects failure and restores the original state and the number of threads. The full width of the EID was also applied to RESUME.

The return value test of PMP setting was added to the common route of host program. The return value test of PMP setting is stopped without returning to host context in the unrecoverable privilege state. In the current integrated test, STOP/RESUME/EXIT is executed by OCALL.
The real timer interruption and PMP error infusion cover are not confirmed.

<a id="現在の検証方法"></a>

## Current validation

PASS table, baseline/after-fix log, and execution code of the old host simulated test have been removed.
Current test and execution results [QEMU Integrated Test](../../verifications/README.md) See
GET/EXIT/DESTROY
In the abnormal system, check the response of the invalid ID etc. with the actual ecall.
The number of groups of previous tests and failure infusion results are not used to the result of the current guest trial.

<a id="既存qemu環境への更新"></a>

## Update to existing QEMU environment

Build guest testing by updating firmware and SDK on host.

```bash
git pull
bash scripts/build-install-k3.sh --only firmware --prefix "$PWD/install/keystone"
bash scripts/build-install-keystone.sh --only sdk
make -C verifications guest
```

Restart the guest and use the new firmware. All tests are for the corresponding kernel
Verification module is required.[RECRUIT](../../verifications/README.md)Follow us
All hart, real timer, conflict, and all abnormalities are not included in the current QEMU test.
