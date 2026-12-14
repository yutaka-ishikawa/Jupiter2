**English** | [日本語](../ja/keystone-tpm2-quote-design.md)

<a id="opensbikeystone-smのpcrcounterlinux-imatpm-20形式quote統合設計"></a>

# OpenSBI+Keystone SM PCR・counter・Linux IMA・TPM 2.0

- QuoteDesign creation date, PCR design integration date, account design addition date: November 10, 2026 (Japan time)
- Integrated PCR design: Created on November 9, 2026, and research criteria `ba27803c8`、Linux 6.18.3。
- RECRUIT `dfd3cf0e0`。**Design stage. PCR, counter, IMA cooperation, Quote, AK management are not implemented, and operation verification is not implemented.**
- 対象:K3 QEMU and Mik-V Jupiter2/SpacemiT K3.
- November 11, 2026 Added: OP-TEE fTPM vs. OpenSBI measures are verse 13.
  AK concrete OP-TEE non-use design[jupiter2-ak-management.md](jupiter2-ak-management.md)See
- Book: Book. Traditional `com/keystone-pcr-ima-design.md` The design contents were integrated into Section 2
- Scope: PCR retention, EXTEND/READ, Linux IMA,`TPM2B_ATTEST`／`TPMT_SIGNATURE` By Quote, Jupiter2, AK private key counter permanent management.

This document handles updating PCR and IMA log, Quote generation of the same snapshot, AK management, and external verification.
Section 2 is the details of PCR and IMA, Section 3 to 8 is the route, structure, ABI, and Section 9 of Jupiter2, AK, counter, and persistent storage management,
Section 10-12 is a validator, implementation plan, and reference.

<a id="1-採用方針と互換性の範囲"></a>

## 1. Responsible with recruitment policy

Create Quote from 24 SHA-256 PCRs held by SM and sign with independent Attestation Key (AK).
Response marshal in the wire format of TPM 2.0 provisions `TPM2B_ATTEST`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`TPMT_SIGNATURE`. .
Signing **ECDSA NIST P-256／SHA-256**PCR bank also adopts the initial profile to fix SHA-256.

| RECRUIT | Initial design support |
| --- | --- |
| `TPM2B_ATTEST`/Inside `TPMS_ATTEST` | Supports the regular field marshal for quote |
| `TPMT_SIGNATURE` | `TPM_ALG_ECDSA`、`TPMS_SIGNATURE_ECDSA` Contact Us |
| Public Keys and Names | `TPM2B_PUBLIC` Creates a consistent name, name, and Qualified Name |
| PCR and digest calculation | 24 SHA-256 bank, hash with the order of the selected PCR in the TPM rule |
| TPM Device Command | `/dev/tpm0`,TPM2_Quote command, TCTI, session, general-purpose NV area, EK are not implemented. Limited NV counter API is designed in clause 9.8 |
| tpm root of trust | TPM, TCG, TPM endorsement |
| clock／reset/restart counter | Separation of volatile development profile and protected-persistent target profile. |
| NV counter | 64-bit : Design of 64-bit : 'IN MENT' and 'provider'. |

Thus, the term “software Quote” in TPM 2.0 format does not mean that it has fully emulated physical TPM.
The standard structure is used to specify the magic/type, but the value is used to prove the origin of the hardware.
Verifiers are accepted by differentiating this software profile and key provider when registering.

Maintains the existing SBI 3002 1352-byte Keystone report and Ed25519 signature.
GET REPORT `TPM2B_ATTEST` not to assemble or display Ed25519 as ECDSA.
The PCR Quote and enclave measurement certificate are another API. Verifiers who require both connect to the same challenge/session.

<a id="pcr-design"></a>

<a id="2-ソフトウェアpcrlinux-ima連携"></a>

## 2. Software PCR/Linux IMA

The PCR (Platform Configuration Register) refers to the measurement value bank of the software for SM protection memory.
It is not designed to add registers for physical CSR and external TPM of the company.
The following is a combination of the purpose, requirements, ABI, IMA cooperation and acceptance conditions of the predecessor PCR design, and supplementing the connection conditions with Quote.

<a id="21-目的"></a>

### 2.1. Purpose

SHA-256 software PCR is implemented in Keystone Security Monitor(SM) integrated with OpenSBI. The Linux IMA measurement digest is passed by the original SBI and accumulated in the following calculations.

```text
PCR[n] = SHA-256(PCR[n] || digest)
```

Provides the same calculation as the PCR extend of TPM2, but does not implement the entire TPM2 device and TPM2 command.

Codex implementation reaffirms the latest HEAD and AGENTS.md to confirm the conflict between existing ABI and ongoing changes. The following ABI proposals are fixed after implementation review.

<a id="22-確定要件"></a>

### 2.2. Defined requirements

| RECRUIT | RECRUIT |
|---|---|
| PCR | 24 pcs |
| PCR Number | 0〜23 |
| RECRUIT | SHA-256 only |
| PCR size | 32 bytes, total 768 bytes |
| Initial value | Zero All PCR |
| RECRUIT | Only extends to specified PCR |
| RECRUIT | Current value of specified PCR |
| TECHNICAL FORM | Returns information including PCR number |
| PERFORMANCE | Not done |
| Linux | Not Provided |
| IMA Default Measuring Point | PCR 10 |
| IMA Policy | PCR 0-23 Available |

PCR/IMA is not included in the entire TPM2 command, NV area, locality, authentication session, bootloader, etc., automatic measurement, kexec/spend.
Adding the PCR certificate and AK management with quote and signature is in clause 3 and later.


All PCRs are the same attribute. They are not guaranteed to be compatible with the same number PCR of physical TPM and the application, access rights, and reset conditions.

<a id="23-全体構成"></a>

### 2.3. Overall configuration

```text
Linuxカーネル組み込み
  IMA：ポリシー評価、測定、テンプレート生成、測定ログ
    ↓ テンプレートのSHA-256ハッシュ＋PCR番号
  Keystone PCR連携
    ↓ SBI ecall
OpenSBI：Keystone SBI受付
    ↓
Keystone SM：PCR_GET_CAPS／PCR_EXTEND／PCR_READ、保護PCR状態

既存Keystoneドライバ：enclave作成・実行等。モジュール利用可。
```

Linux IMA is a kernel built-in function, not a loadable module. In this method, the kernel is rebuilt by changing the IMA body. It is not established only with the existing Keystone module.

The PCR integration part is built-in so that it can be used before initialization of IMA, and it does not depend on the loading unload of the enclave driver. No need to create enclave for PCR processing.

<a id="24-変更対象"></a>

### 2.4. Changes

| RECRUIT | Pass/Change |
|---|---|
| SBI | `keystone/sm/src/sm-sbi-opensbi.c` |
| Common definition | `keystone/sdk/include/shared/sm_call.h`.Search for other duplicate definitions |
| SM Initialization | `keystone/sm/src/sm.c` |
| SM Build | `keystone/sm/src/objects.mk` Related Scripts |
| PCR Processing | Added new PCR status, SHA-256, lock in SM. |
| IMA Initialization | `linux-k3/security/integrity/ima/ima_init.c` |
| IMA extend | directory `ima_queue.c` |
| RECRUIT | directory `ima_crypto.c` RECRUIT |
| Linux Settings | IMA Kconfig/Makefile, built-in PCR linkage code |
| s | `scripts/build-linux-k3.sh`, Integrated build as needed |
| RECRUIT | `verifications/` Add real guest test |

<a id="25-sbi-abi案"></a>

### 2.5. SBI ABI

Add to the FID range for hosts of existing Keystone SBI extensions. The FID is searched for all definitions at the start of implementation and assigned unutilized numbers. Existing numbers such as 3001 to 3003 are not used for flow.

The following is for ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '

#### 2.5.1 PCR_GET_CAPS

Input:`a0〜a5 = 0`。

Output:`a0 = ステータス`、`a1 = 能力情報`。

| a1 bit | RECRUIT |
|---|---|
| 0〜15 | ABI Version: 1 |
| 16〜31 | PCR number:24 |
| 32〜47 | Algorithm ID: SHA-256, 0x000b |
| 48〜63 | Digest Length:32 |

