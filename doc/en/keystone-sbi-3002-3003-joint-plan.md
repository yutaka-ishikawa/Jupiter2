**English** | [日本語](../ja/keystone-sbi-3002-3003-joint-plan.md)

<a id="sbi-30023003同時実装計画共通基盤を先行"></a>

# SBI 3002/3003 Simultaneous implementation plan: precedents common foundation

Added initial implementation for common base and QEMU development. Defined specifications, pre-conducted range and unconfirmed matters
[RECORD](keystone-sbi-3002-3003-implementation.md) See the following records at the time of the plan:

Created: 2026-11-09 (Japan time). The survey target is this repository `425b4f32c` At the time
OpenSBI 1.6 K3 version included with Keystone SM/S.
Book [3003 Individual Plan](keystone-sbi-3003-plan.md) extends the implementation and sets the assembly procedure for simultaneous implementation.
All existing validity PASS has been received as a user report. This change is only for investigation and planning.

<a id="1-方針とopensbi再調査"></a>

## 1. Policy and OpenSBI Reinvention

- Re-confirm SBI definition, lib/sbi, lib/utils, platform/generic of OpenSBI included,
  There was no service for Keystone compatible attestation/report generation/device→SM certificate generation.
- I found the library running executing SHA3/Ed25519 in the included OpenSBI.
- 3002 reuses the existing saff/signation of Keystone attest_enclave/sm_sign and 3003.
  No new signature KDF algorithm.
- OpenSBI dispatcher, sampling access, sampling auxiliary judgment, spinlock, and normal memory operation
  Prioritize. Do not use functions that do not match the meaning of PA/VA and PMP unconditionally.
- OP-TEE MPXY is not an attestation library, which is a transfer function between the command line.
  Reexamine if the hardware provider needs, not required in the initial implementation.

The survey range is included in the included tree. The future version and the other company OpenSBI are not present.
OpenSBI and Keystone reuse decision details [Section 3 of 3003 Plan](keystone-sbi-3003-plan.md) . . . . .

<a id="2-keystoneの3002を基準にする"></a>

## 2. Keystone 3002

```text
SDK attest_enclave(report, data, length)
 → Eyrie syscall 1003
 → sbi_attest_enclave()
 → extension 0x08424b45 / FID 3002
 → OpenSBI Keystone adapter
 → sbi_sm_attest_enclave()
 → attest_enclave() / sm_sign()
```

SBI argument is a0=report output PA, a1= input data PA, a2= input length.
Returns the positive Keystone status with a0, and the return value of a1 is unified to 0.
Currently, Eyrie has installed a working buffer VA to 3002, but it is unified to the same EPM contract as 3003.
The old route may be able to handle VA with MP pods, and it is not a single fixed bug that only affects VA.
Check the compatibility of satp/MP/PMP after PA unified.
The layer of VA in the app is SM, which handles the identification of Eyrie and enclave and the ownership of EPM.
ProhibiTED is a direct call from the Linux host to the FID.

<a id="reportの固定形式"></a>

### Fixed format of Report

Maintains the format of RSC-V64 defined by existing SM/S. When implementing, both sizeof/offsetof are assigned.

| Fiction | Size | RECRUIT |
| --- | ---: | ---: |
| enclave.hash | 64 | 0 |
| enclave.data_len（uint64） | 8 | 64 |
| enclave.data | 1024 | 72 |
| enclave.signature | 64 | 1096 |
| sm.hash | 64 | 1160 |
| sm.public_key | 32 | 1224 |
| sm.signature | 64 | 1256 |
| dev_public_key | 32 | 1320 |
| Total | **1352** | — |

The input data is 0-1024 bytes. The signature is as follows:

```text
SM証明書:
    Sign_device(sm.hash[64] || sm.public_key[32])

enclave report:
    Sign_SM(enclave.hash[64] || data_len[8] || data[0:data_len])
```

enclave.signature is not packed into variable length data, but is not fixed offset.
The data is not signed, so the report is initialized and zero, and the residual data is not issued.
Keystone’s SHA3-512 version Ed25519 implementation. It is not replaced with standard Ed25519/SHA-512.

<a id="既存measurementの意味"></a>

### Definition of existing fragment

[attest.c](../../keystone/sm/src/attest.c) is the domain size of loader, runtime, and eapp at sate
Make enclave.hash by inserting the page content into SHA3-512. It is not an eapp-only ELF file hash.
Eyrie/loader/S.
The expected value is calculated independently by reproving the same layout, padding, and size columns, and the value in the report is not considered as expected.

