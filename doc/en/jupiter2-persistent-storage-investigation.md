**English** | [日本語](../ja/jupiter2-persistent-storage-investigation.md)

<a id="jupiter2のpersistent-storageとnv-counter調査"></a>

# Jupiter2 persistent storage and NV Counter survey

- Date: November 10, 2026 (Japan time). No new machine operation and writing test.
- Cons:**There is no permanent area. K3 has NV Counter.**
  However, it is not yet confirmed that it can be used as a safe storage destination for TPM equivalent accounter.
- Additional investigation: Section 5. NV Counter is ARCN (Non-secure 224 bit/Secure 32 bit) of eFuse bank 5
  Verify the basis for bit consumption. Unconfirmed one-stage encodement and official renewal API.
- Architect:[PCR・counter・Quote Integrated Design Section 9.6-9.12](keystone-tpm2-quote-design.md)。

<a id="1-公式k3-datasheet"></a>

## 1. NK3 datasheet

出典:[k3_ds.md(Fixed commit)](https://github.com/spacemit-com/docs-chip/blob/3ea42a6af47f2595428e2870122829dc5e8fc856/en/key_stone/k3/k3_docs/k3_ds.md)

- commit：`3ea42a6af47f2595428e2870122829dc5e8fc856`。
- SHA-256:`e9a202a1064cd5a4273f6c65b5831f21f7ade63529b72c8b59043bcb863d4032`。
- 2.8.3 eFuse: 4096 bit, 256-bit bank x 16, user customization 256 bit.
- In the function column of the clause **“Supports 256-bit non-volatile counter (NV Counter)”** . . .
- Section 2.2.4: Supports eMMC 5.1 host controller.

These are the specifications of SoC functions, and the residual amount, authority, provisioning, and
Not actual test result showing eMMC and RPMB availability.
In the additional survey, we confirmed the resource assignment of eFuse bank 5 224+32 bit as described in Section 5.
256-bit integer counter can be used. No banking support for 1-stage consumption, update API, and custom customization domains is confirmed.

<a id="2-以前提供された実機ログ"></a>

## 2. Real-machine log previously provided

BASE:[hardware inventory](../../hardware/jupiter2/jupiter2-hardware-inventory.json)Manage hash
`jupiter2-info.tar.gz`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`dmesg.txt`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`running.dtb`。
This is not the result of rereading the log, and it is not the one that was taken by moving the actual machine this time.

```text
[    2.282648] spi-nor spi4.0: supply vcc not found, using dummy regulator
[    2.319323] 6 cmdlinepart partitions found on MTD device d420c000.spi
[    2.319334] 0x000000000000-0x000000020000 : "bootinfo"
[    2.320117] 0x000000020000-0x0000000a0000 : "fsbl"
[    2.320903] 0x0000000a0000-0x0000000b0000 : "env"
[    2.321679] 0x0000000b0000-0x0000001b0000 : "esos"
[    2.322431] 0x0000001b0000-0x000000210000 : "opensbi"
[    2.323182] 0x000000210000-0x000000800000 : "uboot"
```

SPI NOR is used. The boundary of the partition is 0x800000.
However, we do not decide all physical and free space from this point.
The existing area is for boot, so it is not assigned without the account journal.
It is not possible to save flash and detect rewind to the past image.

The eMMC model number, RPMB capacity and key setting were not confirmed from the existing material referred to this time.
The eMMC/RPMB option does not exist on the board.

<a id="3-repository内のefuse定義とop-tee設定"></a>

## 3. eFuse definition and OP-TEE configuration in repository

- [K3 DT source](../../linux-k3/arch/riscv/boot/dts/spacemit/k3.dtsi)} else {
  `fuse@f0702800` efuse bank0/bank7, die ID, etc.
  If you have a DT node for reading, you can't know the secure update API of NV Counter.
- [K3 OP-TEE conf.mk](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/conf.mk)
  } else {`CFG_K3_EFUSE ?= y` and read-only access
- conf.mk `CFG_TE200_USE_DUMMY_OTP ?= y`、`CFG_K3_HUK_ALLOW_UNFUSED ?= y`, ,
  blank fuse: public development
  This is a development setting, not proof that the actual machine's HUK is confidential and provisioned.

<a id="4-次に確かめる事項"></a>

## 4. Next

1. K3 NV Counter programming manual: expression, residual, update unit, authority, lock, power-fail semantics.
2. The fuse lifecycle and public residual/capacity information of the actual machine. No raw secret fuse dump.
3. eMMC, RPMB, RPMB, key provisioning, and authentication I/O routes.
4. OP-TEE/secure processor, the genuine HUK/storage backend/SM access control.
5. Rejected the consistent commit, recovery and rollback of protected counter state and AK blob.

eFuse/RPMB key programing can be inverted. This survey is not implemented.
Check only documents, file-backed recovery in QEMU, and record durability and authority testing on Jupiter2 actual machine.

<a id="5-bit消費型かの追加調査"></a>

## 5. Additional surveys of bit-consuming type or

2026-11-10, the actual code of the public manual and K3 branch was matched.
**There is a basis for handling eFuse's inverted bits instead of the 256-bit integer counter that can be written in normal format.**
However, the code cannot be confirmed until the BootROM encodes the account value used and the formal step update procedure.

<a id="51-k3-manualで領域の内訳を確認"></a>

### 5.1 Check the breakdown of the area with K3 Manual

[''', '', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', '''', ', ', ''', ''''''', '''''''''', '', ', ''''', ', ''''''''''''''''''''''''''''](https://github.com/spacemit-com/docs-chip/blob/3ea42a6af47f2595428e2870122829dc5e8fc856/en/key_stone/k3/k3_docs/k3_usermanual/15_security.md#153-efuse)
The following breakdown is specified for NV Counter in eFuse.

```text
Supports 256-bit non-volatile counter (NV counter):
  224 bits for non-secure modules, 32 bits for secure modules
```

256-bit width eFuse resource is assigned for seure/non-secure instead of general-purpose adder.

<a id="52-k3-u-boot-branchでbankと用途を確認"></a>

### 5.2 Check the bank and use of K3 U-Boot branch

RECRUIT[bender U-Boot k3-br-v1.0.y](https://github.com/spacemit-com/uboot-2022.10/tree/289dc2b7bd25bf9d88ce9e7e263e95234868ca14)。
The default branch of repo is for K1, so I got a fixed commit of K3 branch and confirmed it.

[drivers/misc/spacemit_k1x_efuse.c](https://github.com/spacemit-com/uboot-2022.10/blob/289dc2b7bd25bf9d88ce9e7e263e95234868ca14/drivers/misc/spacemit_k1x_efuse.c)
The following is defined. The file name is k1x, but it is also included in the K3 branch.

```c
#define EFUSE_ARCN_OFFSET (0x2C0) /* bank 5, Anti-rollback Counter Number */
/* struct efuse_data_core */
uint8_t arcnns[28]; /* bank 5: 224-bit Anti-Rollback Counter, Non-Secure Image */
uint8_t arcnse[4];  /* bank 5: 32-bit Anti-Rollback Counter, Secure Image */
```

You can check the ARCN (Anti-Rollback Counter Number) of the bank 5 that matches the 256 bit of the document.
Secure/Non-secure **image** The rollback prevention method is not available to the TPM NV area.
register offset 0x2c0 and the software's flat bank offset space are different.

General purpose of the same driver `efuse_write_bank()` to burn the request bit to the existing data.

```c
efuse_data[byte_offset + j] |= ((uint8_t *)buf)[i + j];
```

`efuse_write_bank_core()` is a high voltage FUSE_BURN_ENABLE and wait for the burn complete.
This code is not a normal addition or overwriting of RAM/flash counter,
eFuse writes to create new bits without revokeing existing one bit.

**However, there is a condition that the general-purpose write entrance is set to bank_start < 8.**
So, you can't say that you can update the accounter using this function as it is to bank 5.
The increment/read-value function, popcount, and thermometer-code decoder for ARCN was not confirmed.
The generic OR/burn process is the basis of eFuse’s nature, and is divided from the official update API of bank 5.

<a id="53-op-teeとlinuxから確認できること"></a>

### 5.3 OP-TEE and Linux

K3 OP-TEE[k3_efuse.h](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/k3_efuse.h), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
[k3_efuse.c](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/k3_efuse.c)
fuse will be provided from U-Boot when manufacturing, and the security world will be stated in the policy called read-only.
The bank offset table of the same code contains the bank 5 as 0x2c0, but it does not implement the counter update.

[Linux driver](../../linux-k3/drivers/nvmem/spacemit-efuse.c)s
`read_only = true`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`reg_read` For recent reading. It is not the basis for NV Counter update.
OP-TEE[versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus versus](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/kernel/nv_counter.c)
The weak API returns an unimplemented error. It does not make the existence of this API name to an implemented evidence of K3 ARCN update.

<a id="54-何回使えるかと設計への影響"></a>

### 5.4 How many times can I use and how it affects the design

Use N bits that can only be updated from 0 to 1 and at least one unuse bits each time you return the account
If you consume, the valid update count from all unspent state is up to N.
It is not possible to update 2^256 times because it has 256 bit as binary integer.

- 1-stage = 1 logical bit consumption, non-secure is up to 224, and Secure is up to 32.
- This is the number of**Conditional Theory Limit**.K3 is 1 bit, and all bits are not available.
- Redundancy/ECC, multi-bit, existing provision, and lock can reduce the number of available steps.
- `count = popcount(fuse)` I have not confirmed the official conversion rules such as the length of the continuous one.
- We did not examine the used bits and residual amount of the machine.

Example `0000 → 0001 → 0011 → 0111 → 1111` is a bit-consuming example,
It is not an example of confirming the actual code of K3.

High frequency NV_IN_MENT, resetCount per boot, Clock checkpoint directly in this area
not adopted for backend to update. As candidate for low frequency firmware anti-rollback/generation anchor
You need to resolve the ownership and application crash with the existing boot chain ARCN first.
For normal counter persistence, we will investigate another recombinable authentication storage (e.g., RPMB that we have confirmed that it is available on actual machine).

<a id="55-残る確認事項"></a>

### 5.5 Remaining confirmation

The following specifications are not "256 bit" to check the bender.

1. ARCN-NS/ARCN-Sec value decoder and 1-stage increment concrete bit update rules.
2. Maximum number of steps in each area, ECC/Redundancy, and blas/invalid pattern.
3. Bank 5 API, Auth, lock, and power failure agonist.
4. The number of used steps at shipping and the scope of the customer’s use.
5. BootROM/secure boot is the condition that the domain is consumed, or is shared with software counter.

The dump of the actual machine burn, lock change, and raw secret fuse is not implemented.

<a id="6-追加調査の取得内容hash"></a>

## 6. Additional investigations in hash

The link to fixed commit is described in Section 5. SHA-256 of raw bytes, including 2026-11-10 acquisition and newline.

| RECRUIT | SHA-256 |
| --- | --- |
| K3 manual 15_security.md | `7543a07e2ac1302a342400fbdae65a5f008aeb98861bb6d3f9d74ddfd83cda84` |
| K3 branch U-Boot spacemit_k1x_efuse.c | `1e4f3b5b43b2588d6a1197e14a89752bce47a9dac2996c9e3ed1772f4fd9127f` |
| K3 OP-TEE k3_efuse.c | `82b4f01a79a2e79e5f48a858d9f656e49d70528b4f203f960bd1adb5e48b922a` |
| K3 OP-TEE k3_efuse.h | `5df6f367fe6fe8e111cba2ca081387dcef3f1053bc8834c0f68e8d0207aac772` |