The algorithm ID is used to identify the TPM user and does not mean the TPM2 command.

#### 2.5.2 PCR_EXTEND

```text
a0 = PCR番号（0〜23）
a1 = digest[0..7]
a2 = digest[8..15]
a3 = digest[16..23]
a4 = digest[24..31]
a5 = 0
```

Each 8 bytes are stored as a Little Endian integer. For example, a1 bits 7:0 is digest[0], bits 63:56 is digest[7]. SM also restores 32 bytes columns in the same rule. No number strings or sampling strings.

Output:`a0 = ステータス`、`a1 = 0`。

Only one PCR is updated when succeeding. No update is performed with a fraudulent number, reservation argument violation, or a violation of authority.

#### 2.5.3 PCR_READ

```text
a0 = PCR番号（0〜23）
a1 = Linux側出力バッファのS-mode仮想アドレス
a2 = 出力長（32固定）
a3〜a5 = 0
```

Output:`a0 = ステータス`、`a1 = 0`. 32 bytes in the buffer when succeeded.

The address is not physical address, but the virtual address of the source S-mode. It is used by checking the host S-mode of the existing SM copy mechanism, exception processing, and PMP constraints. The pointer received is not directly referenced from M-mode.

Get snapshots to the SM internal temporary buffer under lock and copy them to the caller after release. Even if copy failure, PCR is unchanged. Because the output destination may be partially written, the caller uses only the contents when success.

<a id="254-権限検証"></a>

#### 2.5.4 Permissions and Verification

- Accept from the usual Linux S-mode.
- Keystone deny from enclave context.
- When SM is uninitialized, it is refused.
- Verify the PCR range and other features on both Linux and SM.
- The caller in the Linux kernel is not limited to IMA only.

<a id="26-sm内部設計"></a>

### 2.6. SM Internal Design

Install PCR status in SM protection memory. In the initial implementation, share a single spin lock with all PCRs.

extend procedure: Permissions and arguments → Restore input from the register → Lock → update counter overflow → SHA-256 bytes of old PCR and input → reflect the specified PCR to increase the number of counters → Unlock.

In the Quote extension, protect PCR value, common 64-bit update counter, SM abnormal l value with the same PCR lock.
Failed extensions do not update values and counters. If the account is the maximum, the PCR will not change and the failure will be confirmed.
QU mounts copy the selected PCR and counter/l mount at once on the same lock and release the lock before signing.
boot_id is set when colld init, and it is unchanged in the epoch. See Section 5 for binding to context.

IPIs are not issued without access to the S-mode memory while locking, and waiting for other hart completion. Even if read and extend conflicts get a full 32-byte value.

Existing SM `hash_*` SHA3 is not used for SHA3. It is not separated by SHA-256 for PCR, and does not change the enclave measurement, attestation, and sealing method. Check the SHA-256 license, source, and match with the known value introduced.

Check PCR placement and PMP settings and make sure that you can not rewrite Linux programs. Verify the protection range of real machines including DMA.

<a id="27-linux-ima連携"></a>

### 2.7. Linux IMA

<a id="271-バックエンド選択"></a>

#### 2.7.1 Backend selection

Enable SBI PCR backend in kernel settings and explicitly select it at startup. After selection, fix it and do not double extend or middle switch with TPM. The Kconfig name and start parameter name are determined at implementation.

Call GET_CAPS when initializing IMA, confirm ABI, SHA-256, 32 bytes and PCR number 24. If you do not use the SBI method, do not migrate to TPM-bypass silently. Initialization failure and abnormal state are specified.

<a id="272-測定ダイジェストと順序"></a>

#### 2.7.2 Measurement Digest and Order

The SHA-256 hash of the IMA measurement template, not the file hash itself. The initial configuration is SHA-256/ima-ng, and the default PCR 10.

Use the existing template processing. Check and adjust initialization so that the required SHA-256 slots are generated even when TPM is not present.

`ima_queue.c`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`ima_add_template_entry()`→`ima_pcr_extend()`→`tpm_pcr_extend()` Add SBI backend value to the route. Optional processing when TPM is not present is also subject to change.

RECRUIT `ima_extend_list_mutex` and maintain the order of duplicates, logging, and extension. Not unconditional extended per file access. PCR number is taken from the measurement entry and not fixed to 10.

The policy that is specified except 0 to 23 is rejected when loading and also validation when sending.

#### 2.7.3 Violation

When violation is applied, the target PCR is extended to 0xff of 32 bytes. Also, the digest initialization for the Activation is changed when TPM is absence. Log playback tool also corresponds to special processing.

<a id="274-エラー処理"></a>

#### 2.7.4 Error handling

When SBI fails, the PCR number and cause are recorded in the audit log, and the Linux side abnormal state that keeps the measurement continuously lost is set up until restart.
SM-observed update failure records SM to l. To combine measurement/transmission failure generated only on Linux to Quote's context,
Add a host operation (tentative name PCR_ : 2_FAILED) that sets an abnormality from Linux to SM. It does not set clear operation, and distinguishes SM itself from abnormality and declaration-derived abnormality.
FID, argument, stags, and ability query for this operation are defined at the time of ABI confirmation. It does not guarantee the detection of malicious kernels that do not declave. It does not show as a success and does not automatically migrate to another backend. It does not resend unconditionally the result.

Check how the extension failure is transmitted in existing IMA. Audit record and file execution rejection are another requirement, and the initial implementation does not include executable / panic. Please explain if the Linux startup itself stops due to IMA initialization failure.

#### 2.7.5 PCR_READ

The kernel API is set up and used from the validation module. The PCR series is not required for permanent user space APIs. The limited ioctl for Quote users is added in clause 7. If the verification operation port is set, it is explicitly validated.

<a id="28-boot-aggregateとライフサイクル"></a>

### 2.8. Boot aggregate and lifecycle

PCR 0-7 is prepared, but no bootloader or other measurement is added. In the initial implementation, the policy is to maintain the existing IMA boot aggregate expression when TPM is absence, and it does not handle only the existence of software PCR as a hardware-based measured startup. The boot aggregate entry itself is extended to the specified PCR as usual.

Initialization of all PCR zero and update counter = 0, and abnormal l-nick is done only once by the firmware colld-boot initialization. It is not zero in secondary hart initialization, hart stop, resume, enclave creation, and destruction. Reset SBI from Linux is not available.

Start from scratch when new firmware is launched. The path of warm reset is checked with QEMU and actual machine, and does not guarantee maintenance and initialization. kexec and suspended are not initially targeted and disable in the validation configuration.

<a id="29-ビルド統合"></a>

### 2.9. Build Integration

Linux has built-in PCR integration, and has added IMA, securityfs and SHA-256. The initial configuration is SHA-256/ima-ng.

`scripts/build-linux-k3.sh` defconfig is reapply, so you can add the configuration enabled and reflected confirmation to the script without just manually changing the .config.

SM registers new sources and maintains existing external SM objects and OpenSBI link paths. Also checks the existing functions when PCR function is disabled.

Rebuild Keystone driver and validation module with the same kernel output after kernel update.

<a id="210-実装順序"></a>

### 2.10. Implementing Order

1. Latest HEADAGENTS.mdCheck the existing FID.
2. Set ABI and return value.
3. Implement SM SHA-256, PCR24, initialization, and omission control.
4. Connect GET_CAPS/EXTEND/READ to SBI.
5. Add Linux built-in PCR integration.
6. Change IMA initialization, digest, extend, and statication.
7. Implement backend selection, error recording, and abnormal status acquisition.
8. Update build settings and instructions.
9. K3 QEMU for private and recursive testing
10. Defining the trail and unverified range.
11. Check the startup route, protection settings, and PCR operation of the Jupiter2 real machine.

<a id="211-検証計画"></a>

### 2.11. Verification Plan

<a id="2111-sbi経路"></a>

#### 2nd SBI route

In the IMA-based launch, the actual SBI is called from the real Linux validation module.

