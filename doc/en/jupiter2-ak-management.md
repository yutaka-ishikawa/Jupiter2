**English** | [日本語](../ja/jupiter2-ak-management.md)

<a id="jupiter2のak管理設計op-teeを使わないm-mode-huk導出とspi-nor保存"></a>

# Jupiter2 AK Management Design: M-mode, 4K out of OP-TEE and SPI NOR save

- Updated: November 11, 2026 (Japan time).
- Target: Keystone SM integrated into the Milk-V Jupiter2/SpacemiT K3 and OpenSBI.
- Condition:**Redesign and implementation plan. HUK transplantation, AK storage, and power failure test are not carried out.**
- This version replaces the HK supply with traditional OP-TEE/trusted service.
- Target Key: TPM 2.0 type Quote dedicated ECDSA NIST P-256 AK.
  ''', '', '', '', '', '', '', '', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ''''''''''', ', '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
- :[QuoteIntegrating design](keystone-tpm2-quote-design.md)。
  The composition of the general candidates for Section 9 of the document, which is adopted in this development, is embodied in this book.
- Threat comparison update: Comparison with OP-TEE fTPM, the product premise and response of rollback resistant storage is verse 12-13.
- YAMAHA LIFECYCLE POLICY: AK fixed during the operation period of the terminal, usually without roquette.
  This is an explicit assumption of the development plan, and revises the design when adding future ro.

<a id="1-採用構成"></a>

## 1. RECRUIT

OP-TEE, TA, tee-supplicant, OP-TEE MPXY dispatcher are not used for AK management.
No route to pass the HUK, affiliated keys, and AK plain text from U-Boot.

**OpenSBI/SM reads eFuse bank1 and 2 in M-mode and leads the key for HK and AK.**
Don’t return the key to the SBI. Linux’s role is to carry the SPI NOR encryption blob.

```text
初期boot（Linux／S-mode U-Bootへ制御を渡す前）
  OpenSBI：全hartのPMP、DMA／IOPMP、共有clock/resetの保護を確立・検査
    → M-mode eFuse reader：bank1・2を限定読出し
    → SM：HUK → AK専用K_wrapを導出、bank平文とHUKを消去
    → K_wrapだけをSM保護RAMへ保持
    → Linux boot（AKはまだ未ロード）

Linux起動後、最初の署名前
  Linux管理tool → MTDでak-storeのslot A/Bを読む
    → 限定SBI LOADで暗号化blobをSMへ渡す
    → SM内でAEAD検証・AK復号・公開鍵再計算
    → 外部登録済みidentityとの運用上の照合
    → AK ready → SM内でQuoteを署名
```

Don't call Linux functions from OpenSBI. Linux calls SBI.
AK signature is unavailable until Linux passes blob. Normally boot/enclave basic execution is allowed.

<a id="2-既存ソースから分かったこと"></a>

## 2. What to do from the existing source

<a id="21-hukの生成経路"></a>

### 2.1 Production path of NK

SEE BENDER OP-TEE STATION commit:
`2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59`。

- [k3_huk.c](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/k3_huk.c)：
  bank1=SoC, bank2=OEM, each 32 bytes.
- Existing Formula:`HUK = SHA-256("k3-huk-v1" || bank1 || bank2)[0:16]`。
- [k3_efuse.c](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/k3_efuse.c)：
  GEU clock/reset, reload, FUSE_READY wait and bank read.
- [k3_ccu.c](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/k3_ccu.c)：
  Initialization of clock/reset shared by TE200 and eFuse.
- This is not a non-exportable hardware derive service.
  bank plain and HK appear in the RAM of the trusted software to process.

This is the hardware procedure and the HUK-type sintered M-mode.
OP-TEE OS itself is not dependent on the time of execution. It holds the source, copyright, and lic related to BSD-2-Clause.
The presence of the bender implementation is not a demonstration of the normal value or iso separation from M-mode on the target machine.

<a id="211-efuseはmmio経由で読む"></a>

#### 2.1.1 eFuse read via MMIO

**K3 GEU/eFuse controller is a memory map to the physical address space.**
CPU reads the controller data register with 32-bit MMIO load.
SPI/I2C APIs are not readable and Linux APIs are not required.
However, it is not possible to read eFuse array itself directly as RAM.
Request reload to controller and get the value reflected in the read register.

GET IN[platform_config.h](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/platform_config.h)
The following physical address is available:

| RECRUIT | Physics address/range | RECRUIT |
| --- | --- | --- |
| eFuse MMIO mapping window | [0xf0702000, 0xf0703000)、4 KiB | Reference OP-TEE page unit mapping |
| GEU/eFuse register base | 0xf0702800 | register offset |
| GEU/eFuse register window | [0xf0702800, 0xf0702c00)、0x400 bytes | controller definition range |
| GEU_CONFIG | base＋0x004＝0xf0702804 | reload control |
| EFUSE_STATUS | base＋0x184＝0xf0702984 | FUSE_READY |
| bank1 read window | [0xf0702924, 0xf0702944)、32 bytes | base+0x124,HUK original vendor bank |
| bank2 read window | [0xf0702944, 0xf0702964)、32 bytes | base+0x144,HUK original OEM bank |

bank1 from 0xf0702924 to 0xf0702940, bank2 from 0xf0702944 to 0xf0702960,
Read 8 times with 4-byte characters. Each word is arranged as 4 bytes of Little-endian, and each of them is composed of 32 bytes.
Don't simply specify base+bank×32 from the bank number.
The original code is used by bank different register offset table.

See OP-TEE maps physics MMIO to secure virtual address and uses io_read32().
OpenSBI porting does not use the OP-TEE mapping API,
Check the physical access condition at runtime and replace it with MMIO helper such as OpenSBI readl()/writel().
M-mode does not use page conversion by S-mode satp in normal load/store,
Access is limited by the effective privileges such as MP debug, PMP lock/Smepmp, SoC-side bus, and clock/reset state.
M-mode does not assume that you can read unconditionally.