<a id="検証者の信頼の起点"></a>

### The origin of the trust of the veritator

SDK [Report::verify](../../keystone/sdk/src/verifier/Report.cpp) reuse and check all of the following:

1. **Relied on external**Verify the SM certificate with the device public key.
2. The value that matches the expected SM measurement.
3. Verify the signature of enclave report with the authenticated SM public key.
4. Check that matches the expected enclave measurement.
5. Make sure nonce etc. in report.data matches the unusable challenge of the validator.

dev_public_key in report does not use as a starting point for new trust. Check the match with the external pin.
freshness cannot be proved only by signing validation. nonce is issued by the validator and used challenge
Not re-reception. This is not a plan to add replay ledger to SM in the state of the validation protocol.

<a id="3-先に実装する共通基盤"></a>

## 3. Common foundations to implement first

<a id="c1-鍵providerと準備状態"></a>

### C1: Keys Provider and Prep

3002 and 3003 do not generate a SM private key separately. Initialize the same SM identity once,
Use the same public key and private key for report signing and sealing (maintaining existing Keystone configuration).

Information supplied by the common provider:

- SM public key/secret key/SM measurement
- device public key, device SM certificate
- provider name/quality, initialization result, sealing_ready and attestation_ready

`sm_is_ready()` Manage capability separately from (basic executable).
If you have a SM key, 3002 is not prepared. If you are not ready for 3003, it will fail.
GET/RUN and 3001 are not stopped due to initialization failure.
No key changes during execution. Switches and roquets are rebooted.

RECRUIT [platform.c](../../keystone/sm/src/platform/spacemit_k3/platform.c) Development Key Load
Since the SM hash/certificate/device public key is set to 0, it is impossible to enable 3002 as it is.
RECRUIT [B1 handoff](../../keystone/sm/src/platform/spacemit_k3/k3_b1_handoff.c) is not implemented,
Descriptor does not handle the key supply success only. Do not create duplicate framework by extending the entrance of existing provider.

<a id="c2-共通measurement鍵の生成policy"></a>

### C2: Common fragment/key generation policy

| mode | Keys and Certificates | RECRUIT |
| --- | --- | --- |
| unavailable | 3002/3003 is not ready | Maintains existing PMP functions for normal startup |
| qemu-dev (specified) | Consistently generates saved development device root, SM measurement, SM identity, and development certificates | Functional testing in real QEMU |
| hardware | Certified boot measurement and protected real-machine key supply | Connect to the actual machine API confirmation and after implementation |

qemu-dev saves device root seed in the build area with 0600, and does not regenerate without permission when rebuild.
SM identity is a policy that connects to device root and SM measurement, and is 3003
"Fixed Development Key" is embodyed as follows.

- Same SM identity for the same device root and the same SM measurement.
- SM identity and sealing key will change if SM measurement is changed.
- The SM seed in the provider gives the original saf a dedicated version of the context,
  The 3003 enclave info is separated. The 3003 external ABI and key-induction expression are not changed.

SM measurement is intended for execution codes linked to OpenSBI and SM.
Measure immutable range, load address/relocation, variable data, private key, certificate area, etc.
Fixed with manifest and matched with host expectation.
Avoid circulating definitions that include keys and certificates in hash from the end of the process.
The exact linker range and the measurement point are determined by the C2 completion condition, and it is not replaced by zerohash or unverified build string.

QEMU development device private key is extractable from the firmware, and the development signature is not the actual machine endorsement.
The log and result are specified with qemu-dev, and the trusted development device public key is pin to verifier separately.
In hardware, it is also acceptable to generate certificates with the front stage or the secure processor, not passing the device private key to SM.
However, the actual hardware API is not confirmed and it is not determined that the actual machine is supported from QEMU success.
Don't create root/SM key from 3001 counter output.

<a id="c3-アドレス入力コピー一時領域"></a>

### C3: Address, input copy, temporary area

3002/3003

- Check the enclave context, Running status, PA range, overflow, and all ownership of the EPM.
- OpenSBI domain check is a subsidy. No other memory is allowed as EPM.
- Import data/identifier into SM and sign and KDF. Do not repeat the caller input.
- PA copy contract prioritizes the satp/MP satp/MP satp/MP satp/MP satp/MP satp/MP satp/MP satp/MP satp/MP satp/MP satp/MP satp/MP satp/MP satp/mp satp/mp satp/mp satp/mp satp/mp sat
- 4096 bound workspace to accommodate identifier, 1352 bytes report etc. up to bytes.
  Avoid large VLAs and use common evasion and erasure treatment.