| Test | RECRUIT |
|---|---|
| GET_CAPS | PCR number 24, SHA-256, 32 bytes |
| All initial values | PCR 0-23 Zero |
| 1 time, iteration extend | Matches with independent SHA-256 calculations |
| Independence | Unchanged except for specified PCR |
| boundary | 0 and 23 available |
| Default number | All PCR immutations after 24 or more |
| Unauthorized arguments | Determines the value of the reservation and the output length violation |
| Unauthorized output | SM fails to stop |
| RECRUIT | Requests from enclave |
| pcr-parallel extended | No change |
| PCR-parallel extension | Expectations for each PCR |
| read conflict | Full value of either before or after update |
| hart reopens | PCR Maintenance |
| New Startup | All PCR initialization |

The same PCR Parallel Test uses the same digest repeatedly, and the expectant value that does not depend on the order.

<a id="2112-ima統合"></a>

#### 2.11.2 IMA Integration

1. Check SBI selection by launching new.
2. Measure test files with PCR10’s limited policy.
3. GET binary measurement log.
4. Recalculation of the value of the template.
5. Recreated extensions as per PCR.
6. Enables SM read results.
7. Test the policy of PCR0, 23, etc.
8. Testing non-compliance with violation, overlapping control, non-reachable PCR and SBI.
9. Check the status of abnormality at failure.

The display method is not used unconditionally, and the template binary expression, the method of debug, and the statication are correctly processed. The measurement target is limited, and the new measurement is not included between the log collection and PCR read.

<a id="2113-回帰と証跡"></a>

#### 2.11.3 Recursion and trail

Check the existing IMA route when the existing ATE/RUN/STOP/RESUME/EXIT/DESTROY, random number, crypto function response range, PMP, multihart, and SBI backend disabled.

Do not substitute simulated SBI, PMP, and CSR tests in the integrated test according to AGENTS.md.`make -C verifications guest`、`make -C verifications kernel-modules`,`bash verifications/run-all.sh` is only in the system guest.

Creates a new build, QEMU, and actual machine success. If you find a new Keystone related issue, register to the existing bug register.

<a id="212-セキュリティ範囲"></a>

### 2.12. Security Range

Provided: Protecting direct rewriting from PCR status, SHA-256 extend of specified PCR, and consistency testing with log.

PCR/IMA alone does not guarantee: fullness of measurement by Linux, shortness of measurement after infringement, optional extend prevention, firmware authenticity, physical TPM resistance, signed remote proof, protection to all routes including actual DMA.
The signed remote validation is added with the Quote function, but the reliability depends on the AK user protection and validation policy of the authorization firmware.

PCR extend itself can be implemented independently from the secure boot. The condition that guarantees the authenticity of the actual Quote AK release and the firmware is handled by the AK management design in Section 9

<a id="213-成果物と受け入れ条件"></a>

### 2.13. Result and Acceptance Conditions

Result: SM implementation and SBI definition, Linux embedded linkage and IMA change, repeatable settings, real guest testing, log recalculation tools, build and start procedures, commit settings, deliverables, log execution, unverified matters.

Terms of Use:

1. Can operate 24 PCRs independently.
2. GET_CAPS returns PCR number 24.
3. You can specify PCR number by EXTEND and READ.
4. IMA log recalculation value and SM PCR match.
5. PCR is not changed due to fraudulent requests.
6. Presents the results of the recursive test of existing functions.
7. QEMU and the verification range of the actual machine are specified.

If the design change is required, the reason and the final specification should be reflected in this document.

<a id="3-処理経路"></a>

## 3. Process route

```text
Linux IMA測定 → PCR_EXTEND → OpenSBI/SMのSHA-256 PCR bank
                                       ↓ 同じlock下でsnapshot
検証者：challenge nonce＋PCR selection、登録済みAKと許可firmwareの情報
  ↓
Linux userspace Quote client
  ↓ 新規の限定ioctl
Linux組み込みKeystone PCR/Quote backend
  ↓ 新規host用SBI（数値FIDは実装時に割当て）
OpenSBI → SM Quote builder
  ├─ 保護PCR状態のatomic snapshot
  ├─ TPMS_ATTEST構築・SHA-256
  └─ AK provider：SM software署名 または secure service内署名
  ↓
TPM2B_ATTEST、TPMT_SIGNATURE、選択PCR snapshot、署名で結合された補足context
  ↓
検証者：構文・AK identity・nonce・context・署名・PCR digest・IMAログを照合
```

There is no API for degesting AK signature API or AK private key.
Inside AK provider `sign_digest` is only used for Quote which SM built.
In the method of requesting the signature after repeating PCR radar on Linux, it is not adopted because it cannot guarantee the Sync between PCR.

<a id="4-tpm構造とwire形式"></a>

## 4. TPM structure and wire format

The type name of TCG refers to the type of the specification. It does not send the C structure of static64 little-endian as it is.
All integers are big-endian. Variable length elements are sent only for the size declaration.
`sizeof(TPMS_ATTEST)` The whole, union, C padding is not wire length.

### 4.1 `TPM2B_ATTEST`

```text
UINT16 size                         # attestationDataだけの長さ
BYTE   attestationData[size]        # marshal(TPMS_ATTEST)
```

`TPMS_ATTEST` marshal in the following order:

| Fiction | Type/Value |
| --- | --- |
| magic | UINT32、`TPM_GENERATED_VALUE = 0xff544347` |
| type | UINT16、`TPM_ST_ATTEST_QUOTE = 0x8018` |
| qualifiedSigner | `TPM2B_NAME` AK Qualified Name |
| extraData | `TPM2B_DATA`, initial profile is 64 bytes. Nonce+context hash in Section 5 |
| clockInfo.clock | UINT64, profile dependent Clock. Volatile development profile is ms after SM start. Section 9.9 |
| clockInfo.resetCount | UINT32, volatile-dev 0. Protected-persistent is persisted in clause 9.7 |
| clockInfo.restartCount | UINT32, volatile-dev, 0. Reset/Restart event is defined in Section 9.7 |
| clockInfo.safe | 1 byte, No. in initial profile (0) |
| firmwareVersion | UINT64, managed firmware version value. Not to replace measuring hash |
| attested.quote.pcrSelect | `TPML_PCR_SELECTION` Fixed Bank format below |
| attested.quote.pcrDigest | `TPM2B_DIGEST` SHA-256 results below, size=32 |

Initial profile `TPML_PCR_SELECTION`：

```text
UINT32 count = 1
UINT16 hash = TPM_ALG_SHA256 (0x000b)
UINT8  sizeofSelect = 3
BYTE   pcrSelect[3]
```

PCR Power Supply `pcrSelect[n / 8]` bit `n % 8`. Example: PCR10 only `00 04 00`。
Defaults to the default profile, except for the empty sion, multiple banks, duplicate banks, and SHA-256.
The future bank addition raises the profile version and updates both implementation and validator.

```text
pcrDigest = SHA256(PCR[i0] || PCR[i1] || ... || PCR[ik])
  i0 < i1 < ... < ik、選択された各PCRは32 bytes
```

Select itself, PCR number, length prefix, not mixed to pcrDigest hash input.
When multiple banks are supported, TPML's bank order and PCR ascending order in bank are related, but v1 is only 1 bank.
Signing includes the expression itself `TPMS_ATTEST` Hanging throughout.

<a id="42-署名対象とtpmt_signature"></a>

### 4.2 Signed `TPMT_SIGNATURE`

```text
M = marshal(TPMS_ATTEST)
D = SHA256(M)
(R, S) = ECDSA_P256_Sign(AK_private, D)
```

Signing targets `TPM2B_ATTEST.attestationData`'size bytes'.
**SHA-256 is not doubled, not including the outer UINT16 size.**
Distinguished the API to receive messages from cicito-library and the API to receive them.

`TPMT_SIGNATURE` Wire Format:

```text
UINT16 sigAlg = TPM_ALG_ECDSA (0x0018)
UINT16 signature.ecdsa.hash = TPM_ALG_SHA256 (0x000b)
UINT16 signatureR.size = 32
BYTE   signatureR.buffer[32]       # unsigned big-endian R
UINT16 signatureS.size = 32
BYTE   signatureS.buffer[32]       # unsigned big-endian S
```