<a id="212-読出し前の手順"></a>

#### 2.1.2 Steps before reading

The order of the reference k3_efuse.c is as follows. The value is the basis for the implementation of fixed commit,
This is not the meaning that the current version of OpenSBI has been implemented or confirmed by the target machine.

1. Specify the related clock/reset with k3_ccu_ensure(K3_CLK_TE200, ...).
   eFuse depends on TE200/WTM side sharing control.
2. Write 0x0c424000 to GEU_CONFIG(0xf0702804) and request reload.
3. Wait for 200,000 μs (200 ms).
4. Write 0x0c024000 to the same GEU_CONFIG.
5. polll bit1 of EFUSE_STATUS(0xf0702984), FUSE_READY.
   The maximum limit to wait for ready is 3,000,000 μs (3 s).
   If you are ready, you can not read it successfully and you can not use AK provider.
6. After ready, read 8 32-bit registers for bank1 and 2 and store them in SM-only buffer.
7. Causes the stalk and K_w stalk to clear the bank buffer and HUK temporary.

```text
GEU clock/reset準備
  → GEU_CONFIGへreload要求を書込
  → settle待ち
  → reload開始
  → EFUSE_STATUS.FUSE_READY待ち
  → bank1・2のデータレジスタをMMIO read
  → SM RAMでHUK導出
```

This control register is written**Reload operation to read existing fuse contents**, ,
not fuse programming to burn new secret values.
However, since writing to hardware control is included, it is distinguished from "reading without any MMIO writing".
efuse burn/program path is not portable.

See OP-TEE caches all 12 banks after initial reload, and then checks from cache.
In this case, only the necessary bank1 and 2 are read to reduce the confidentiality range,
Don't add raw bank return to all banks' long-term cache or Linux.

<a id="213-mmioであることと秘密保持は別"></a>

#### 2.1.3 MMIO and the secrets are separate

MMIO reads to get bank plain text, so the secret is
Depends on "Who can access this MMIO and SM RAM?"
Linux DT is not enough to simplify the bank1 and 2
In Section 4, PMP, DMA/bus access control, clock/reset ownership,
MMIO fault emulation, debug and boot chain are treated together.

0x400-byte controller range and 4 KiB mapping window are distinguished.
When the page unit is protected, the same page value will be used to check the impact on other functions.
I confirmed the address definition of the reference source, but the actual bank content,
Configure, read lock, and bus permissions are separate confirmations.

<a id="22-spi-norの実測"></a>

### 2.2 SPI NOR

[Result of collection procedure and provision](jupiter2-spi-nor-inspection.md)..

| RECRUIT | User-provided observations |
| --- | --- |
| MTD master | mtd0、d420c000.spi |
| Public Capacity | 0x800000＝8 MiB |
| ROOM | 0x1000＝4 KiB |
| uboot | NOR [0x210000, 0x800000)、0x5f0000 bytes |
| 0xff continuous end | NOR [0x45e000, 0x800000)、3720 KiB |

SHA-256, sampling time, and chip type of original dump are not provided.
The result of checking the read and delete status, not showing the successful call or no reservation application.
The current MTD section covers all 8 MiBs, and there is no unallocated area.

<a id="23-linux-efuse公開範囲"></a>

### 2.3 Linux eFuse

[Linux DT](../../linux-k3/arch/riscv/boot/dts/spacemit/k3.dtsi)publish bank0 and bank7 to Nvmem.
It is helpful to not publish bank1 and 2 as normal NVmem, but it is not proof of iso separation.
Infringed Linux can change DT/driver. CPU physical access, DMA,
You need to limit the clock/reset, MMIO emulation route.

<a id="3-保存方式の候補と採否"></a>

## 3. Candidates and grants of storage methods

| RECRUIT | RECRUIT |
| --- | --- |
| **M-mode, 4K, AAD+SPI NOR, Linux MTD storage agency** | **RECRUIT** |
| OpenSBI Direct NOR Driver | A second option. No initial implementation required. If you need to reconstitute AK signature before Linux starts |
| Encryption blob storage to Linux filesystem | Technically possible. The destination of this plan is unified in the dedicated SPI NOR partition |
| Directly derive from the MK | Unrecredited. Save independent AK generated by initial provisioning by w |
| SM Volatile AK | Unrecredited to meet permanent identity |
| Embedded private key/common w... | Developed only. Not adopted for AK protection of actual machines |
| OP-TEE storage／TA | This design is not used |
| RPMB/secure processor/exterior TPM | not depending on initial design. Another study when it takes a protection anchor for future ro |

<a id="4-m-modeのefusehuk実装"></a>

## 4. M-mode eFuse and HK implementation

<a id="41-起動順序とアクセス保護"></a>

### 4.1 Start Order and Access Protection

The secret reading ensures the SM protection RAM and confirms the CPU access limit and DMA limit of all hart,
boot hart is only done before the first non-trusted S-mode execution.
S-mode U-Boot is also treated as non-trusted side as Linux.
If the actual aircraft configuration is followed by another S-mode code in the previous stage, the protection of the period will be added to the established conditions.

Coverage:

1. SM code/data/stack, K_w, and AK plain text area.
2. GEU/eFuse controller(base 0xf0702800, register window of reference implementation is 0x400 bytes).
3. eFuse reload, TE200/WTM clock/reset, control register to change access rights.
4. Setting area for Linux to not be able to unsubscribe IOPMP/bus permission setting.

Make a reservation for the minimum feasible page/window according to the particle size and number of left entry of PMP.
Do not assume that only 32-byte range of bank1 and 2 can be protected with PMP.
Normally in both the direct MMIO of S-mode U-Boot/Linux and the fault emulation of OpenSBI
Disable reading of the protective area. Do not pass through the existing general MMIO agency.