- Ensures the snapshot of enclave metadata and the lifetime of enclave currently running.
  Global encl_lock does not hold long-signed/KDF processing.
- Clear the secret value even when succeeding or failure. Normally, do not assume that the memset has a warranty for erasure.
- The error is returned with status. The output at failure is disabled and the data is not returned as success.

<a id="c4-共通wire定義runtimesdk"></a>

### C4: Common wire definition, runtime, SDK

Share or inter-assert the size of the report/sealing struct in SM and SDK.
Eyrie Common Orientation, VA overflow, Page read/write, Copy return,
PA conversion, copy only the required number of bytes, and delete the work buffer.

3002 points that need to be fixed on existing routes:

- Since copy_from_user is before the input length inspection, check the maximum 1024 and VA first.
- Convert the work buffer VA to SM as it is, and convert it to PA as same as 3003.
- 2048 bytes copy regardless of status**1352 bytes**Edit to
- Copy old report when failed. Initialize and delete the input/output work buffer.

The existing attest_enclave API does not have an output capacity argument, so the SDK contract requires more than 1352 bytes.
The actual capacity of the C object in the same page cannot be distinguished by PTE inspection alone.
Add the checked SDK wrapper with capacity if necessary, and maintain existing SBI/existing APIs.

verifier also inspects the length of the raw byte and data_len first. Existing fromBytes do not have a length argument, so
add checked inlet with length or check in front of it, data_len>1024, short report,
JSON negative number, excessive value, etc. are refused before signing or displaying.

<a id="4-共通基盤の後に接続する個別処理"></a>

## 4. Individual processing to connect after common foundation

### A1: SBI 3002

Include current enclave fragment and input data to common snapshot based on existing attest_enclave,
Initialize report to zero, add the PROVIDER SM certificate and sign the enclave part with the existing sm_sign.
1352 bytes to the tested EPM output. Replace the double invalidation of 3002 with the capability judgment.
Unlock and re-read global arrays after referring to existing "eid" routes organize to the snapshot contract.

### S1: SBI 3003

[3003 Individual Plan](keystone-sbi-3003-plan.md) Follow the same provider's SM private key and
**のenclave measurement**Use the same SM key to sign the 128 bytes key.
192 bytes output, identifier upper limit 4096, binary identifier, capacity inspection maintain individual plans.
3002 SM public key can also be used to verify 3003 signatures.
In the collaborative test, the same eapp/runtime/loader calls both SBIs.
The difference is not incorrectly compared as the same enclave identity.

3002/3003 is another capability, so one process failure is not shown to another success.
The same development profile can be used both, but the preparation state of one side is also tested.

<a id="5-実装順完了条件"></a>

## 5. Implement order and completion conditions

```text
C0 OpenSBI再確認・共通ABI/型の固定
 → C1 鍵provider/ready状態
 → C2 measurement・SM identity・device署名チェーン
 → C3 EPM/PAコピー・workspace・排他/消去
 → C4 runtime/SDK/verifierの共通入出力
 → A1 3002接続 ＋ S1 3003接続
 → V1 単体機能の実QEMU試験 ＋ V2 連携/再起動試験
 → R1 既存全verificationの回帰
```

| TEAM | RECRUIT |
| --- | --- |
| C0 | 1352/192 bytes wire format, PA contract, fixed reuse source |
| C1 | Even if the key is not supplied, the existing test can be PASS and can be clearly specified in the ready state |
| C2 | The pinned development device key can verify the SM certificate and match the actual metering and independent expectations |
| C3 | Enables to record fraudulent PA/overflow/UTM/other EPM and return to subsequent normal processing |
| C4 | Copy the exact size and disseminate with runtime/verifier |
| A1/S1 | 3002/3003 succeeds in existing ABI using the same identity |
| V1/V2 | The following dedicated QEMU test PASS, and the profile, the result, the hash, and the real log remains |
| R1 | All PASS for existing SBI, edgecall, PMP, 3001 methods |

A1/S1 is a separate working unit after the completion of the common foundation, and it is implemented after confirming the common API.
Do not double-mount the key provider or PA inspection every 3002/3003.

<a id="6-qemu-verification計画"></a>

## 6. QEMU verification plan

