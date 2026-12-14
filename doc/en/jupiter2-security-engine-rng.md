**English** | [日本語](../ja/jupiter2-security-engine-rng.md)

<a id="jupiter-2--k3のsecurity-engineをsbi-3001へ利用する案"></a>

# Jupiter 2 / K3 Security Engine for SBI 3001

Investigation date:2026-11-08. The result of confirming the public source, and RNG acquisition of actual machine is not executed.

<a id="結論"></a>

## RECRUIT

**K3 dedicated hardware RNG driver is added to the Vendor OP-TEE.
The Zkr-compliant Jupiter 2 is a powerful plan to reuse this implementation.**

The previous survey is mainly for OpenSBI, Linux and product materials, and is up to the implementation of the K3 platform of the Vendor OP-TEE.
I was not chasing. This time `k3_prng.c` Checked the security engine definition, clock control.
Update the status of the survey that "not found available implementations".

However, the description of the dedicated secure CPU is, the encryption/RNG engine,
OP-TEE's trusted domain, RT24 management core is distinguished.
This source only does not determin the status of the independent secure CPU configuration and actual machine operation.

<a id="確認できた構成"></a>

## Checked configuration

| Configuration elements | Verified with public sources |
| --- | --- |
| RT24 ×2 / ESOS | Energy Service OS. For real-time operation. It is not a safe OS. |
| WTM-based RNG | OP-TEE platform definition `K3_TRNG_BASE=0xf0703800`. Special driver available. |
| TE200 crypto engine | K3 platform `0xf0718000` and the encryption driver. It is handled separately from RNG. |
| K3 OP-TEE | `CFG_K3_PRNG ?= y`, when enabled `CFG_WITH_SOFTWARE_PRNG ?= n`。 |
| OpenSBI | `fdt_mpxy_opteed.c` OP-TEE dispatcher is available to pass MPXY. |
| U-Boot | Load opte.itb in K3 and pass the DT settings of trusted- sampling/MPXY to Linux. |

The K3 configuration of OP-TEE uses the trusted domain under RSC-V S-mode, 16 core, and OpenSBI.
OP-TEE is not a configuration that runs on RT24.

<a id="既存rngドライバの内容"></a>

## Existing RNG Drivers

`core/arch/riscv/plat-k3/k3_prng.c` The following is implemented.

- `hw_get_random_bytes()` and initialization at startup.
- WTM RNG FIFO/PRNG control register, 32 bit data register readout.
- Ready, error return, and omission.
- Re-enabled and re-initialized when shared clock is closed.
- DMA path for CPU readout and a certain size or higher.

driver name and control content is hardware **PRNG** To point to the route.
The TRNG is a constant name, and it is not determined that the value returned is unprocessed.
Initial seed, internal reseed, conditioning, and output by startup are confirmed separately by specification and actual measurement.
It is not possible to handle even if it can prove cilitary quality by simple continuous output inspection.

<a id="案a既存ドライバの小さいcpu読み出し経路をsmへ移植"></a>

## A: Transplants the small CPU read path to SM for existing drivers

The current Keystone sole configuration is recommended.

```text
SBI 3001 → Keystone SMのchecked provider
         → WTM RNGのclock/初期化/ready確認
         → MMIOから32 bit値を必要数取得
         → statusと乱数値を分離して返す
```

The output of 3001 is 8 bytes, so don’t use DMA at first.
DMA buffer, cache maintenance, and SEC_CIU control are not allowed.
No need to start the whole OP-TEE.

OP-TEE mutex/timeout/MMIO wrapper for transplantation, OpenSBI/SM lock/timer/I/O helper
replace. Because reading MMIO without checking the clock state can stop,
Bender `k3_ccu_ensure()` Check the corresponding steps.
If the API is not available, the checked API fails and tells it to Eyrie.

MMIO address is not complete. Check the access rights and clock/reset of the actual machine,
Decide the ownership policy that Linux and OP-TEE independently reset and not read.
If DRBG is used together, check the set/reseed specification of this RNG and use it as entropy source.