PMP is CPU side and not DMA counter. DMA master reaching GEU/SM RAM
Configure bus/IOPMP protection and its reconfiguration prevention based on actual specifications.
Do not judge that "SM only" only by the presence of a specific IOPMP table or PMP setting success.
debug and malicious M-mode are separate boundaries, and require secure boot/debug lifecycle.

<a id="42-clockresetとreload"></a>

### 4.2 clock/reset

The reference procedure is clock-securing, reload request, settle, reload start, FUSE_READY with time limit.
The original code settle 200 ms, ready timeout 3 s are the starting point of transplantation and match with the actual aircraft specification.
timeout and bus fault are treated as failures in AK function and are not waiting for.
Long spinlocks are not held over all waiting times, and they are serialized in initialization state and boots.

The CCU processing is written to AES related control by 0x1cff, 4f.
This value is not applied to unexamined to the shared state with existing Linux/OpenSBI.
The M-mode side after protection is the only writer, and the initial value, the update range, the readback, and the side effects are matched.
If the efuse, crypto, RNG, and clock/reset driver on Linux touch the same control
Disable the target function or change it to M-mode brokerage with limited application.
Normally only mutex on Linux does not guarantee ownership with M-mode.

The rules that do not lose the keys or protect with clock gating, reset, and suspend/resume are also defined.
If you can not provide safe resume in the initial implementation, the AK profile explicitly unresponsives the transition.

<a id="43-限定読出しと秘密消去"></a>

### 4.3 Limited read and confidential delete

bank1 register offset is 0x124, bank2 is 0x144, each 32 bytes.
confuses the register offset and the U-Boot flat bank offset.
M-mode reader only reads 2 banks required and does not cache all banks for long term.
Build the same byte stream as the reference implementation.

If your bank is zero, failed to read, timeout, and unsupported lifecycle, you can use the regular provider.
Not to be completely zero, it is not promised/sufficient entropy/readed normal.
fuse lock/provisioning state is matched with the vendor specification.

The verification code to log the public development HUK fallback, secret bank/HUK logo and fingerprint is not transplanted.
Health to be published is limited to the classification of initialization results, provider, and reasons for rejection.
Clear the temporary bus, hash/KDF, bank temporary bus, and other temporary bus.

<a id="44-hukとk_wrapの導出"></a>

### 4.4: Propeller of K and K_w

The initial plan adopts the same HK expression as the reference source, and clearly separates the KDF for AK.

```text
HUK16 = SHA-256(ASCII("k3-huk-v1") || bank1[32] || bank2[32])[0:16]

K_wrap[32] = HKDF-SHA256(
  IKM  = HUK16,
  salt = SHA-256(ASCII("Jupiter2/AK-wrap/extract/v1")),
  info = canonical_encode("Jupiter2/AK-wrap/v1",
                          product_domain, device_binding),
  L    = 32)
```

The string end NUL is not included. The length prefix and endianness of canonical_encode are fixed before implementation.
device_binding is a non-secret stable ID, not substitute for the secret entropy.
firmware hash does not include in the lead input, and it enables to decrypt existing AK with the normal update approved.
When changing, you need to design another format/migration, and you do not change the label or expression without permission.

The 256 bit entropy is compatible with the AES-256 version of the 256 bit.
The effective strength is constrained to the length of the original fuse entropy, secret retention, and HUK16.
If you want to change from OP-TEE to a new 256-bit root expression, you can also perform compatibility and threat assessment separately.

K_w: The K_w: 2 is a structure that can be removed only if AK LOAD/w: 2 is not required.
If you allow re-LOAD during startup session, explicitly indicate the retention period of K_w.
No expressions such as non-exportable hardware key are used.

<a id="5-akの生成blob署名"></a>

## 5. AK generation, blob, signature

AK is a reliable entropy and maintenance target library P-256 generation process.
only counter/timestamp is not seed. Also check the WTM RNG real machine health.
P-256, SHA-256, SHAF, AES-GCM use the minimum configuration of the maintenance target library.
TE200 Compelerator is not required dependent and the software ciction is initially routed.

blob is the initial version of 4 KiB, AES-256-GCM (nonce 96 bit, tag 128 bit).

```text
AAD:
  magic, format_version, header_length, total_length, algorithm_id
  product_domain, device_binding, profile_id, fixed_generation=1
  provisioning_id, AK_public_Name, public_key, nonce
ciphertext:
  P-256 private scalar || 必要最小限のprivate metadata
tag:
  GCM tag
```

- fix the format, field length, encoding, reserved field rule.
- Unauthorized header before authentication, check the upper limit, overflow, and version first.
- Recalculate the scope and public key/Name of scalar after authentication, and refuse if not matched.
- nonce is generated by a trusted random number. It does not reuse with the same wow key.
  Re-transmission and replication reuse the completed blob bytes and do not re-encrypt the contents separately in the same nonce.
- After LOAD, only re-inject the same AK to idempotent.
  Not provide any degest signatures, such as running switch to different public keys, optional private key import, general purpose unw, or optional digest signatures.
- When signing a quote, only the permissions built by SM are signed.
  Linux only includes public identity and signatures.
- Check the secret residue to workspace/stack/panic/log/shared buffer.
  AEAD protects the AK and tampering of Quote signatures is detected by external public key verification.

<a id="6-spi-nor区画とlinux保存代行"></a>

## 6. SPI NOR ward and Linux storage agency

<a id="61-予約候補"></a>

### 6.1 Candidates

| RECRUIT | NOR absolute range (without end) | Size |
| --- | --- | --- |
| uboot | [0x210000, 0x7f0000) | 0x5e0000＝6016 KiB |
| ak-store | [0x7f0000, 0x800000) | 64 KiB |
| slot A | [0x7f0000, 0x7f8000) | 32 KiB |
| slot B | [0x7f8000, 0x800000) | 32 KiB |

Each slot is a separate 4 KiB, 4 block group, and the same completed AK blob is replicated and saved.
A/B is not the key of another generation. In addition to the 32 KiB, the upper limit 4 KiB is reserved as 0xff padding.
Normally, boot/signing does not write, and only works when the initial storage or the same blob is repaired.