32-byte R/S, 72 bytes.`R||S` Not only
The general purpose parser of the validator can be used for short unsigned expressions allowed by TPM, but the file is generated by 32 bytes.
If R/S is 0 or curve order or higher, deny it. For validation library that requires ASN.1 DER
Convert the first zero and the sign bit correctly and do not confuse DER with TPMT_SIGNATURE.
low-S normalization is not required. ECDSA nonce is a candidate for RFC 6-sampling route of crypto-library,
Provides the necessary random number for side-channel counter-controls from the provider that meets the cryptographic quality.

QN=34, extraData=64, so `TPMS_ATTEST` bytes,
`TPM2B_ATTEST`'''.'''''.'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
General parser does not determine these values as fixed lengths for all TPM structures.

<a id="5-nonce補足contextpcr-snapshotの結合"></a>

## 5. nonce, supplemental context, PCR snapshot binding

challenge is a 32-byte nonce generated by the validator. It is not recycled and manages the issuance time and expiration date on the verifier side.
To combine the request context to the quote itself, fix the extraData to the next 64 bytes.

```text
extraData = nonce[32] || SHA256(marshal(keystone_quote_context_v1))[32]
```

The regular format of the supplement context is also big-endian, without padding, fixed order.

| RECRUIT | Length・Contents |
| --- | --- |
| domain | 16 bytes、ASCII `KEYSTONE-QUOTE-1` bytes(NUL) |
| context_version | UINT32、1 |
| profile_id | UINT32, software-PCR/ECDSA-P256/SHA256 profile management value |
| provider_class | UINT32, unavailable/qemu-dev/SM wrapped-key/secure-service |
| boot_id | 32 bytes, SM-start epoch identifier |
| pcr_update_counter | UINT64, the number of PCR extend successes. When overflow, update/Quote fails. |
| flags | UINT32, SM PCR abnormal l sampling etc. Unknown bit rejected |
| ak_generation | UINT64, the generation of key ro. Not just nonce |
| firmware_hash_alg | UINT16, SHA-256 |
| firmware_hash | 32 bytes, hash in the immutable measurement range of defined OpenSBI/SM |
| persistent_state_epoch | 32 bytes, provisioning, and the persistent state of epoch. volatile-dev is unsupported |
| durability_class | UINT32, volatile/file-dev/protected-persistent |
| nv_index | Fixed NV counter index to UINT32, Quote |
| nv_initialized | 1 byte, NV counter initialized? |
| nv_counter_value | UINT64, the durable value at snapshot. It is different from the valid value when uninitialized. |

This context v1 is a draft that is not implemented, and this time we added a field for accounter. It is not a modification of existing distributed ABI.
In the profile that does not return the permanent counter, it does not explicitly indicate the response, and does not make 0 as a real NV counter proof.
domain byte, each enum value, the linker section to measure and the length prefix is ABI header and the generator tool.
Uniquely defined and add fixed values to the specification at the start of implementation. Do not sign any Linux declaration hash.
The firmware measurement computes the measurement range except mutable data with collid init and matches with the public manifest.
The hash calculation does not guarantee the trueness of the secure boot or the measurement value. It also requires the key release condition of clause 9.

boot_id generates a reliable entropy in the actual machine profile and changes it by restart.
qemu-dev is not a real aircraft warranty.
clock converts OpenSBI timer and verifiedfr.
In the initial volatile-dev, safe=0 does not have a permanent reset/restart counter. The preserving contract for protected-persistent is defined in clause 9.7-9.10.
Any profile will be determined by nonce and will not be rebooted by clock.

SM fits the selection PCR, update counter, abnormal l, boot_id, etc. into the same snapshot.
The validator returns the PCR value to the supplement response, and confirms that the digest of the value matches the signed pcrDigest.
This avoids conflict with the PCR_READ value after Quote.

IMA measurement failure connects with an abnormal l-flute of existing PCR design. SM observed failure and declaration from Linux
The failed l-series design is not clear from Linux.
However, SM can not be detected until malicious kernel omits measurement and abnormal declaration.

<a id="6-akの公開領域name登録"></a>

## 6. AK Public Area, Name, Registration

AK is a P-256 signature key dedicated to Quote. It does not use the existing SM Ed25519 private key and sealing key as it is.
Publish Information `TPM2B_PUBLIC` Add the TPM parser and the external validation library.

Default `TPMT_PUBLIC` Application:

- type=`TPM_ALG_ECC (0x0023)`、nameAlg=`TPM_ALG_SHA256`。
- objectAttributes=`signEncrypt | userWithAuth`(0x00040040), authPolicy is empty.
- fixedTPM, fixedParent, restricted, and sensitiveDataOrigin are not set.
- symmetric=`TPM_ALG_NULL`、scheme=`ECDSA/SHA256`、curveID=`TPM_ECC_NIST_P256 (0x0003)`、kdf=`TPM_ALG_NULL`。
- Unique is the P-256 public point X/Y. Each TPM2B_ECC_PARAMETER is emitted by a big-endian of 32 bytes.

This definition publicArea is 88 bytes, the outer TPM2B_PUB value is 90 bytes.
userWithAuth does not mean that it provides TPM session implementation here, but the use permission of software service is
ioctl/SM/secure provider access control.
This publicArea is not guaranteed to make the same key.

```text
Name(AK) = BE16(TPM_ALG_SHA256) || SHA256(marshal(TPMT_PUBLIC))
```

v1 explicitly defines the namespace of the primary under the software owner hierarchy.
owner hierarchy `TPM_RH_OWNER = 0x40000001`) ,

```text
QualifiedName(AK) = BE16(TPM_ALG_SHA256) || SHA256(BE32(TPM_RH_OWNER) || Name(AK))
```

''', '', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', '', ', ', ', ', ', ', ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
Do not copy the name to qualifiedSigner. If you change the parent key hierarchy, do not calculate QN.
This is the singing convention of software hierarchy, and does not mean the actual TPM owner hierarchy/EK certificate.

Verifiers are AK public key, publicArea/Name/QN, provider class, permitfirmware, physical identification and key generation
tie up with the initial registration. The public key included with Quote is not unconditionally credited.
The initial stage is a pin method that registers with the route that the administrator has authenticated. In the product, certificates by provisioning CA, etc.
Design separately and verify the source, application, expiration date, and expiration. Distribute to the EK certificate of physical TPM.

<a id="7-sbiとlinux-api"></a>

## 7. SBI and Linux APIs

Keystone EID for Existing Hosting `0x08424b45` Add the following Spbolic features to:
The FID of PCR operation of Section 2.5 is not confirmed, so it does not use 2001-2006, 3002, 4000, and 4900 for verification.
The number is duplicate search and finalization when implementing PCR/Quote together.

| RECRUIT | RECRUIT |
| --- | --- |
| PCR_GET_CAPS／PCR_EXTEND／PCR_READ | PCR operation in Section 2.5. Use banks common with Quote |
| NV_COUNTER_GET_CAPS/READ/INC. | Section 9.8. Persistent value different from PCR update counter |
| PCR_ : 'FAILED' | 2.7.4. Set-only to SM. ABI fixed before implementation |
| QUOTE_GET_CAPS | ABI/profile, algorithm, maximum length, and provisioner ready state |
| QUOTE_GET_AK_PUBLIC | Returns public key, name/QN, and registration public metadata. |
| PCR_QUOTE | SM itself generates Quote from nonce and sion |

PCR_QU : '64 ABI': 'a0=request' S-mode VA, 'a1=request bytes',
a2=response S-mode VA, a3=response capacity, a4/a5=0.
A0 keystone status, the same as the existing SM, and the real response length at success, is added to a1.
Convert to errno on Linux layer. Distinguished unsupported, arguable, copy failure, provider, and busy.

request has version, bytes, nonce_len=32, nonce, 1 bank, static, fixed NV index, and reservation value.
NV non-compliant profile accepts unsupported specifications and does not fetch values. Verifiers also match the NV index required as with Verion.
C ABI defines fixed width integer and explicit padding, length limit. ABI is different from wire TPM integer.
The response is a fixed header + length and is blob of the following. Each TPM blob is wire format of the fourth section.

1. marshal(TPM2B_ATTEST)
2. marshal(TPMT_SIGNATURE)
3. regexp
4. PCR snapshot corresponding to selection

The outer header has version, total bytes, and each blob length, and checks the total, overflow, and upper limits.
The initial max PCR snapshot is 24×32=768 bytes. The maximum request limit is 256, the maximum limit is 2048 bytes.
statically inspect the maximum value after the final ABI definition. Small output capacity is refused before signing.
The required length query can be calculated from GET_CAPS, and the result is not assembled by obtaining PCR at a different time.

Linux S-mode is allowed only.
Initial operation, only administrators use. Use kernel buffer instead of passing the user VA directly to SM.
You can not limit malicious callers in the same kernel to IMA daemon with the SBI number.

<a id="8-排他copyエラーlibrary"></a>

## 8. omission, copy, error, library

Processing order: copy request to SM → bounded Quote workspace →
Snapshot → Lock Unlock → Context/TPM marshal → hash/sign → Complete the response in SM → copy out.
Do not reread the caller request after copy. Use the SM copyed input even if the output is overlapped as input.

Does not sign PCR lock, wait for random numbers, hold it in secure RPC, S-mode copy.
separating from security_lock/workspace of existing 3002/3003, and not overwrite existing report in conflict.
Initial implementation is fixed number workspace and try reservation, busy at depletion.
Don’t wait for the OP-TEE/processor response. Include the RPC’s deadlock, timeout, and retransmission in the provider contract.

Copy uses the existing OpenSBI 's '' '' '' '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ''' ' ' '' ' ' ' ' '
Do not use the existing 3002 EPM PA dedicated copy unconditionally.
caller does not use failure responses because copy out failure can write some outputs.
Quote does not update PCR, so it does not change PCR value by copy failure or signature failure, and it clears the middle value of workspace and secret.

