**English** | [日本語](../ja/jupiter2-firmware-size-reduction.md)

<a id="jupiter2-opensbiとkeystone-smの容量削減調査"></a>

# Jupiter2 OpenSBI and Keystone SM

Date of investigation: 2026-11-20 (JST). Source Standard:`9889a16ab716a6549da45f2093b22160caa75a37`。
No difference between OpenSBI/SM source and standard commit. In the experiment, use separate output directory and compiler wrapper.
The product build setting, linker script, and PMP protection are not changed.

<a id="結論"></a>

## RECRUIT

**384 Highly expected to be placed in KiB's OpenSBI compartment. SM as the same function setting `-O2` If you specify
The final ITB was 271,903 bytes and 393,216 bytes were able to afford a 121,313 bytes.**

The SM build at the time of investigation does not have an optimization specification, and the normal default value of Clang `-O0`. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
Then, makefile and SM build script `KEYSTONE_SM_OPT_LEVEL` Add the default value of build to 2.
OpenSBI `-O2` The real guest recursion of the context switch, PMP, IPI, timer, and MP.
It is necessary before using the actual machine.
This experiment is until compiling, linking, packaging, and capacity confirmation, and QEMU guest and actual machine start are not verified.

<a id="測定条件と結果"></a>

## Measurement conditions and results