New candidates `verifications/attestation/`、`verifications/sealing/` and common support.
Do not replace real SM with a simulated call of host C function.

| CATEGORY | Test and Expectation |
| --- | --- |
| 3002 Normal | data length 0/1/7/8/1023/1024, data including binary/NUL, signature and data matched in the effective area of non-aligned and page-crossing |
| Certificate Chain | The pinned device key → SM certificate → enclave signature succeeded. SM/enclave measurement matches the expectation value |
| RECRUIT | Signed data/hash/length/SM public key/variant of each signature, separate device pin, different expiration hash |
| Non-signed Area | Unusual data is 0, no residual data. This is not handled as a cryptographic signature. |
| Size | Output 1352 canary retention before and after bytes. 2048 bytes not write. Checked wrapper lack capacity denied |
| Input | 1025, short report, data_len>1024, unauthorized VA/PA, overflow, UTM/ and other EPM/SM addresses. |
| Freshness | Only accepts the correct unusable nonce. Old nonce and default report refused by verifier challenge management |
| lifecycle | Same measurement and identity after STOP/RESUME, DESTROY/Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re |
| Changes in measurement | enclave hash changed in another eapp/Eyrie/loader and refusal with the old expected hash |
| Simultaneous operation | Multiple enclave/multiple hart does not interlock report, identifier, and workspace |
| host call | ProhibiTED, a1=0 from Linux 3002/3003 |
| provider abnormality | Unavailable/key failure/certificate failure only falls under the same capability. Not successful with zero/zero hash |
| 3003 Individual | All items of the same identifier reproduction, separation in different identifier/ fragment, and individual plan to verify the maximum length and signature |
| SBI | 3002-proven SM public key that can verify the same SM 3003 signature |
| Reboot with the same image | identity and sealing key are reproduced if the same development device root/SM image/enclave image |
| SM image | Changes to canonical measurement targets are SM hash, SM identity, and sealing key. |
| root | device pin/Certificate chain changed, refusal in old pin |
| RECRUIT | 3 different types of cases and abnormal cases of all existing verification and 3001 continue to be PASS |

Not to be treated as same enclave by receiving a signed report.
In the sample that requires authentication of the actual communication partner, the session public key in enclave is not only nonce, but also enclave.
Attach to report.data and verify the ownership of the key. This is distinguished from the basic 3002 unit trial.

<a id="7-buildinstall文書記録"></a>

## 7. build/install/document/record

- Include both FIDs and the common provider/regulator for root OpenSBI/SM build.
- Include common wire definition, checked copy, and verifier input inspection for Eyrie/S.r build.
- `make verifications` / `install-verifications` and add both dedicated tests to run-all.
- qemu-dev dedicated firmware, key generator, measurement manifest, verifier public key pins are managed in another build area.
- The startup option is designed to select a common provider and can not be selected by attestation/sealing.
  The new option name is determined at the time of implementation and cannot be used at the time of this plan.
- Keep the existing build/install separation and not regenerate the key on install.
- Leave the log for provider/capability, deliverables hash, source of verifier expectation, PASS/FAIL reasons.
  The development private key and sealing key are not displayed. The report can be publicly accessible data is not included in the secret.
- The doc and cumulative change records are distinguished from the tested and unimplemented actual machine check.

<a id="8-主な参照ソース"></a>

## 8. Main Reference Sources

- [SM report and type](../../keystone/sm/src/enclave.h)、[attest_enclave](../../keystone/sm/src/enclave.c)
- [SM key/hash/sign](../../keystone/sm/src/sm.c)、[enclave measurement](../../keystone/sm/src/attest.c)
- [SDK report](../../keystone/sdk/include/verifier/Report.hpp)、[SDK verifier](../../keystone/sdk/src/verifier/Report.cpp)
- [Eyrie syscall](../../keystone/runtime/call/syscall.c)、[SM helper](../../keystone/sm/src/sm-sbi.c)
- [K3 provider](../../keystone/sm/src/platform/spacemit_k3/platform.c)、[B1 entrance](../../keystone/sm/src/platform/spacemit_k3/k3_b1_handoff.c)
- [OpenSBI SBI Definition](../../opensbi/include/sbi/sbi_ecall_interface.h)、[Unpriv Access](../../opensbi/lib/sbi/sbi_unpriv.c)
- [OpenSBI OP-TEE MPXY](../../opensbi/lib/utils/mpxy/fdt_mpxy_opteed.c)

Currently, there is no result of 3002/3003 activation and new verification execution until planning is created.