Source survey failed to check P-256/ECDSA/SHA-256 reusable implementation on OpenSBI.
Existing SM is an Ed25519, SHA3, and SHAF-SHA3 system. It can not be used as TPM SHA-256/ECDSA.
SHA-256 introduces a common implementation with PCR. For P-256/ECDSA, HMAC-SHA256/RFC6,
Use the maintained C library (the primary candidate Mbed TLS maintenance target) in the minimum configuration.
Fix Groonga/commit, license, advisory, constant time, Groonga64 ABI, heap/stack limit before implementation.
We don't create new ECC operations. We will not respond to actual machines that cannot be used by the provider.
qemu-dev and timestamp/counter keys are not automatically fallback.

<a id="9-jupiter2のakcounterとpersistent-storage管理"></a>

## 9. Jupiter2 AK・counter and persistent storage management

The following list includes general candidate investigations. Currently, the target is not OP-TEE,
This is a configuration that leads the eFuse-derived HUK in M-mode and stores the encryption AK to SPI NOR.
RECRUIT[AK Management Design](jupiter2-ak-management.md)。
SPI NOR A/B is a development baseline, and rollback resistance storage is demonstrated as a different product requirement.
The persistence and rollback requirements of counter/Clock are not omitted by the AK fixed assumption.

<a id="91-現時点で分かっていること"></a>

### 9.1 What we know at this time

[Existing Hardware Survey](../../hardware/jupiter2/jupiter2-hardware-compatibility.md), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
[WTM/OP-TEE](jupiter2-security-engine-rng.md)WTM RNG Vendor driver for K3,
OP-TEE platform, TE200, etc.
The above-mentioned datasheet contains eFuse and 256-bit NV Counter (Sep. 9).
, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,**P-256 non-exportable key slot, device-unique, 4K API, secure storage, RPMB key,
AK signing RPC is not confirmed to be available on Jupiter2 actual machine.**

WTM RNG, Crypto Engine, Independent Secure CPU, RT24 Management Core, OP-TEE trusted domain on AP
Not treated as the same thing. The reason why RNG is able to permanently store private keys is explained.
OpenSBI MPXY has OP-TEE dispatcher, but it is not the only AK service.

<a id="92-管理方式の比較"></a>

### 9.2 Comparison of management methods