In the user failure log, ITB was 533,191 bytes, excess 139,975 bytes.
''' build' is BIN 532,392 bytes, ITB 534,047 bytes.
The user's ELF, toolchain, and FIT tool version are not acquired, so it is not handled as same binary reproduction.
Comparing the actual size of the final ITB, including the difference between FIT header and padding.

| SM compile | .text | BIN | Final ITB | 384 Affordable KiB |
| --- | ---: | ---: | ---: | ---: |
| Pre-modification (no optimization) | 214,296 | 532,392 | 534,047 | −140,831 |
| `-O2` | 178,312 | 270,248 | 271,903 | 121,313 |
| `-Os` | 169,176 | 270,248 | 271,903 | 121,313 |
| `-Oz` | 168,472 | 270,248 | 271,903 | 121,313 |
| `-Os -ffunction-sections -fdata-sections` | 163,296 | 270,248 | 271,903 | 121,313 |

All units bytes..text is the total value that has final linking SM and OpenSBI.
[CSV of SHA-256 and measured values](../jupiter2-firmware-size-measurements.csv)specified.

Common Condition:

- Clang/LLD/LLVM 19.1.7（Debian `19.1.7-22+b1`）、mkimage/dumpimage 2023.01。
- `k3_keystone_audit_defconfig`, SM, sampling/ABI, existing rv64imafdc_zicsr_zifencei/lp64.
- SM trace invalidation,`K3_PMP_BOOT_TRACE=1`、crypto provider unavailable、RNG auto。
- Multimem enabled, FID disabled for verification. configs such as MPXY/OPTEED/RPMI/HSM are not deleted.
- 30/30/month of the candidate for each SM candidate, compile success of the translation units, and OpenSBI link success.
- Use existing ITS as it is. load/entry `0x100000000`、compression none。

<a id="なぜ約256-kib小さくなるか"></a>

## Why 256 KiB Smaller

[SM compiler](../../keystone/sm/tools/k3_rv64_compile_audit.py)When investigating `flags`:
`-O` There is no specification, and the function and data unit section were not specified (currently O2 is added).
[OpenSBI Makefile](../../opensbi/Makefile)Normally in build `-O2` Use section split and GC.
Since SM is relocatable object that is compiled in another process,`-O2` not applied to SM.

More[fw_base.ldS](../../opensbi/firmware/fw_base.ldS)PMP RX/RW separation
There is a processing to place the formatted area into the idem boundary of 2 from the size of text/rodata/dyn/rela.dyn.
It is not only that the machine language is reduced to 36 KiB, but also the boundary is greatly effective.

| RECRUIT | Current | SM `-O2` |
| --- | ---: | ---: |
| `.text` | 214,296 | 178,312 |
| `.rodata` | 47,384 | 47,424 |
| `.rela.dyn` | 12,216 | 12,168 |
| `.data` Start address (offset on link) | 524,288（512 KiB） | 262,144（256 KiB） |
| `.got` From the end `.data` Blanks until the last minute | 244,512 | 19,296 |
| `.data` Size | 8,088 | 8,088 |

BIN keeps the address intervals on the way, so large blanks are also file size.
`-O2` 262,144 bytes
`-Os` s `-Oz` to use the same data end as the same 256 KiB boundary even if text is further reduced,
The length of this BIN/ITB is the same. The content and SHA-256 are not the same.

`.bss` This time, 33,424 bytes, but NOBITS, and raw BIN is not as easy as 33 KiB.
ELF debug information is not the capacity factor of raw BIN. Actually, the standard ELF is strip-debug and
Convert BIN to confirm that the original BIN matches the byte.

<a id="削減候補の判断"></a>

## Decision on reduction candidates

| RECRUIT | RECRUIT |
| --- | --- |
| SMART `-O2` Add | First priority. This is only the same. The same level as the OpenSBI side does not include the function config change |
| SMART `-Os`／`-Oz` | The final file length is the same as O2. The performance and timer response are measured separately. |
| Function and data section split | Second stage. Enables unrefered part of GC. The final ITB length is not even less, so it is not required to precede. |
| Reduce trace/loquet | Aid candidate. This time I left SM trace off · PMP boot trace on. I don't need to cancel the diagnostic function first |
| Sharpen OPTEED and unusable device driver | No need for the first time. Only when you depend on the board DT/RPMI, check the future OP-TEE co-op requirements and make another profile. |
| Sharpening crypto implementation | No need to be done. This time, keep it as existing provider-unavailable. The function guarantee of attestation/sealing is not added. |
| strip debug information | This is not effective for raw BIN/ITB reduction |
| Loose linker 2 idemance alignment | No. Change the consistency with PMP area division, hash range, loader, etc. |
| Compression, LTO, NOR partition expansion | No need for this capacity. If you are using FSBL/replacement/asm/PMP, you can design the impact on the FSBL/replacement/asm/PMP separately. |
| PMP/HSM/Disable gate when failure | No. Do not confuse the capacity and isostatic conditions |

`sm_init`、`pmp_set_global`、`k3_keystone_pmp_assert_active`、`k3_keystone_timer_enter`、
I confirmed that the 'HSM start', the Keystone SBI handler' and the 'Hydron' of the 'Hydron' are still in the O2 version.
This is a static check of the connection, not an execution proof that it works properly for protection or functionality.
Because optimization can surface potential undefined behavior and inline asm limitations,
The product is not adopted as actual equipment only by the capacity.

<a id="o2候補の再現手順"></a>

## O2 Candidate Reproduction Procedure

Run the reposity root of the development host. LLVM, Clang, LLD, and FIT tool are
[Contact Us](milkv-jupiter2-stack-install.md)Add to dependencies.
Specify unusable work destinations without using existing build directories.
The following is a comparison procedure using the compiler wrapper during the survey. Since the current build is already O2,
Normal use `make opensbi JOBS=4` wrapper.
If you want to reproduce the baseline before the change, you can directly use compile script.`--opt-level 0` Specify.

```bash
set -euo pipefail
STUDY="$PWD/work/firmware-size-o2"
test ! -e "$STUDY"
mkdir -p "$STUDY/objects"
CLANG_REAL=$(command -v clang)
printf '#!/bin/sh\nexec "%s" "$@" -O2\n' "$CLANG_REAL" > "$STUDY/clang-o2"
chmod +x "$STUDY/clang-o2"
KEYSTONE_MULTIMEM=1 KEYSTONE_VERIFICATION=0 \
python3 keystone/sm/tools/k3_rv64_compile_audit.py \
    --opensbi "$PWD/opensbi" --output "$STUDY/objects" \
    --compiler "$STUDY/clang-o2" --rng auto --crypto unavailable
ld.lld -m elf64lriscv -r -o "$STUDY/sm-combined.o" "$STUDY/objects/"*.o
bash scripts/build_opensbi_link.sh "$PWD/opensbi" "$STUDY"
FW="$STUDY/build-opensbi-k3-keystone/platform/generic/firmware"
llvm-size -A "$FW/fw_dynamic.elf"
python3 scripts/build-jupiter2-install-image.py \
    --firmware-only --firmware-bin "$FW/fw_dynamic.bin" \
    --capacity-bytes 393216 --output "$STUDY/package"
python3 scripts/check-jupiter2-install-capacity.py \
    --capacity-bytes 393216 --image "$STUDY/package/bundle/firmware/fw_dynamic.itb"
```

When comparing the same conditions as baseline, KEYSTONE_SM_TRACE/crypto etc. of unset are not inherited from the environment.
ssmw compile call `--trace` not to be specified, it is explicitly stated that crypto unavailable is not specified.

<a id="正式採用までの作業"></a>

## Work until official adoption

1. Implemented: Makefile `KEYSTONE_SM_OPT_LEVEL ?= 2` export and from SM script
   Script `--opt-level` Pass to. If not specified, it will be 2 even if it is directly called.
   `sm-build-options.json` Save compiler/surges to.
   Rebuild O2→O0→Default O2 at the same output destination, and confirm that the capacity and record are switched.
2. Relink the O2 version and re-measure the final ITB with the actual toolchain/ITS.
   393,216 bytes and below to save hash of source/config/ELF/BIN/ITB.
3. Check the recursive of existing suites, robustness, Sstc on/off, 2/16 hart at the corresponding QEMU guest.
   Separates the known FAIL and new FAIL and does not use compile/link success as a guest PASS.
4. Check the conditions of actual machine input DT, X100/A100, PMP, whole hart IPI, M_TIMER, load range etc.
   The unconfirmed condition is not determined by the amount of the space.
5. [Real-time machine introduction and recovery procedure](milkv-jupiter2-stack-install.md)Follow and check the actual machine in a resizable order.

BIN 270,248 bytes, final ITB 271,903 bytes, and successfully inspected the capacity.
The optimization default value has been changed to O2. QEMU guest is not executed.
No new feature failure, and no optimization and linker alignment were identified as a capacity factor.
