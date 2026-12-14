**English** | [日本語](../ja/jupiter2-zkr-investigation.md)

<a id="milk-v-jupiter-2のzkr対応調査"></a>

# Milk-V Jupiter 2

Investigation Date:2026-11-08.

<a id="結論"></a>

## RECRUIT

**The basis for Zkr can be used on the board of Jupiter 2 at this time is not confirmed.
SBI 3001 is a non-compliant Zkr and the source is checked separately.**

This is not a rule that “seed CSR is absolutely not present in silicon”.
No declarations are available for any of the provided real-machine information, K3 CPU definition, or official product materials.
The conclusion that the actual M-mode does not have the result of the execution of seed CSR, so it can not be judged that it can be used.

QEMU `zkr=true` What can be used if you want to write or that OpenSBI has Zkr code?
The K3 hardware support is not shown. It is useful in the K3 branch of the same OpenSBI.

<a id="照合した証拠"></a>

## Consolidation evidence

| RECRUIT | Facts Verified | Determinable range |
| --- | --- | --- |
| User-provided real-world information | X100 is hart 0–7, A100 is 8–15. Linux is common, but zkr is not. | Zkr is not declared in the provided execution environment. |
| Repositivity `linux-k3/.../k3-cpus.dtsi` | 16 CPUs have a riscv,isa-extensions. X100/A100 is not zkr. zkt and vector crypto are available. | This K3 CPU definition does not advertise Zkr. |
| Milk-V official website GitHub source | Check the K3/ YAMAHAA23 signage of Jupiter2. No Zkr/seed/TRNG declaration on the confirmed Jupiter2 page and docs. | It is not possible to say Zkr only from the product page. |
| SpacemiT OpenSBI K3 Branch | The zkr detection and msec. SSEED setting are available at detection. The K3-specific Zkr activation, random number, and TRNG provider are not found. | There is a conditional response on the software side, but it is not a proof of actual machine support. |
| YAMAHA-V Official YAMAHA A23 Specification | Zkr is the optional extensions / expansion options of YAMAHA 23S64. | RVA23 compliance does not mean Zkr required. |
| 3rd party K3/X100/A100 real machine log | zkr is not included in each hart mount of the board K3-CoM260. | Subsidy. Not substitute for Jupiter2’s actual survey. |

Summary of provided information / source file hash
[Inventory](../../hardware/jupiter2/jupiter2-hardware-inventory.json) See
CPU definition [k3-cpus.dtsi](../../linux-k3/arch/riscv/boot/dts/spacemit/k3-cpus.dtsi)。

`Zkt` provides a random number in an extension on the execution time `Zkr` ???????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????
The existence of seed CSR is not possible even if cryptographic commands and vector crypto exist.

<a id="公開資料の参照先と調査版"></a>

## References and Research Editions of Public Materials

Since the connection to the Milk-V site was HTTP 403 in this environment,
I checked the official GitHub site source.

- [Milk-V Official Jupiter2 Product Page Source](https://github.com/milk-v/milkv.io/blob/0b9a83599c02047731e48e725a40ee941010265d/src/pages/jupiter2/index.js)
- [Milk-V Official Jupiter2 Overview](https://github.com/milk-v/milkv.io/blob/0b9a83599c02047731e48e725a40ee941010265d/docs/jupiter2/overview.md)
- [SpacemiT OpenSBI K3 Branch](https://github.com/spacemit-com/opensbi/tree/ad6091fd16c4d4a445168f6a479e1b8aadb4931c)
- [Zkr detection and seed access control of the smart OpenSBI](https://github.com/spacemit-com/opensbi/blob/ad6091fd16c4d4a445168f6a479e1b8aadb4931c/lib/sbi/sbi_hart.c)
- [YAMAHA-V Official YAMAHA A23 Specification](https://github.com/riscv/riscv-profiles/blob/e030b70992447784ad9081045d47ce6e278f381e/src/rva23-profile.adoc)
- [Subsidy: K3 each hart cpuinfo of third parties](https://github.com/sanderjo/SpacemiT-K3-X100-A100/blob/7a75d9d634ff6cd6602ba6c296bbe821bf188e10/proc-cpuinfo.md)

<a id="なぜlinuxの表示だけでは完全に断定できないか"></a>

## Why you can’t completely determin the Linux display alone?

CPU hash information depends on DT, firmware kernel recognition and public policy.
The unlisted extension remains physically unlisted.
Also, even if you read seed from the Linux app and become illegal instruction,
You may not have access to U-mode, but you may not be able to prove that you are not compatible with your hardware.
You can use M-mode even if you run Linux command on root.

OpenSBI sets SSEED only if Zkr is found.
In DT, Zkr is not declared, it is not possible to use this conditional processing on the basis.

<a id="実機で確定する方法"></a>

## How to confirm with actual machine

First, check the response with the X100/A100 radar/TRNG/seed specification of the bender.
If you do not know the actual machine diagnosis, please conduct it as M-mode diagnosis of OpenSBI.

1. Prepare a diagnostic path that can be returned from illegal instruction.
2. Access CSR 0x015 with the X100 and A100 group.
   Simple CSRRS reading is not used because it can be a illegal specification even if it has Zkr implementation.
3. Record CSR access success and OPST’s ES16/WAIT/BIST/DEAD.
4. If ES16 is pulled, the route seed is executed by the hart.
   WAIT/BIST is waiting for preparation, DEAD is not a proof of randomness available.
5. If you use 3001 in all hart, you will finally see the results of all hart.

Diabetes are not substitute by adding zkr to DT.
In this survey, the actual M-mode command is not executed, and the above results are not obtained.

<a id="sbi-3001計画への反映"></a>

## Reflections on SBI 3001 Plan

- QEMU: Continue to use existing Zkr/seed/crypto backend.
- Real: Zkr is not required, but TRNG/Security Engine of the bender,
  Check the M-mode service and RTI random number function to connect to the checked provider.
- Zkr backend is available only if Zkr is confirmed by the specification and actual measurement of the bender.
- Adding a sampling name does not replace the source with fixed value, timer value, hash alone, etc.

RECRUIT [SBI 3001 Transplantation Plan](keystone-sbi-3001-plan.md) See

Candidates and selection policies for models without Zkr
[Random number source fallback design](keystone-random-fallback-design.md)See

In addition, I checked the WTM RNG driver different from Zkr to the Vendor OP-TEE.
[Security Engine](jupiter2-security-engine-rng.md)See
Even if it is not Zkr, there is a specific supplier candidate for the actual machine.