| RECRUIT | Normal Private Key | Permanent storage | RECRUIT |
| --- | --- | --- | --- |
| QEMU development seed | SM RAM. Available from development firmware/seed | seed for host development | for implementation verification. Not used for proof of confidentiality and identity of actual equipment |
| SM Volatile Key | PMP-protected SMRAM | } else { | AK changes with reboot. Only for testing and session, not suitable for fixed AK registration |
| AK wowed with the slogan | Retry to SM RAM when signing | eMMC, etc. only AAD encryption blob | Realistic candidates for the actual aircraft. Check out the non-export property of the Huk, secure boot, and rollback protection |
| derives AK from the MK | SM RAM or in safe derive service | Propellers and Propellers | blob is not required but identity is required when updating ro- and firmware. P-256 scalar is the correct lead is library |
| AK non-exportable in secure processor | In the processor/key engine, the private key is not placed on SM. | slot/secure NVM | Long-term candidates. However, actual API/P-256 support/call control is not confirmed |
| OP-TEE trusted service | Use non-exportable engine inside or out of OP-TEE | RPMB with authentication and rollback protection if possible | Candidates for using OP-TEE in products. Must demonstrate trusted domain/PMP coexistence and storage backend |

AK of plain text is not used to store only rootfs, DT, 9p shares, boot arguments, and Linux keyring.
SM RAM PMP protection is also DMA, debug port, malicious M-mode firmware, residual after power off, etc.
It is not possible to prevent it automatically. It evaluates the actual DMA/IOPMP, debug lifecycle, and seure boot separately.

<a id="93-推奨する段階とprovider境界"></a>

### 9.3 Recommended Stages and Provider Boundaries

1. **QEMU**: Use independent qemu-dev AK to confirm wire compatibility, validator, and abnormality.
2. **Jupiter2**: First check the existence and use rights of non-exportable P-256 signature service.
3. Available**Secure Service**SM only keeps key handle and public information.
4. If you can use HK/secure storage even if it is impossible**RAM Signing**to be a real machine candidate.
5. If neither can be demonstrated, the persistent trusted AK of the actual machine will be unsupported.
   No volatile keys are displayed in the permanent identity for the product.

Internal provider `get_public_identity`、`sign_quote_digest`、`get_health`,
The public identity is consistent with TPMT_PUB, 4/Name/QN. Key handle is not switched to any key specified in Linux.
Each provider is internally inspected with a public key that supports the signature result and does not respond successfully when failing.
AK generation, import, and ro, are dedicated to provisioning, and should not be called from PCR_QU.

If you can call the same AK on Linux, just by "signing any given digest"
You can create a quiote of fake PCR. It is not solved by making key non-exportable.
Provides SM-specific authorization routes, mailbox/MMIO ownership, and application limitations.
In the configuration that the processor does not own PCR, the processor also trusts the SM Quote building and snapshot.
This is not explained as an independent attester that does not require SM.

<a id="94-huk-wrap方式の具体案"></a>

### 9.4: The concrete design of the K-series method

- Create P-256 AK from entropy, which is reliable in initial provisioning.
- Causes the derive service to derive the quote key.
- AK encrypts with AAD, and is a device identity, profile, public name, key generation, and blob version.
  tie to the data and save it to eMMC etc. Make sure that the blob of the another machine cannot be decrypted.
- boot only the approved SM is installed on the unw and only the PMP protection RAM is stored or signed.
  Stack, log, panic dump, and usually don't leave plain text on Linux memory.
- Separate the alteration detection and rollback prevention of encryption blob. Restore old blob/key generations is demonstrated RPMB or
  Secure monotonic state, restricts the validator's generation/expiration policy.
- If you have no secure boot and anti-rollback, the attacker will launch the modified M-mode firmware
  You can use the service. You can't use Trusted Quote by having a Huk.

If you want to lead the scalar, you can not just modify the mod value of the digest.
Adopt standard key-induction, range inspection, and sintering separation. Do not mix or implicit switch with w-in method.
Uses independent use label and generation from existing Keystone Ed25519/sealing.

<a id="95-実機で確認したい情報"></a>

### 9.5 Information you want to check with the actual machine

- SoC security manual and bender API: key slot, P-256/ECDSA, HK/KDF, signature, zeroize, permission setting.
- BootROM→firmware authentication, debug disabled, anti-rollback actual settings and verified images.
- TE200/WTM/RT24/OP-TEE
- Firewall/PMP/IOPMP configuration that indicates that Linux is not accessible directly to key engine and signature service.
- OP-TEE’s HUK acquisition and security storage backend, eMMC RPMB provisioning, authentication and rewriting resistance.
- result of reboot, power disconnection, firmware update, key ro, expire, and blob copy to other board after key generation.
- cito entropy health and failure-time behavior, signature throughput, maximum response time, key state after timeout.

No need to provide the confidential key itself. Increase confidence in API specifications, public settings, public keys, and test results.

<a id="96-tpmのcounterを区別する"></a>

### 9.6 Distinguished TPM counter

The value of the accounter and its persistent provider is used for this implementation. The following values differ from the application and the life span.

| } else { | Width | Lifetime and update | Quote |
| --- | --- | --- | --- |
| `pcr_update_counter` | 64 bit (original design) | Increased by the success of extension in the same SM startup. 0 with colld init with PCR | Context. Not a permanent NV counter |
| `TPMS_CLOCK_INFO.resetCount` | 32 bit | TPM Reset-equivalent lifetime of firmware | TPMS_ATTEST includes as standard fields |
| `TPMS_CLOCK_INFO.restartCount` | 32 bit | Counts TPM Restart and other specified events within the same Reset period. 0 | s |
| `TPMS_CLOCK_INFO.clock` | 64 bit、ms | Clock based on time on power. Must be treated with persistent checkpoint and safe. | Same. I don't use Linux time to write freely |
| NV counter | 64 bit、8 octets | `TPM_NT_COUNTER` Corresinate. Updates with approved IN-Someth and keeps power off | Normal Quote has no standard fields. |
| storage generation | backend | Internal rollback detection value increased per save transaction | NV counter value of TPM, not identical to RPMB write counter |

TPM2 NV counter is a 8-byte NV index that updates in TPM2_NV_Increment,
"All counters in TPM are NV counter".
reset/restart is used to match the transition of the TCG version of Reset/Restart/Resume and Startup/Shutdown.
This service does not implement full TPM command lifecycle, and explicitly indicates the corresponding subset and unresponsive operation.

<a id="97-対応profileとlifecycle"></a>

### 9.7 Compatible profile and lifecycle

| profile | ACTIVITIES | Acceptedpolicy |
| --- | --- | --- |
| `volatile-dev` | PCR and in-star counter only.reset/restart=0,safe=NO. Persistent NV API is not supported | for development. Do not guarantee the monotonization over restart |
| `file-dev` | Reboot and power off recovery can be done with the state file of the development host. Snapshot rewind can be done even with the authentication record | QEMU validation. Distinguished from the hardware-protected value |
| `protected-persistent` | Save the reset/restart/NV status with a provider that demonstrates authentication, durable commit and denied old state | The actual machine's goal. If you do not meet the requirements, you will not be able to name this profile. |

"counter=0" in the existing "initial profile remains as a volatile-dev specification,
extends the target of persistent counter to protected-persistent.
Publish with the target context and GET_CAPS. Do not automatically fallback to volatile values when the storage is untuned.

Initial lifecycle of protected-persistent:

1. Verify the pre-provisioned record and protected anchor. Normally, even if the record disappears in boot, it will not create a new zero state.
2. Defining the full firmware reinitialization of cold/warm as the Reset equivalent of this software profile.
   Increase resetCount to 1 and commit the record to restartCount=0, then make Quote/NV API ready.
3. neither hart nor hart nor hart nor hart.
4. Restart/Resume, kexec, and suspend are not supported.
   In the future, we will update the restartCount etc. according to the transition table of TCG, and it will not be replaced by Linux restart detection.
5. 32-bit counter and generation overflow are detected and service stop.
6. TPM2_Clear or factory reset are not normally released to Linux. Provisioning required is another authorization route,
   The new ownership/state epoch is added to the validator. AK rotation does not initialize the account.

It is another thing to make PCR to 0 with cold init and set the persistence counter to 0.
Quote only adds a durable account state that has been published to RAM at that time.

If the provider can only be used after the OP-TEE, etc. start, the SM collid init can be stopped waiting for I/O.
PCR is initialized independently and protected Quote/NV remains NOT_READY.
Once you have passed the provider's authentication and account commit, you can only pass the ready.
boot transition uses the SM generation boot_id, and the same transition commited record in the reload after the response loss
If you can confirm, it will not double increment. Use new transition ID in new firmware boot.

<a id="98-nv-counter-apiと署名への結合"></a>

### 9.8 NV counter API and signature binding

The initial implementation is only a few 64-bit counter index fixed by provisioning, and no NV area is available.
The entire NV_DefineSpace/NV_Unde, Unde, and TPM session/authorization protocol are not applicable.
Determination of static index, identifier, and authorization policy is fixed with Q0.

| New Spbolic SBI | RECRUIT |
| --- | --- |
| NV_COUNTER_GET_CAPS | index count, 64-bit width, initialization state, durability/rollback protection class, rate limit |
| NV_COUNTER_READ | a0=index, a1~a5=0.a0=status, a1=current value when succeeding |
| NV_COUNTER_INCREMENT | a0=index, a1~a5=0. After confirming authorization, overflow, storage, and then commit to a0=success, a1=new value |

The number FID is assigned to the host range with PCR/Quote. The terms of SM/enclave/Linux errno are the same as in clause 7.
Linux interface for management is normally approved separately from Quote acquisition, and does not consume life with unlimited increment.
SBI cannot identify malicious kernel caller within the same S-mode, so it is not guaranteed to be approved by ioctl only.
In the actual machine provider, only SM is allowed to write and specify the availability limit for the kernel.

Based on the initialization rules of TPM reference, the READ of uninitialized index is uninitialized error, and the first INSTMENT is
Initialize and increase the global high-water mark.
The global high-water mark and the initialization state of each index are saved in the same transaction.
The index recreation does not make the design to return to the previous value. The maximum value returns the overflow and does not let w pass.
TPM2 command packet or TPM_RC are not used as a SBI ABI.

INCREMENT succeed means the completion of commit that can recover new values after power failure, not the RAM update completion.
When timeout or loss of response, it can be unclear result, so it is not resent. Even if you check the condition with READ,
If you have other caller simultaneous increment, you can not determine your own request success.
If necessary, add duplicates with a persistent request-id in future version, but do not promise to reactly-once in current ABI.
NV counter does not use the checkpoint method of the lock, and commits it for each success increment.

TPM Quote is PCR certification and NV counter `TPMS_QUOTE_INFO.pcrDigest` Don't mix.
This profile is a supplemental context.`persistent_state_epoch`、`durability_class`、`nv_index`、
`nv_initialized`、`nv_counter_value` Add and sign through the context hash in the extraData section of Section 5.
This is a keystone-specific binding, not called the standard TPM2_NV_Certify implementation.
If you need a standard independent NV certification, implement TPM_ST_ATTEST_NV and TPMS_NV_C, 4IFY_INFO at a different stage.

<a id="99-clockの永続化とsafe"></a>

### 9.9 Clock Standing and safe

Clock is a separate object from NV counter and RTC. It cannot guarantee monotonization only by holding the battery of Linux wall-clock and RTC.
TPM,Clock to have powered-time,cyclic NV reflection,Reset/Restart,safe regulations,
"Save ms per boot" is not compatible with full TPM Clock.

The initial protected-persistent profile does not allow the public to re-publish the lock value,
Use the lock reservation limit to permanent record.

1. boot: The last durable reservation limit is the new base, and you can check the lock after committing the new limit.
2. The Clock is a ms of the verified monotonic timer of base+SM. Before the scope is exceeded, the following reservation limit is commit.
3. After power is turned off, the number of unuse is thrown away and the number of reservations is higher than the previous time. Time is jumped to the previous time.
4. Stops the release of new secure block value when commit failure, timer reverse, and overflow.

This is a software monotonic-clock profile that does not carry out every ms,
It does not mean that the TPM Clock is implemented in full condition with the actual power transmission time.
The width, the frequency of writing, and the timebase are fixed in conjunction with the durability of the provider.
safe keeps NO in initial implementation. YES can not be rewinded, multiple hart,
Only the profile that has been verified when the TCG safe condition is met on all routes of power failure.
Both nonce freshness and this counter/Clock inspection.

<a id="910-persistent-storage-providerと電源断transaction"></a>

### 9.10 Smart storage provider and power interruption

SM does not design directly to Linux filesystem. Separate common providers with the following contracts:

- `load_verified_state()`:Record device binding, authentication, version, generation and protected anchor.
- `commit_state(expected_generation, new_record)`: Multiple writers are serialized and fulfilled with durability and old state rejection.
- `get_storage_caps()`:Publish media, authentication, anti-replay, staticity, durability/remaining, maximum response time.
- Only provisioning can create new epoch. Normal processing cannot be erase/reset/delete.

record: format/version/length, device identity, state epoch, AK generation, storage generation,
resetCount,restartCount,Clock reservation limit,NV counter value/initialization status/global high-water mark,
Includes lifecycle, last boot transition ID and authentication tag. The public account value is not necessarily required encryption, but
AK blob requires no encryption.

If the protected storage guarantees the static replacement of the record unit, use it.
A/B journal and protected anchor.

1. Check old generation and check new record to inactive slot.
2. Complete the durable flush/readback and confirm the digest of the record.
3. commit the supported anchor generation and record digest.
4. After that, I will be able to release the RAM to caller. I will recover the old slot later.

When it is recovered, only the exact record that anchor points. If you just select the maximum ssperence of the candidate,
Prevents both slots from being attacked back to old regular data. The candidate before anchor update is treated as uncommit.
If anchor is not supported, it will not fallback to old record and will not be stored.
Even if it is record with MAC, the normal record of the past passes through MAC verification, so MAC alone is not anti-rollback.

''', '', '', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ''''''''''', ', ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
It is not possible to meet it as it is. It is necessary to confirm the two-phase commit and power failure recovery.
blob and AK generation are connected to the same protection state, and only counter is not accepted the old state only.

mutex for NV update is separated from the signature workspace/PCR spinlock. The PCR lock is not included in the storage I/O.
Get PCR snapshot lock for a short time after commit and release the durable counter cache on RAM.
Quote copy PCR/counter/srugs simultaneously on that lock, even if there is a subsequent update while signing
snapshot is a single legal point. The same number of values between the storage and TPM is not limited.

<a id="911-jupiter2でどの媒体を使うか"></a>

### 9.11 Which media do you use in Jupiter2?

**"Jupiter2 does not have persistent storage/non-volatile counter"**
Identify the basis and the conditions that I have not yet confirmed.

| RECRUIT | Verified grounds | Problems left for counter |
| --- | --- | --- |
| SPI NOR | Logs on the board provided `d420c000.spi` MTD partition of bootinfo/fsbl/env/esos/opensbi/uboot. Terminal border 0x800000 | Normally rewritten flash. No dedicated free space, durability, power-fail atomicity, Linux, or external rewritten protection. |
| K3 eFuse/NV Counter | datasheet 2.8.3 and manual 5.3. In K3 U-Boot, ARCN-NS 224 bit+ARCN-Sec 32 bit of bank 5. General eFuse write is OR burn to existing value. | It is used as a method to consume inverted bits. 1-stage = 1-bit is up to 224/32-stage, but it is not confirmed that the official decoder, 1-stage consumption, residual amount, bank 5 update API, power disconnection operation is not confirmed. |
| eMMC RPMB | K3 datasheet is eMMC 5.1 controller | board/Unchecked eMMC, model number, RPMB capacity, key provisioning, and secure routes on actual machines. |
| NVMe/Regular file | Save state files in general persistent media | Don't remove or restore past snapshots from OS alone. Use with either developed or protected anchor |
| OP-TEE secure storage | K3 OP-TEE platform exists, and eFuse/HUK related settings are available | Ree-FS and RPMB are distinguished. You need to check actual backend, genuine HK, authorization, and rollback guarantees. |
| External TPM/secure element | No implementation confirmation on this board at this time | Bus connection, driver, and provisioning are required. Options for sending a sufficient built-in provider |

In addition, NV Counter was confirmed with anti-rollback resources for eFuse bank 5’s firmware image.
Details and bases[storage survey 5](jupiter2-persistent-storage-investigation.md)to record.
Not to be designed to consume each boot, NV_IN, and Clock checkpoint.
Even if it is low frequency anchor, confirm the ownership of the official encoded, update API, residual amount, and existing boot chain, and decide whether the acquisition is.
For the rewritten authentication storage for TPM counter, prioritize the available eMMC RPMB/secure service.

RPMB internal write counter is generally used for order management of certificates, not the NV counter itself of TPM.
To proceed with writing of another user such as OP-TEE, do not directly correspond to TPM counter.
In the shared RPMB, the provider will not pass all writers and RPMB keys to Linux.

Linux userspace can be used to transfer the authentication frame, but you can do Linux to dourable commit
The only witness. The response deterioration DoS remains. In the usual file backend, the same AK remains
cannot guarantee that you can not return to old accounter. High-water recording of external verifiers is a substitute,
not substitute for local monotonic storage equivalent to TPM that runs on offline.

K3 OP-TEE conf.mk `CFG_TE200_USE_DUMMY_OTP ?= y`、
`CFG_K3_HUK_ALLOW_UNFUSED ?= y` blas fuse public development
There is a description. These existences are not proof that the actual HUK is provisioned or kept confidential.
The main profile defines the development fallback and verifies the selected profiler.

The installation storage list,`/proc/mtd` eMMC model and RPMB read-only ability information,
OP-TEE build configuration, public API specification, K3 NV Counter programing manual, remaining updateable times,
secure boot/debug lifecycle setting. No need to disclose private key or programing invalidity of eFuse/RPMB key.

<a id="912-counterstorageの実装試験"></a>

### 9.12 Implementing and testing counter/storage

Step by step in counter implementation and AK/Quote implementation, and check the following in QEMU real Linux → OpenSBI → SM path.

- file-dev checks the value after complete stop and restart of QEMU as well as process restart in backend.
- , initial IN-IN-STANDMENT, iteration increment, same/separate index conflict, refusal, overflow, rate limit.
- reset/restart support subset, secondary hart initialization, NV value immutation with AK rotation.
- ignition, entrants guest at each boundary of write, flush, anchor commit, RAM publish, and response,
  Don’t miss the successful NV feature. It also distinguishes the result from loss of response.
- Normal boots to record record record missing, alteration, old authentication record, separate board blob, old key blob.
- protected anchor and rewind only journal, unmatched by anchor/media, fail closed.
- Clock reservation upper limit update and power off, timebase reverse line, safe=NO, counter and PCR snapshot match.
- Verify the permanent counter/context, reuse the same nonce as the old Quote, and the signed abnormal css.
- storage I/O vs PCR_EXTEND/QU: 3/3002/3003, timeout, busy, write life/remaining amount/key state

QEMU file delegates protection to host. To host that can return the entire file and model together
It is not possible to prove anti-rollback. The durability of the actual storage, the refractoryness of RPMB/eFuse, and
The security privilege of the actual machine is separately verified by the Jupiter2 actual machine. There is no PASS record of the counter test at this time.

<a id="10-検証者の手順"></a>

## 10. Verifier Procedures

1. Check the boundary between the response length and each blob and unmarshal the TPM type. You can use trailing bytes, size violations, and unknown profile.
2. Consolidate the registered AK public information, Name/QN, signature method, and provider class.
3. magic, type, SHA-256 bank, check the serosion that matches the request.
4. Check that the nonce of extraData matches the unusable challenge and that the context hash matches the recalculation value from the supplement context.
5. Check ECDSA signature for SHA-256 of attestationData except TPM2B outer size.
6. hash the returned PCR snapshot in the order of the provision and disable the signed pcrDigest.
7. Determines the limitation of firmware measurement, key generation, abnormal sigs, and software clock with policy.
8. Replay the prefix of IMA binary log for each PCR and search for prefix matching snapshot at Quote.
   Since quote and log acquisition are not concurrent, it is not judged that it is counterfeit only by the presence of subsequent enter.
9. Make nonce consumed. Don’t add PCR content just by signing correctly.

`tpm2_checkquote` TPMS_ATTEST is the TPMS_ATTEST itself,
Check the TPM2B with the outer size or which format PCR file is.
The basic or above is validation of independent signatures by unmarshal and OpenSSL by the tss MU.
The entire command that requires TCTI or TPM handle is not working as it is.

<a id="11-実装順序と検証計画"></a>

## 11. Implementing Order and Verification Plan

| TEAM | Work and Completion Conditions |
| --- | --- |
| Q0 | Fixed PCR/Quote/NV counter FID, context/response ABI, profile/lifecycle, storage provider contract, enum, measurement range, library version |
| Q1 | Implemented PCR24/SHA-256, GET_CAPS/EXTEND/READ, Linux built-in backend and IMA linkage, and abnormal declaration according to Section 2.11. |
| Q1-NV | Implement and verify counter record, READ/INSTMENT, reset/restart, Clock reservation, file-dev/journal backend, storage capability and abnormal recovery |
| Q2 | C marshal/unmarshal、AK public/Name/QN、Quote builder、qemu-dev ECDSA provider |
| Q3 | Linux ioctl and C client, SBI reception, external validator, independent parser/signature verification |
| Q4 | QEMU: Normal, abnormal, conflict, and failure injection and existing 3002/3003 recursive |
| Q5 | Jupiter2 AK and persistent storage provider selection, eFuse NV Counter/RPMB specification confirmation, provisioning/storage/ro , actual machine breaking, rollback, durability verification |

Configuration:`sm/src/pcr/`、`sm/src/quote/`、`sdk/include/shared/quote_abi.h`、
Linux built-in backend, C client/verification `verifications/quote/` RECRUIT
RECRUIT[Aberration System](keystone-abnormal-concurrency-verification-plan.md)Adding feature pairs to the
This document does not handle any existing unexpired tests or product failures.

Details and acceptance conditions for PCR and IMA alone can be checked in Section 2.11 and Section 2.13. The following are required tests for Quote additional:

- All PCR/Single PCR/PCR0, 4/Multiple PCR, SHA-256, marshal and byte order.
- Read TPM2B_ATTEST, TPMS_ATTEST, TPMT_SIGNATURE, and TPM2B_PUB values in tpm2-tss MU.
- challenge32+context hash32,replay,error AK,error QN,error Verion,report/context/PCR modified.
- ECDSA R/S, DER conversion, curve point inspection, size boundary, unknown algorithm, double hash and outer size commutation detection.
- PCR_EXTEND vs QU: Linearized to single point snapshot, matching PCR and counter/context.
- Simultaneous QU, 3002/3003 vs QU, RNG, workspace depletion, secure RPC timeout, copy failure.
- Irregular PCR failure, partial output is not treated successfully, and does not log key or secret intermediates.
- Sstc on/off, multiple hart, Linux → OpenSBI → SM route. It is not ground for passing the simulated SM/PMP.
- Real-machine key non-exportability, signature authority from Linux, separate body blob, old key rollback, update/ro.

Current Results:**Only design review. There is no PCR, accounter, IMA cooperation, Quote implementation, and test PASS record.**

<a id="12-参照"></a>

## 12. RECRUIT

- [TCG TPM 2.0 Library Specification](https://trustedcomputinggroup.org/resource/tpm-library-specification/):Part 2 Structures (TPMS_ATTEST, TPMS_QU, TPMT_SIGNATURE, Name), Part 3 Commands (TPM2_Quote). Fix the adoption revision when implementing.
- [tpm2-tss type definition](https://github.com/tpm2-software/tpm2-tss/blob/master/include/tss2/tss2_tpm2_types.h):2026-11-10. The standard is TCG specification, and when validation, it is fixed to commit of tpm2-tss.
- [tpm2_checkquote](https://tpm2-tools.readthedocs.io/en/latest/man/tpm2_checkquote.1/):file format and algorithm version.
- Details of PCR/IMA are described in Section 2 of this book.[Contact Us](../../com/keystone-pcr-ima-design.md)as retention.[crypto ABI](../../keystone/sdk/include/shared/crypto_abi.h)。
- [Jupiter2 WTM/OP-TEE](jupiter2-security-engine-rng.md)、[SBI 3003 provider design](keystone-sbi-3003-plan.md)。
- [K3 OP-TEE platform](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/platform_config.h)、[OpenSBI MPXY dispatcher](../../opensbi/lib/utils/mpxy/fdt_mpxy_opteed.c)。

- [K3 datasheet](https://github.com/spacemit-com/docs-chip/blob/3ea42a6af47f2595428e2870122829dc5e8fc856/en/key_stone/k3/k3_docs/k3_ds.md): 256-bit NV Counter and eFuse in Count 2.2.3, Count 2.2.4. Fixed commit and contents hash are stored in the following survey record.
- [Jupiter2](jupiter2-persistent-storage-investigation.md):Distinguished real-world NOR log, datasheet, and unconfirmation.
- [K3 OP-TEE conf.mk](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/conf.mk):Distinguished HUK/dummy OTP settings and production.
- [TPM reference NV_Increment](https://github.com/microsoft/ms-tpm-20-ref/blob/main/TPMCmd/tpm/src/command/NVStorage/NV_Increment.c):First NvReadMaxCount and increment. The code is TCG Part 3.

<a id="13-op-tee-ftpmとの脅威比較とopensbi対策"></a>

## 13. OP-TEE fTPM

Added on 11 November 2026.
[AK Management Design Section 12](jupiter2-ak-management.md#12-op-tee-ftpmとの脅威耐性比較)、
Implementing and testing[Section 13](jupiter2-ak-management.md#13-opensbi側の対応案と検証). . .

The comparison target is the general OP-TEE fTPM TA configuration and the limited PCR/counter/Quote design of this book.
FTPM is implemented and running in Jupiter2, and it is not confirmed that the use of genuine HK/RPMB is not confirmed.
This document is not a full TPM implementation, but a design phase.

| Threat | OP-TEE fTPM | OpenSBI |
| --- | --- | --- |
| MOD/Old firmware | Depends on boot authentication and anti-rollback | Unexpected. Verify the boot chain and version policy in C01 |
| DMA/debug bypassing key reading from Linux | Isolation of TEE/SoC/mon-flute | Unexpected. Protect GEU, SM RAM, CCU, and all hart and DMA in C02 |
| trusted code | FTPM/core/mon. | M-mode TCB expands. C03 only parser, copy, resources and attack surfaces |
| Standing state rollback, power off | REE alone. It requires correct RPMB and state storage integration. | A/B is not enough. C04/C05 introduces independent root and pic transaction |
| Default/Unauthorized PCR reset/counter clear | Depends on the TPM approval/policy/locality rule | C06 requires limited API and lifecycle. TPM-all policy compatibility does not claim |
| False measurement, replay, and fraudulent AK registration | Depends on the measurement curve and external verifier | C07-C09 combines provisioning, pin, nonce, and boot measurement |
| Crypto implementation, DoS, Physics attack | platform/library/operation dependencies | Entropy, Secret Erasure, Resource Limitation, and Guarantee Range in C10-C12 |
| TPM compatibility and warranty errors | K3 porting and backend real-world verification required | C13 to explicitly indicate the limited features and profiles |

The eFuse secret value can be changed to DoS only when the fallback/automatic playback fails.
The fuse modification that weakens boot authentication, debug, and protection settings is another threat.
Secure Boot is a trusted code authentication required for confidentiality, and requires PMP/IOPMP and other protection during execution.

If you use rollback resistant filesystem, you can use the AK as well as account/lifecycle/authorization metadata,
All filesystem snapshot and delete/reinitialize are protected.
The same SPI NOR root file does not prevent all media rollbacks.
If C04 is not provided with independent root/anchor, it does not provide protected-persistent profile.

Implementing order is C01/C02, M-mode input and encryption C03/C10,
storage C04/C05, limited API C06, external operation C07-C09/C13.
C-ID and CMP tests are added to the existing Q1 to Q5 stages.
Record the results of build, QEMU, real machine, and isolation guarantee.