<a id="案bop-teeの乱数サービスを呼ぶ"></a>

## B: Calling the random number service of OP-TEE

If you use existing OP-TEE with a product, you can also think of the configuration that owns RNG on the OP-TEE side.
OP-TEE `core/pta/hwrng.c` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `CFG_HWRNG_PTA` We have a service to choose from.
GET_ENTROPY `crypto_rng_read()` . . .
Identify whether the PTA is actually enabled in K3 or the corresponding call is running.

```text
SBI 3001 → SM/OpenSBIの専用bridge
         → OP-TEEのRNGサービス → K3 RNG driver
```

However, existing MPXY assumes the request from S-mode and the context switch of trusted/untrusted domain.
It is not established only by calling existing MPXY handler as a function from M-mode SM processing.
You need to design the resident state of the dedicated bridge, the request source identification, the buffer, the re-entry, and the PMP/sampling.

Keystone assumes the ownership and whole hartsync of OpenSBI and PMP entries.
Please check that the PMP can be used with the PMP set by the OP-TEE command line switch.
Therefore, the work range is wider than the draft A in the current configuration.
The only route that can be done to the TEE driver and tee-supplicant on Linux is not identical to the SM-specific random number.

<a id="rt24--rpmiを使う案との違い"></a>

## Differences from RT24/RPMI

ESOS K3 RPMI implementation includes clock, voltage, power domain, RTC, HSM, sysreset, etc.
SpacemiT codes that were investigated were not able to check random numbers.
There is no random number supplied by the other CPU called RT24.

If you are using RT24, check the accessibility of RNG and check the corresponding service with ESOS
Add to both OpenSBI. If you choose to use the existing WTM driver directly,
Only the device owner is consolidated to the management firmware.

<a id="移植計画への反映"></a>

## Reflections on transplantation plans

- Continue to give priority when Zkr is actually available.
- The non-Zkr pathway of Jupiter 2 is the first candidate for the CPU read and transplant of WTM RNG.
- In the configuration already using OP-TEE, consider the combination design of the draft B to avoid double ownership.
- In the actual machine, check clock/ready/read/timeout first and repeat it with multiple hart.
- After confirming the initial seed/reseed specification of RNG and the actual return value, connect to 3001.
- The verification is done in real SBI and real SM paths, and it does not return to simulated CSR/PMP trials.

The survey was confirmed to be reusable**Presence of concrete K3 implementation**。
RNG operation in current Jupiter 2, operation of OP-TEE/PTA, and random number quality are not yet confirmed.

<a id="参照ソース"></a>

## Reference Source

See both of the following fixed public source research.

- [SpacemiT OP-TEE K3 RNG driver](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/k3_prng.c)
- [K3 platform setting, RNG/TE200 address](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/platform_config.h)
- [K3 OP-TEE build configuration](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/conf.mk)
- [K3 clock control](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/k3_ccu.c)
- [OP-TEE hwrng PTA](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/pta/hwrng.c)
- [OpenSBI OP-TEE MPXY dispatcher](https://github.com/spacemit-com/opensbi/blob/ad6091fd16c4d4a445168f6a479e1b8aadb4931c/lib/utils/mpxy/fdt_mpxy_opteed.c)
- [U-Boot K3 OP-TEE DT generation](https://github.com/spacemit-com/uboot-2022.10/blob/289dc2b7bd25bf9d88ce9e7e263e95234868ca14/board/spacemit/k3/k3-optee.c)
- [U-Boot K3 trusted-](https://github.com/spacemit-com/uboot-2022.10/blob/289dc2b7bd25bf9d88ce9e7e263e95234868ca14/arch/riscv/dts/k3-optee.dtsi)
- [ESOS Roles and RT24 Configuration](https://github.com/spacemit-com/esos/blob/e5cd04556b98c0054256f165cc2c6d4d25326a15/README.md)
