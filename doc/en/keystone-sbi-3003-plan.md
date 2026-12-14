**English** | [日本語](../ja/keystone-sbi-3003-plan.md)

<a id="sbi-3003sealing-key取得の実装方針計画"></a>

# SBI 3003 (sealing key acquisition) implementation policy and plan

Added initial code for simultaneous implementation.[RECORD](keystone-sbi-3002-3003-implementation.md) } else {
The scope of implementation, execution confirmed, and unsupported is described.

Research date:2026-11-09 (Japan time). The target is this repository `2c99fb066` At the time
Keystone SM and OpenSBI 1.6 K3 modified version.
The state of receipt of all PASS is the starting point. In this change, we will create a plan and do not enable 3003.

<a id="同時実装に伴う更新"></a>

## Updates with simultaneous implementation

3002 [Common Pre-Sale Plan](keystone-sbi-3002-3003-joint-plan.md) Follow us
The function requirements of this document and ABI are maintained, and the procedure of wearing is proceeded to A1/S1 after the common plan C0 to C4.
qemu-dev is device root, SM identity connects to SM measurement.
Recreated in the same image reboot, and the sailing key will change when changing SM image.
The original implementation policy is to enable only 3003 of the document.
Update to the policy to implement and verify at the same time in common profile while managing.

<a id="1-結論と優先順位"></a>

## 1. Concluding and Priority

1. I confirmed that there is a sealing service in the included OpenSBI, but I did not find the corresponding API implementation.
2. I found the library when running Groonga F, HMAC, SHA3, and Ed25519.
   Thus, 3003 leads and signatures reuse the implementation of existing Keystone SM.
3. OpenSBI ecall dispatcher, sampling access, sampling judgment, spinlock, memory function
   Reuse. Keystone-specific enclave identification, fragment, and EPM ownership are managed by SM.
4. First, complete the actual route with the express QEMU development key provider.
   Jupiter2’s private key provider connects as an implementation of the same interface.
5. 3002/3003 connects to the base after the common foundation, and the preparation state is determined by individual capability.

This is the result of investigating the included tree, and it is to the future version and the whole OpenSBI of other benders
This is not a claim that there is no same type implementation. Re-search in the tree used when the implementation is started.

<a id="2-keystone-smの既存実装を基準にする"></a>

## 2. Keystone SM

<a id="呼び出し経路とabi"></a>

### Call Path and ABI

```text
SDK get_sealing_key()
 → Eyrie syscall 1004
 → Eyrie sbi_get_sealing_key()
 → Keystone extension 0x08424b45 / FID 3003
 → OpenSBI Keystone adapter
 → sbi_sm_get_sealing_key()
 → get_sealing_key()
 → sm_derive_sealing_key() と sm_sign()
```

| RECRUIT | RECRUIT |
| --- | --- |
| a0 argument | Address of output struct |
| a1 argument | Key identifier address |
| a2 argument | identifier bytes |
| a0 return value | Keystone status. Success 0 |
| a1 return value | No data return. Apter unites to 0. |
| Output | Key 108 bytes + signature 108 bytes |
| Caller | Only Eyrie running enclave. PROHIBITED from Linux hosts |

Note the address. SM's spec document is written as virtual address, but now Eyrie
3003 routes work buffer before passing to SM `translate()` . . .
**In current K3 transplant, Eyrie→SM is clarified as a physical address in EPM.**
The VA of the U-mode app is handled by Eyrie and SM does not specify the VA to dereference it directly.

<a id="導出と署名"></a>

### Guide and signature

Maintain current SM calculation.

```text
IKM  = sm_private_key（64 bytes）
info = enclave measurement（64 bytes） || key_identifier（任意のバイナリ列）
key  = HKDF-HMAC-SHA3-512(saltなし, IKM, info, output=128 bytes)
signature = KeystoneのEd25519系署名(key[128], SM public/private key)
```

- No salt is treated as zero salt in the saf. Do not add random number salt every time you call it.
- Get the same key for the same root/SM identity, fragment, and identifier.
- identifier is not string-only and is a binary column with length.
- SHA3-512 is used for SM signature implementation. SDK verifier is also validated with SHA3.
  **Please replace the standard Ed25519/SHA-512 library.**
- This SBI is the key acquisition, and does not encrypt, store, or anti-rollback user data.

The upstream spec does not guarantee the persistence over the restart. The same key can be obtained after restarting
The provider's private key is stable. The test of the development fixed key and the actual machine's persistence guarantee are divided.

<a id="主な参照ソース"></a>

### Main Reference Sources

- [FID Definition](../../keystone/sdk/include/shared/sm_call.h)、[SM spec](../../keystone/sm/spec/v1.0.md)
- [SDK API](../../keystone/sdk/src/app/syscall.c)、[Output struct](../../keystone/sdk/include/app/sealing.h)
- [Eyrie syscall](../../keystone/runtime/call/syscall.c)、[ecall wrapper](../../keystone/runtime/call/sbi.c)
- [adapter](../../keystone/sm/src/sm-sbi-opensbi.c)、[SM helper](../../keystone/sm/src/sm-sbi.c)
- [Key-in and signature calls](../../keystone/sm/src/enclave.c)、[SM lead-in input](../../keystone/sm/src/sm.c)
- [Crypto wrapper](../../keystone/sm/src/crypto.c)、[HKDF](../../keystone/sm/src/hkdf_sha3_512/hkdf_sha3_512.c)
- [SHA3 version signature](../../keystone/sm/src/ed25519/sign.c)、[SDK Signing Verification](../../keystone/sdk/src/verifier/ed25519/verify.c)
- [Existing sealing sample](../../keystone/examples/tests/data-sealing/data-sealing.c)

The existing with_output sample displays the key itself, so it does not use the default behavior of the new verification.

<a id="3-opensbiで確認した機能と採否"></a>

## 3. Functions and Result of OpenSBI

The following table is: `opensbi/lib/`、`include/`、`platform/generic/`、`docs/` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
Result of searching and confirming with sealing, key derivation, saf, HMAC, SHA3, Ed25519, crypto etc.

| Search | Handling in Results and Implementing |
| --- | --- |
| sbi sbi sbi sbi ssbi ssbi ssbi ssbi ssbi ssbi sss | [SBI Definition](../../opensbi/include/sbi/sbi_ecall_interface.h)・No service for the dispatcher group. Connect Keystone 3003 |
| SHA3/sign | No library at the time of execution. Use existing Keystone implementation as it is |
| fw_dynamic_sign.its SHA256/RSA | Specifying host-side FIT generation and signature. Not a ciling library called SM |
| uboot_key file in platform | FIT key file, not used as a device-specific sealing root |
| [OP-TEE MPXY dispatcher](../../opensbi/lib/utils/mpxy/fdt_mpxy_opteed.c) | Message transfer to OP-TEE domain. It is not implementation of sealing/KDF or Keystone measurement. It is not used in initial implementation. |
| [domain range](../../opensbi/include/sbi/sbi_domain.h) | Reusable as an auxiliary examination. However, in the uterus = not the EPM of the call enclave. It is not a replacement for the EPM ownership examination. |
| [sbi_load/store](../../opensbi/include/sbi/sbi_unpriv.h)...[RECRUIT](../../opensbi/lib/sbi/sbi_unpriv.c) | Prioritize existing access to recover CV. Used for wrappers that meet the PA/VA conditions described later |
| Spin_lock etc. of OpenSBI | Reuse to the extract of the provider state and shared work area |
| sbi_memcpy/sbi_memset | Reuse to copy and initialize. Separately guarantee that the confidentiality is not disappeared by optimization |

OP-TEE requires a developer implementation with MPXY, and OpenSBI domain/PMP and
Keystone PMP is required to co-exist. It is not suitable for 3003 replacements only with the included dispatcher.
If you can confirm that you provide the hardware key API that requires OP-TEE in the future, re-evaluate the use inside the provider.

<a id="opensbiのアクセス関数の再利用条件"></a>

### Reuse conditions for OpenSBI access functions

`sbi_load/store` access to the address space of the caller by MP.
If you pass 3003 PA as it is, it will be wrong conversion while Eyrie's satp is enabled.
Keystone’s existing copy_to_sm/copy_from_sm cannot guarantee EPM ownership and PA responses with names and comments.

In the implementation, first fixed the PA copy contract for 3003, and use the existing OpenSBI command line processing prioritized.
If necessary, switch wrappers are set to local Bare address space, but satp, mstatus, mtvec, etc.
Save, restore, interrupt, sfence.vma, and PMP.
No PA is placed in VA function without checking conformity, or additional handler is added to new original value.
This conformity check is the premise of P2 implementation described later, and it is judged by actual QEMU test using abnormal PA.

<a id="4-必須の鍵provider"></a>

## 4. Required Keysprovider

The current K3 sm_init does not load the SM private key, and 3003 is disabled in both adapter and SM helper.
There is an existing development key copy function and the entrance of B1 handoff, but the normal key supply is not completed.
Zero Initialized `sm_private_key` 3003 is not enabled.

| provider | Initial implementation policy |
| --- | --- |
| unavailable | 3003 is NOT_IMPLEMENTED. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . |
| qemu-dev (specified) | Default key by using the existing keypair generation. |
| hardware (for future connections) | Get SM identity from authenticated startup and protected key supply. Implement the same API. Failure occurs when not connected |

The API is checked initialize/get. The specific function name is given to the existing provider API when implementing it.
The public key can be public and the private key is kept only within SM. The provider failure is not included in 3003.

QEMU development device root seed is not included in git and is managed under the permission 0600/build directory.
Reuse and maintain existing dev-embedded-key routes. Because the built-in development private key can be retrieved from the firmware,
`provider=qemu-dev` Not to be treated as proof of the private key and attestation for Jupiter2 real aircraft.
No, we do not use the handover to put the private key on DT or 9p sharing.

3001 counter output is not used for private key material. Even if you have a random number of Zkr/WTM, the same identity after restarting or
The permanent key is not guaranteed. In actual machine, the actual API of the HK/secure processor/boot provisioning is
Check the readability and signature method of the key. If you can only use non-exportable hardware key,
Defining how to get IKM received by the existing saf or how to delegate to the hardware KDF.

3003 sign means that it can be verified with its SM public key, and it is called device endorsement or
SM certificate chains are not 3002.
In the simultaneous implementation, SM body and sealing key are changed when SM measurement is changed.
Recreate the same device root and the same SM image restart. Also, the actual device provider migration and key role are specified.

<a id="5-smeyrieで行う移植作業"></a>

## 5. Transplantation work performed by SM/Eyrie

### SM

- check the enclave context and then click the disk button to 3003.
- GET the current eid, Running, Compment, and EPM range from SM metadata.
  Don't disable the fragment or eid from the caller.
- The identifier length is up to 4096 bytes in line with the current Eyrie buffer. 0 bytes is allowed and the NUL end is not required.
- `[PA, PA+length)` check the overflow and the input/output are fully included in the EPM.
  UTM, other enclave, SM/OpenSBI area, MMIO rejected. Output is always 192 bytes.
- Copy identifier to SM side, then make the result to the temporary struct in SM and copy it to the end.
  After copying the identifier is completed, the output is written.
- Unlimited VLA `info[MDSIZE + key_ident_size]` replace.
  Use protected working area to limit the length at fixed limits and not to overwhelm the 8 KiB-class SM stack.
  The initial version is a candidate for the common work area + dedicated lock of the field, and does not hold encl_lock for a long time in the signature calculation.
- : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : :
  If you are dealing with the normal memset of OpenSBI, you can add the necessary compiler barrier, etc.
- Failure is not in status. It does not make VM stop or uterus endless iteration.
  Because there is a partial writing in the failure during the copy, output at non-0status is defined as invalid.

### Eyrie/SDK

- `get_sealing_key()` maintain existing APIs.
- Output capacity is at least 192 bytes. If small, it is rejected, and even if large, it is only copied bytes, and the subsequent area is not touched.
- Check the identifier limit, NULL/0 length, VA overflow, and all pages read and write possibilities.
- check the return value of copy_from_user/copy_to_user, and the VA is EFAULT.
- If 3003 fails, the key will not be copied to the user. The positive SM status and runtime negative errno are handled clearly.
- Erase both working buffers for copying runtime. Do not copy unnecessary previous data too much.
- 192 Bytes, field offset, SM/S, etc.

<a id="6-実装順と成果物"></a>

## 6. Implement order and deliverables

| TEAM | RECRUIT | RECRUIT |
| --- | --- | --- |
| P1 | Provided a separate provider state and created qemu-dev key generation, storage, and public key acquisition | If the key is not supplied, the existing test is PASS. The development key is stable between build |
| P2 | EPM range, length inspection, PA copy, and bound workspace | QEMU void PA/overflow/Input error, and can be restored and subsequent normal call |
| P3 | Keystone : Connect to SHA3 version signature to grant 3003 | 192 bytes from enclave, match with known input, signed verification with SDK compatible verifier successfully |
| P4 | Completed the arguments, copy and erasure process of Eyrie/S Course routes | U-mode API for normal and abnormal systems and output capacity inspection |
| P5 | Added verifications/sealing and Makefile startup settings | Automatic execution of multiple enclave, playback, restart, and provisioner unsupply |
| P6 | Rerun all existing verification and record | SBI 3001, edgecall, PMP, lifecycle, etc. |

New candidates `verifications/sealing/` eapp/sampling, dedicated test runtime, Makefile,
run-guest.shreboot matrix, README. SM side provider extends the entrance under existing spacemit_k3,
Do not duplicate the same role and add the provider framework.
root `make opensbi`、`make eyrie`、`make verifications` and integrate to the corresponding install target.
For example, specifying the developer firmware `--sealing-provider qemu-dev` , but
**This option is not implemented at this time**. Usually separate the firmware and the dedicated build area and output.

<a id="7-qemu-verification計画"></a>

## 7. QEMU verification plan

All QEMU guest OpenSBI/SM and Eyrie. Do not simulate SM C functions on host.
No key is generated in the log, and the hash of the provider and the firmware/test package is specified.

| Test | Result |
| --- | --- |
| Identification of the same enclave and the same identifier | Key and signature match |
| STOP/OCALL/RESUME | You can get the same key and keep the original data |
| DESTROY/Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re-Re | same key even if eid/PA changes |
| Different binary fragments | different keys in the same identifier |
| different bindary identifiers in the same enclave | Keys are different. NUL is included in the identification |
| identifier length 0, 1, 7, 8, 4095, 4096 | No boundary writing, as specified |
| 4097, overflow, VA/PA, EPM boundary | error. VM co-ordination, following successful request |
| output capacity 0/191 | Runtime denied |
| Output capacity 192/193 or higher | 192 bytes output. Holds the front and rear canary and unusable end |
| duplicates of the same input and output area | Copy identifier first with SM and complete as defined |
| UTM, EPM, SM, MMIO | Default by SM. Don't break Linux or SM memory |
| Linux host 3003 | PROHIBITED、a1=0 |
| qemu-dev known-answer | Concord with the saf-SHA3-512 expectation value of independent calculation, Keystone compatible signature verify success |
| 1 bit change of signature or key | failure |
| QEMU restart with the same device root and SM image | same key for enclave measurement/identifier |
| Rebuild by explicitly changing the development key | key is changed, and the old data can be restored with the same key. |
| No provider/initialization failure | NOT_IMPLEMENTED or explicit error. Zero or counter-derived keys are not successful |
| hart | No working area, no bounded return, coexist with existing timing/lifecycle |

It is possible to use the independent encryption implementation such as host Python to generate the expected value of known-ans.
This is the generation of expect values, not SM alternatives. The signature expect value is the difference between the SHA3 version.
If you need a dedicated Eyrie for the disabled PA test, you can only use the verification build and go to production API.
No host control private key acquisition route.

<a id="8-現時点の完了範囲"></a>

## 8. Current Completion

Completed source research and implementation and verification plan. Implemented 3003 / Real-machine keys available /
The new test has been PASS, and it has not yet been reported.
PASS of all existing verifications is recorded as a user report.
The following tasks start from P1 and complete QEMU dedicated routes while maintaining normal startup without key providers.