Check the usage and maximum range of U-Boot container, env, backup, and update/recovery before migration.
Change the cmdlinepart, DT, bootloader layout, and update manifest to the same layout.
U-Boot image limit 0x5e0000 and OpenSBI current compartment limit 0x60000 are checked separately when building.
Normally, do not erase ak-store. Limit the use of old layout/recovery.
No. No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No. of the No.

<a id="62-管理toolと限定sbi"></a>

### 6.2 Management tools and limited SBI

Linux MTD tool checks ak-store name, size 0x10000, erase size 0x1000,
Don't fix the mtd number. If master mtd0 or uboot is specified, it will be refused.
Since malicious Linux can bypass this inspection, tool side inspection is a counter-operation measure.

The operating name corresponding to internal duties is as follows, and the SBI number is fixed after confirming the existing ABI.

| RECRUIT | RECRUIT |
| --- | --- |
| STATUS | Returns provider, HK initialization status, AK ready, Name, and profile |
| LOAD | Copy the upper limit blob to SM, and load the fixed AK by authentication and decryption |
| PREPARE_ONCE | Create AK and completed blob in a licensed provisioning session |
| VERIFY_SAVED | Verify whether re-injected blob matches the pre-built bytes/public identity |
| GET_PUBLIC | Returns AK public key/Name and non-secret metadata |
| QuoteInside Signature | AK manager is used internally. No general-purpose private key acquisition and digest signature API |

First-time provisioning:
1. You can use PREPARE_ONCE only by session that meets the administrator authentication and lifecycle conditions.
2. Linux to A erase/program, wait for completion, and readback.
3. Save the same bytes in B and readback.
4. Re-input to SM to confirm the match and add AK public identity to external validators.
5. In normal operation firmware, PREPARE_ONCE is disabled and LOAD is provided only.

Linux readback success is not reliable proof of physical durability.
DoS is left by impersonation, storage suppression, and removal. Also include the cold boot test before external registration in the administration procedure.
MTD character I/O handles erase/program and checks the complete rules of shout write, timeout and driver.
OpenSBI does not make a callback mechanism to Linux.

Normal LOAD:
- A/B loads one if both are regular and same public identity.
- If one is normal, load the blob and report the deterioration state.
- If both are regular, you can reject the identity as conflict, and you can not choose the maximum number.
- AKavailable unavailable if both fraudulent/deficiencies are unavailable.
- Repair is only replicated bytes and does not involve generating or substitute different keys.

If the public key is not external pin, another normal blob made in the past on the same device
Make sure SM recognizes it. The registered name is placed on the external validator.

<a id="7-開発baseline固定akの仮定とロールバック"></a>

## 7. Development baseline: AK assumption and rollback fixed

This section is a development baseline without anchor. The rollback resistance filesystem/storage added as a product target
The contract and threat comparison are set forth in Section 12 and the implementation and testing are set forth in Section 13.
SPI NOR A/B is not readable with rollback resistant filesystem.

<a id="71-初期開発で省略するもの"></a>

### 7.1 Default by initial development

AK is one of the AKs that are generated during the operation period of the terminal, and A/B, backup, and repair are all the same AKs.
Normally remove ro, wow key epoch update, migration to different AK from the initial implementation.
Assuming that AK does not change even if the same blob is returned to the past version in this assumption,
**AK generation not make independent counter/anchor for rollback initially required.**

This does not mean that it provides general rollback prevention.
profile is "No fixed AK/local rollback anchor"

<a id="72-norだけでは一度限りの生成を永続強制できない"></a>

### 7.2 NoR alone can not force the production of the same as the

PREPARE_ONCE once is a re-running prevention in the provisioning session,
It is not a mechanism to prove "Lifetime" in hardware even after all NOR erasure.
Save the initialized sqg or permission token to the same NOR, and you can return to the past.
Signed provisioning requests remain resent without nonce/permanent state.

Thus you need:
- Normally, the image is not provided for new generation, and only generated by the authorized manufacturing/management procedure.
- External Verifiers are not allowed to register terminals and AK names.
- Evaluate the physicalware lifecycle and boot authentication that does not start the old provisioning image.
- If you want to eliminate locally until you have another AK, add protection state and change the design.

The device that already issued multiple AKs in the same HK does not automatically charge the fixed AK assumes.
It is necessary to remove the old blob, and to protect the external pin or anchor.

<a id="73-残る攻撃と復旧"></a>

### 7.3 Remaining Attacks and Recovery

| Operation/Attack | Result・Prevention |
| --- | --- |
| blob modification, separate device blob | AEAD/device binding validation |
| old blob backup restore of the same AK | Acceptable in the assumption. Does not guarantee freshness |
| Different regular AK blob of the same device | Fixed AK assumption. External pins are rejected, and local detection requires a protection state |
| NOR/Both slots | DoS. Do not automatically regenerate |
| OpenSBI/provisioning image | AK is dangerous. The target of safe boot and firmware anti-rollback |
| Reversal of the authorization and expiration policy and PCR/counter | AK fixation does not solve. Another protection design is required |
| AK Leakage and Loss | identity management procedures except for the same AK backup recovery |

Only slack in the blob that can restore the expiration.
reprovisioning/board exchanges are included with the old identity expiration and another identity registration,
Handles as an explicit operation change rather than the initial assumption.

<a id="8-修正計画"></a>

## 8. Editing

Check and implement the latest HEAD, root/restricted redirectory AGENTS.md.
The following is a module responsibilities, and it does not create double framework by integrating it with existing security providers.

| TEAM | Changes | RECRUIT |
| --- | --- | --- |
| P0 Protection Design | GEU, SM RAM, clock/reset, bus/IOPMP, all hart bookings. | You can check protection settings and reject routes without reading the secret |
| P1: 2K transplant | eFuse limited reader, clock/reset, reload timeout, HUK16 and ''' transplant to M-mode | Identify the regular provider, no development fallback, no secret tack erasure |
| P2 Crypto AK | P-256, SHA256, SHAF, GCM, fixed AK manager and blob parser | Verify version, upper limit, public key alignment, entropy failure rejection |
| P3 NOR Migration | uboot, ak-store, update/recovery, MTD management tool | 64 KiB reservation and existing boot start, no boundary exchange |
| P4 SBI/lifecycle | LOAD,STATUS, PREPARE_ONCE, VERIFY_SAVED, Internal signature | Load after Linux is launched. No new generation is possible. No secret export |
| P5 Real-time Machine | clock conflict, CPU/DMA isolation, colld boot, NOR writing, power disconnection, update recursion | Only the guarantee that you have confirmed reflected in the profile |
| P6 External operation | Public Name pin, expire, backup, loss/reposition procedure | No automatic acceptance of old/unregistered identity |

Changes:
- keystone/sm/src/platform/spacemit_k3/:eFuse,clock/reset,HUK lead.
- Keystone/sm/src/security/: fixed AK, blob, limited API, confidential erasure.
- opensbi/:PMP/ MMIO emulation rejection, setting/initialization order, limited SBI connection.
- : : : Holding of the clock/reset shared with GEU, partition.
  Bank0/7's existing use confirms the need and decides whether to leave or limit the read directly.
- Linux management tool: MTD I/O and SBI transfer. It does not depend on OP-TEE library or device.
- verifications/:Real Linux → OpenSBI → SM Verification, Existing 3001/3002/3003 recursive.
- doc/: Synchronizes the book, integrated design, collection procedure and actual results.

OP-TEE mutex/virtual MMIO/initcall
OpenSBI's timer, MMIO, and boot Sync.
eFuse burn, general-purpose raw read, general-purpose derive SBI is not added.

<a id="9-テスト計画"></a>

## 9. Test Plan

<a id="91-環境と判定"></a>

### 9.1 Environmental and judgment

after confirming the known vector and the independent expectation of blob
Real K3 QEMU guest Linux → OpenSBI → SM path to verify function and abnormal system.
SBI/PMP/CSR
QEMU does not have a real eFuse/IOPMP/NOR model, only the development provider/file backend that is explicit,
Distinguished from genuine HUK, real bus isolates, real NOR PASS.

'make-C verifications guest'
'make -C verifications kernel-modules'
bash verifications/run-all.sh only executes in the system guest.
First, check the protection and non-secret status, and then test the reserved NOR section.
eFuse burn, secret dump not included in the test.

<a id="92-受入試験"></a>

### 9.2 Incoming Test

| ID | Test | Result |
| --- | --- | --- |
| NAK-01 | OP-TEE-free build/boot/LOAD/Quote | Works without /dev/tee,TA,supplicant,OP-TEE MPXY |
| NAK-02 | GEU Direct MMIO and fault emulation of whole hart | You can get the secrets and change controls from S-mode. |
| NAK-03 | Linux DMA/clock/reset/IOPMP reconfiguration trial | Not to be able to remove the protection. Evaluation by actual machine specifications and corresponding tests |
| NAK-04 | eFuse reading failure, zero bank, reload timeout | AK is not allowed to open developmentHUK without fallback and boot basic function is maintained |
| NAK-05 | vector known for the NK/ YAMAHA/AEAD/P-256 | Matches with independent expectations. Do not confuse the development vector and real-world secrets |
| NAK-06 | First generation→A/B save→cold boot | Signed validation with the same public key/Name |
| NAK-07 | Attached device, tag/AAD/nonce/ci-synthetic modification | LOAD rejection, partial plain non-public |
| NAK-08 | Unmatched, overflow, unknown format, scalar/public key | Rejected Safely |
| NAK-09 | A only normal, B only normal, both missing, A/B of different identity | Normal one side report deterioration. Missing / identity conflict is automatically generated / no switch |
| NAK-10 | severe on the way of printing/program/readback | If one side is normal, it is restored to the same AK. If both are unavailable |
| NAK-11 | LOAD Resend, Parallel LOAD/Sign, Different AK Input | idempotent, no key mix, no deadlock, no deadlock |
| NAK-12 | Linux Fakes Save/readback Success | No secret leak. Disable durability/DoS explicitly indicates to the result |
| NAK-13 | old blob restore of AK by device same as old blob of the same AK | The same AK tolerance. Another AK to reject external pins, accept the limit of local security |
| NAK-14 | New generation/raw read/derive/optional signature | denial. No NOR erasure is based on initial generation permission |
| NAK-15 | Normally update firmware, the difference to the old provisioning image | The former maintains the same AK. The latter demonstrates that it is rejected by the boot policy. |
| NAK-16 | ak-store boundary, MTD number change, old update/recovery | boot area non-change, AK storage maintenance, check old tool limit |
| NAK-17 | var s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s/s | Bank, HK, wow key, AK output. |
| NAK-18 | RNG/crypto/nvmem/clock conflict | Secure resumption or explicit unsupported. Don’t lose key protection |
| NAK-19 | Existing SBI, enclave, random number, attestation/sealing recursion | Maintain existing functions. The effects of OP-TEE related function stops are clearly stated |

CPU/DMA rejection test does not collect the value of the secret bank, and check the denied status by the controlled diagnosis.
If you have the possibility of destroying protection with an attack test, ensure the test environment and recovery procedure first.

<a id="93-結果の記録"></a>

### 9.3 Recording Results

commit, board revision, firmware configuration, provider, full hart protection range,
Defining unsupported DMA/debug conditions, NOR ge, and test items.
Include success, QEMU execution, real machine execution, and isolation guarantees as a result of another.
The product's secret retention is not PASS only because the original bank is non-zero.

<a id="10-実装開始前に残る確認"></a>

## 10. Checking before starting implementation

1. The normal provisioning state of bank1 and 2 and allowed reading from M-mode.
2. GEU/Relevant clock/reset, accurate particle size, PMP resources, CPU/DMA pathways.
3. The need for full-width writing of the CCU and the conflict with the Linux driver were resolved.
4. Secure boot, old firmware rejection, debug lifecycle real machine setting.
5. ak-store booking and the rules of saving update/recovery.
6. Operation of the image/authorization method and external AK pin for provisioning.
7. cito-library version, encoding, entropy health, image size limit.

Do not assume that you want to re-gain existing real-machine inventory and Linux log.
After the unsatisfactory item is matched with the existing material and source, it is supplemented with non-secret real-machine diagnostics.
Even if the product is encrypted with a regular HUK, it is not complete.

<a id="11-関連資料"></a>

## 11. RECRUIT

- [Existing survey of actual machine configuration](../../hardware/jupiter2/jupiter2-hardware-compatibility.md)
- [Inventory](../../hardware/jupiter2/jupiter2-hardware-inventory.json)
- [SPI NOR](jupiter2-spi-nor-inspection.md)
- [storage/eFuse ARCN](jupiter2-persistent-storage-investigation.md)
- [WTM RNG Survey](jupiter2-security-engine-rng.md)
- [OP-TEE](optee-milk-v-jupiter2.md): Reference material of the source of transplant, not dependent on the execution time.
- [K3 platform](../../opensbi/platform/generic/spacemit/)
- [Linux eFuse driver](../../linux-k3/drivers/nvmem/spacemit-efuse.c)

This version is updated to design documents, and not to modify firmware, read actual machine fuse, and write NOR.

<a id="12-op-tee-ftpmとの脅威耐性比較"></a>

## 12. Comparison of Threat and Resistance with OP-TEE fTPM

<a id="121-比較対象と前提"></a>

### 12.1 Comparison target and premise

Comparison date: November 11, 2026 (Japan time).
OP-TEE[optee_ftpm](https://github.com/OP-TEE/optee_ftpm)refers to the general TA configuration.
''', ''', '', '', '', '', '', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', '''''''''''''''''', '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
OP-TEE does not judge that fTPM is installed and running only by existence.
**FTPM implementation, build, operation, normal HUK, and RPMB backend on Jupiter2 are not confirmed in this survey.**
The ARM-derived structure of upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream : upstream ARM-stream : upstream ARM-stream : upstream ARM-stream : upstream ARM-stream ARM-based upstream : upstream : upstream ARM-stream : upstream ARM-stream ARM-stream : upstream ARM-stream ARM-stream : upstream ARM-stream ARM-stream ARM-stream : upstream : upstream : upstream : upstream : upstream ARM-stream : upstream ARM-stream : upstream : upstream ARM-stream ARM-stream ARM-stream ARM-stream : upstream ARM-stream ARM-stream ARM-stream ARM-stream ARM-stream ARM-stream : upstream ARM-based-based upstream ARM-stream : upstream : upstream : upstream : upstream : upstream ARM-stream ARM-stream : upstream : upstream ARM-stream : upstream : upstream ARM-stream ARM-stream ARM-stream ARM-stream ARM-stream ARM-stream ARM-stream ARM-stream ARM-stream ARM-

OpenSBI[Integrated Design](keystone-tpm2-quote-design.md)The limited TPM feature.
PCR, counter, TPM format Quote, AK save, full TPM command processor,
No tampering or authentication equivalent to session, general purpose NV, EK, and physical TPM
The existing SBI 3002 implementation report signature and the unmounted feature are not confusing.

The following is the basis of evaluation. However, the premise is not validated by the actual machine.

- **B1**:Secure Boot that authenticates from BootsROM to OpenSBI, etc., to trusted code.
  Default of old regular version is guaranteed with the anti-rollback.
- **B2**:Isolate eFuse, key RAM, clock/reset, protection control from CPU/DMA/debug.
  Secure Boot can not alter this runtime access limit.
- **B3**:AK and related state are stored in rollback resistant storage.
  SM verifies the reliable root/anchor, state authentication, and static commit of storage.
- **B4**: If the secret bank of eFuse is changed and the existing AK is not decrypted, it is treated as DoS without fallback or automatic playback.
  The fuse change that weakens lifecycle/boot authentication/access control does not include in this DoS-only assumption.
- **B5**: Manage external validators with AK identity, device response, profile, and expiration status with reliable pathways.

The AK and anchor are not fixed in Section 7 and remain as baseline for development.
The product profile that meets B3 is divided, and the only fixed AK is not on the basis of the TPM full state rollback resistance.

<a id="122-比較表"></a>

### 12.2 Comparison Table

Conditional means that configuration, operation, and actual machine verification are required.
The "plan" of the OpenSBI column is not implemented or verified only by the documented measures.
The OP-TEE column is also a general structure, not a specific sampling vulnerability or K3 real-world warranty.

| ID/Threat | fTPM on OP-TEE | Limited TPM function in OpenSBI: Current status and shortage | OpenSBI |
| --- | --- | --- | --- |
| T01 Launched the modified firmware | Conditional resistance if boot chain authenticates to TA/OP-TEE/mon. Only TA signature can not protect the mon | M-mode can be leaked with the remodeling OpenSBI because the secret appears. B1 is not demonstrated | C01 |
| T02 Old Normal Firmware TA | Secure Boot alone does not prevent it, and you need a version policy for each of the programs | It is a secret acquisition and regeneration from the old OpenSBI/provisioning image. Unexpected | C01、C07 |
| T03 Direct read AK/HUK by Linux | TEE isolation, normal HUK, and protection with condition if the shared memory processing is correct | PMP/MMIO denied. All hart, fault emulation, Linux modifications must be verified. | C02、C03 |
| T04 Isolated by DMA, debug, clock/reset operation | SoC bus iso, debug lifecycle, depend on the monn... | GEU, SM RAM, and shared CCU protection are planned. Real-world resources and ownership are not confirmed | C02 |
| T05 trusted code | fTPM TA can be separated from OP-TEE core, etc. as user TA. However, TPM is used for TA infringement and core/mon is infringed to risk the entire | TPM parser/crypto processing also enters M-mode trusted computing base. Failure can spread across OpenSBI/SM | C03 |
| T06 Old snapshot restore of AK/NV state | Depends on storage selection. REE FS alone is missing. You need to set and select RPMB FS correctly. | SPI NOR AEAD+A/B is not available. B3 backend is not selected/Unmounted | C04 |
| T07 Power off, partial write, commit malfunction | You can use the static operation of trusted storage. However, you need to verify the integration with the storage unit/response point of the TPM state. | A/B. Product profile requires storage commit and AK/counter release matching | C04、C05 |
| T08 Misuse of signature API | Controls can be controlled by TPM object attribute, authorization, policy, and command constraints. Depends on configuration and implementation. | Full TPM engine is not available. Only limited Quote entrance and SM construction targets are signed | C06 |
| T09 False and omission of measurement values | PCR depends on whether the input digest is true whether it can protect the extend. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . | Linux IMA measurement does not prevent omitted or false input by infringinging Linux. You need to explicitly indicate the relationship with boot trust | C06、C09 |
| T10 PCR reset/NV counter reset | Depends on locality/authorization/lifecycle rules and storage of TPM | You need to define and verify the rights of reset, clear, and initialization by yourself because it is your own SBI | C05、C06 |
| T11 challenge/Quote replay | Verifier side protocol is required to perform correct nonce and signature verification | nonce, PCR/counter snapshot bindings are planned. Verifiers need to be re-reuse and session | C08 |
| T12 Key generation, AAD nonce, crypto | RNG, cigarette library, platform port. It is not solved by the name fTPM | Normal entropy, GCM nonce, scalar validation, t-per-dete plan. The strength limit of HK16 is also specified | C03、C10 |
| T13 AK replacement, fraud provisioning, revocation | Depends on the authorization and dep-permission of TPM command | Fixed AK only can not force the production to last forever after NOR erasure. External pin and product lifecycle are required | C07、C08 |
| T14 EFuse Secret Bank Changes and Huk Loss | If you have no regular HK required, fallback, the existing state is undecrypted. The boot/protection fuse modification is another threat | The B4 is denied as DoS. The same is not treated as unauthorised values or debug releases. | C01、C02、C10 |
| T15 Rejecting, Restricting Calls, and Mass Requests for Linux | DoS remains in supplicant/Linux dependent I/O and request routes | MTD agency, LOAD preunavailable, busy processing, and shared lock depletion | C05、C11 |
| T16 fault injection, cache/timing, physical RAM observation | Depends on SoC/implementation/attack conditions. Not equivalent to external-resistant Tampa TPM | M-mode is also automatic. It evaluates secret processing, debug, and physical operation. | C10、C12 |
| T17 Platform portability, compatibility, error warranty display | The reference implementation and TA base are reusable, but the K3 port/storage connection is separate validation | Limited TPM format function. Do not disguise TPM2 or physical endorsement | C08、C13 |

K3 reference OP-TEE runs on S-mode trusted domain under OpenSBI.
So**Do not judge that it can only be provided by fTPM TA placement of isota from malicious M-mode OpenSBI**。
This M-mode implementation has no separate user privilege boundary like TA, and the TCB expansion is the main design caution.
On the other hand, the number of actual code and vulnerabilities is not compared, and the number of OP-TEE is always safer/dangerous.

<a id="123-rollback耐性filesystemを採用するための条件"></a>

### 12.3 Conditions for adopting rollback resistant filesystem

This time, ak-store A/B is raw MTD slot backend, not rollback resistant filesystem.
The replacement/addition to filesystem is a design change, and the B3 is not established only with the function name.

Required Contracts:
1. SM will authenticate storage root, generation, and record digest, and don’t trust the Linux “latest” declaration.
2. If you return all SPI NOR images to the past regular image, you will be rejected by unmatched with the protection anchor.
3. AK, as well as key generation, provisioning complete, expired/authorized policy,
   Protects the required persistent state such as TPM reset/restart/NV counter.
   The external policy prevents the rollback even on the external side.
4. Ensures transaction matching of AK and related metadata, not only the staticity of the file unit.
   The old state fallback after the new state is confirmed, automatic demotion to the old backend/development profile is prohibited.
5. Authorize root/anchor initialization, recovery, factory reset, and not misrepresenting the removal as unprovision.
6. If anchor is only MAC-based files in SPI NOR, rollback resistance to all image recovery is not established.
   Independent protection state such as RPMB or equivalent, required to be demonstrated.
   If an external radar is set to anchor, specify the static dependency and fault-time policy and distinguish it from the offline local warranty.

OP-TEE official storage document does not have a rollback protection alone,
The configuration of RPMB FS or REE FS to RPMB is described.
TEE_STORAGE_PRIVATE is a new model for the FS.
The evidence that fTPM uses the intended backend is only "build RPMB".
Check the destination, build settings, fallback, actual device and execution results of TA.

This plan must meet SM-sided storage contracts, which are equivalent to OP-TEE.
If there is no anchor that can be demonstrated by SPI NOR alone, the product profile remains unsupported.
The development implementation of encryption A/B can be continued, but it is not advertise to be local rollback resistant.

<a id="13-opensbi側の対応案と検証"></a>

## 13. OpenSBI

<a id="131-実装対応表"></a>

### 13.1 Implementing Table

Priority P0 is the premise of a product profile that deals with secrets, P1 is a function and operation measures before public,
P2 refers to additional evaluation according to the warranty range. All items are planned at this time.

| Supported ID/Priority | Specific Response | Acceptance Proof |
| --- | --- | --- |
| C01／P0 | BootROM→FSBL→OpenSBI, etc. All authentication routes, version policy, and provisioning image are not expired. Also manage signing key and renewal authorization of the vendor. | Real-machine testing to reject remodeled images and disable the old version even if the signature is correct |
| C02／P0 | hart PMP, GEU/CCU MMIO rejection, DMA/IOPMP, debug lifecycle are established in one place. Unprotected and fault emulation detouring are also rejected. | CPU type readback, non-secret diagnosis, DMA reach and Linux reconfiguration rejection |
| C03／P0 | M-mode input parser is limited to fixed upper and fixed format. Use snapshot after copy to avoid TOCTOU. Check length/PA/overflow. Control call surfaces with heap dependency. | Tests boundary, breakage, and concurrent input from real guest. Host parser fuzz is distinguished as an auxiliary. Do not re-see shared RAM |
| C04／P0 | Rollback resistance storage provider root/anchor and SM side verification are implemented. AK+ related state is combined to the same transaction. | Restore and reject old snapshots of file, both slots, metadata and all media. Non-compliant if not independent |
| C05／P0 | AK/counter is released after a durable commit. It enables the query result after the response loss with the transaction ID. It does not hold PCR spinlock during I/O. | commitRemove values by disconnecting each boundary, sh-switch write, timeout, retry, and rebooting after account success response |
| C06／P1 | SM-constructed Quote exclusive signature, optional digest API prohibited. PCR extend/reset/counter initialization/clear privileges and lifecycle are individually defined | Unauthorized caller, unauthorised reset, non-use signature, snapshot conflicts |
| C07／P0 | Separate production and normal LOAD. Protect provisioning state and re-registration. Not only root permissions are allowed on the basis of authorization. | No. No. No. No. No. of reproduction or re-registration without permission from the old manufacturing image. |
| C08／P1 | Configure verifier to verify external pin, provider/profile, AK Name, refractory, nonce reuse, wire length/signature | AK, old revocation AK, replay, modified context, unsupported profile |
| C09／P1 | The measurement of authenticated boot and Linux IMA-derived measurement are distinguished. The trusted event log/expment handoff is verified and PCR ownership is confirmed. | Detects missing/fake log/order changes in startup measurement. Displays the self-declaration limit of infringing Linux in the result |
| C10／P0 | entropy health, crypto version/advisory, constant time processing, nonce rule, public key recalculation, private erasure and development fallback prohibition | known-ans-sampling test, RNG failure, nonce abnormality, secret log/panic/tamping audit |
| C11／P1 | Implement request input limit, busy/timeout, lock separation and resource limit. | Maintain confidentiality and integrity in large volume demands, daemon stops, long storage, and multiple hart conflicts. Limits of availability guarantees |
| C12／P2 | Fixed the security range of physical and side-channel and added fault detection, signature self-verification, and physical operation limit if necessary | Unrated attack is expressed. Not all fault resistance by signing self-verification |
| C13／P1 | Full reflects differences between TPM, unmounted attributes, state profiles in abilities query and registration metadata | Interoperability with standard parser/independent verifier, no false TPM attributes or warranty indications |

<a id="132-追加テスト計画"></a>

### 13.2 Additional test plans

Maintain the Nak test in Section 9 and add the following. Distinguished practical and QEMU/auxiliary tests.
Not mocking unprovided hardware and PASS of protection.

| ID | RECRUIT | RECRUIT |
| --- | --- | --- |
| CMP-01 | boot-certification and anti-rollback | Rejected signature corruption, unapproved images, and prohibited old versions |
| CMP-02 | Rollback resistant storage | AK/metadata/all SPI NOR old snapshots are added. If the root/anchor is unmatched, it will stop and it will not be deported to the old backend. |
| CMP-03 | atomic commit | AK, authorization state, and counter are automatically switched off and restored to a single matched state. |
| CMP-04 | PARTNERS | Protect the confidentiality and protection from unauthorized PA/length, shared buffer modification, MMIO agency, and all hart unauthorized access |
| CMP-05 | TPM Application and Measurement Route | Unauthorized PCR reset/clear is enabled. Check the handling of false event log and unprecedented measurement |
| CMP-06 | Default | No. No. All erasure, old token, old production image, unauthorized identity is not accepted by external validator |
| CMP-07 | verifier protocol | nonce/session/Name/profile, old signature, another AK, expired AK, |
| CMP-08 | DoS/Resource Depletion | MTD unresponsive, mass demand, concurrent crypto, does not cause secret leakage, state destruction, and returns a recoverable error |
| CMP-09 | Comparative Reproduction | When comparing fTPM, TA/OS/mon/revised, backend, regular HK, and actual measurement results are aligned. Unaccepted |

<a id="133-リリース判定と残余リスク"></a>

### 13.3 Release judgment and residual risk

- Development version: The validation range of encryption A/B, fixed AK, etc. is specified and the genuine HUK/local rollback guarantee is not displayed if it is not demonstrated.
- Product Objectives: Verify the premises of C01-C05, C07, C10 and P1 functions and operation, and then enable the warranty profile.
- After that, when running the trusted M-mode code, unrated physical attack, and Linux DoS are residual risk.
- The key is not correct even if it is safe. The range that Quote proves is limited to the measurement route and verifier policy.
- The undecrypted by the modification of the former Bank of K is handled by DoS, but it does not include the alteration of boot/debug/access control fuse to the same range.

<a id="134-比較の参考資料"></a>

### 13.4 References for Comparison

The following is the upstream document viewed on November 11, 2026. The master is variable,
Fix the use revision when comparing the implementation and actual machine.

- [OP-TEE fTPM README](https://github.com/OP-TEE/optee_ftpm/blob/master/README.md):TA integration of MS reference implementation, additional conditions of d boot.
- [OP-TEE secure storage](https://github.com/OP-TEE/optee_docs/blob/master/architecture/secure_storage.rst):REE/RPMB, backend selection, rollback, I/O and provisioning constraints via Linux.
- [K3 OP-TEE Configuration Survey](optee-milk-v-jupiter2.md):K3 implementation and the scope of unverified verification.
- Fixed commit source of this book section 2: HK/eFuse route of K3.
