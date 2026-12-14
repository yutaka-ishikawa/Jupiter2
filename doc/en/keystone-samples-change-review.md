**English** | [日本語](../ja/keystone-samples-change-review.md)

<a id="samplesとkeystone元ソースの差分評価"></a>

# Difference evaluation of samples and Keystone original source

2026-11-09 (Japan time). The comparison source is in this repository `keystone/examples/`, ,
This document is not a document that determins the defects and inferiority common to the upstream version.
commit `3054460c4` Git tree, original examples
`8052282e231f8cbc9bba04c10ed4ee9f9248275f`.Ex-examples does not change.

<a id="評価方法"></a>

## Evaluation Method

- **RECRUIT**:Improved the correctness of failure detection, normal ABI, uninitialized values, etc.
- **RECRUIT**: Determined by the current K3, SDK, toolchain or user-specified build method.
  It does not mean that it is inferior to the original environment.
- **Deterioration/Function Reduction**:The setting, interface, meaning of measurement, the execution path and load condition were lost.
- **negotiable**:The format, prototype arrangement, etc., does not show the superiority of the execution function alone.
- Write both advantages and disadvantages for one change. QEMU PASS does not judge performance improvement.

<a id="ソースごとの比較"></a>

## Comparison by source

| RECRUIT | RECRUIT | Reasons and Judgment Details |
| --- | --- | --- |
| keystone/examples/hello | samples/helloworld | [helloworld/CHANGES.md](../../samples/helloworld/CHANGES.md) |
| keystone/examples/hello-native | samples/hello-native | [hello-native/CHANGES.md](../../samples/hello-native/CHANGES.md) |
| keystone/examples/attestation | samples/attestation | [attestation/CHANGES.md](../../samples/attestation/CHANGES.md) |
| keystone/examples/tests(9 examples) | samples/tests | [tests/CHANGES.md](../../samples/tests/CHANGES.md) |

<a id="attestorのループは復元した"></a>

## attestor loop restored

Restore and Book Rating commit:[715228dcf](https://github.com/yutaka-ishikawa/public/commit/715228dcf7ca4aeb3b1694fb4e69f58dde4cab74)。

The initial integration loop removal was not necessary for reporting ABI or key calibration.
Restored the following shared nonce copy of OCALL, two times in 1-10000 loops, 5000/10000.
This will return to the next two hosts/RESUMEs.
Inspection of failures such as OCALL and maintaining non-zero improvement.

This loop is meaningful to check load and round-trip operation, but there is no acquisition or agglomeration of watches.
not to guarantee the number of orders after a certain real-time or optimization, but to test
Not a test called 10000 times. The original author's intention is not determined by the code alone.

<a id="共通runnerビルドの評価"></a>

## Evaluation of common building and build

| RECRUIT | RECRUIT | Judgment and Remaining Issues |
| --- | --- | --- |
| SDK status, exit value, report validation, DESTROY failure to zero | Automatic executing detects failure | Improvement. Rejecting false retval, mispublic key, and disabled provider is confirmed in real QEMU |
| Using external metadata | qemu-dev identity and SM measurement contract | Improves conformity and operationality. It requires protection and authenticity of external pins. It is not safer than the original fixed pin. |
| Consolidate implementation and main to common Ver.hpp | Reduced Duplicates | Duplicates are reduced, but degradation is degraded. Normal .cpp and API separation is preferred |
| Select the behavior of attestor etc. with the executable file name | Simplify commonization | Design degradation. The explicit mode is better. The current code changes with the rename. |
| Add verifier dependencies to all users | Single-sampling sharing | Extra dependence on non-cicryptal cases. Degradation of dependencies. Not specified in size and performance |
| CLI reduction such as old memory specification, measurement, load-only | Simplify commonization | Functional degradation. Not essential for integration. This time, it is not explicit as a reconstruction. |
| Unified fixed memory values | Small scale | The number of resources is mixed as shown in the table below. |
| Commonizes string display and OCALL return values | byte to output based on length | The boundary is improved, but the compatibility with the old display and printf return value is reduced. |
| CMake App Definition → GNU Make | To the development method of user specification | Fits to the request. Use CMake for Soul/Eyrie. Do not judge the superiority of the method alone |
| Reuse of standalone SDK/runtime | Only app repetitive build | Advantages of convenience. Note that rebuild conditions are required when profile is switched or separate, and not the top compatibility of the function. |
| Expanding with snapshot/checksum, arrangeing arguments and dependencies | Known makeself pipe problem avoidance and rebuild | Improvement of procedure. Checksum inspection is not a proof of SM execution |
| K&R, braces, main(void), tab placement | To the specified style | Neutral. Do not insist on performance improvement and vulnerability resolution at all |

<a id="明示的に変更したメモリ要求"></a>

### Explicitly changed memory requests

| RECRUIT | ORIGIC FREE / UTM | u t u t u t u t u t u t u t u t u t u t u t u t u t u t u t u t u t u t u t u t u t u t u t u t u u t u u t t u t t u t u u u u t u t t t u u u u u u u u t t t u u t t t t t t u u u u t t t t u u u u u u u u u t u u t t u u u u u u u t t u t t t u t t u t t u u t t u u t u u t t u u t t t t t t t u u t t t u u t t t t t t t t t t t t u u u u t t t u t t t t t t t t t t t t t t t t | RECRUIT |
| --- | --- | --- | --- |
| hello | 256 KiB / 256 KiB | 2 MiB / 256 KiB | free request increase. It is not a bulking confirming that it is essential to hello |
| hello-native | 1 MiB / 1 MiB | 2 MiB / 256 KiB | Free increase, share capacity decrease. Improvement cannot be determined at once |
| attestation | 48 MiB / 2 MiB | 2 MiB / 256 KiB | Reduced demand and extended space |
| tests | 48 MiB / 2 MiB | 2 MiB / 256 KiB | PASS is a small example. It is not a setting to reproduce the original load condition. |

These are the requirements for the SDK and are not the actual EPM securing size including the rounded allocator.
ELF・CRT・heap placement・compiler differences also the measurement value will change.
It does not guarantee compatibility with the measured dependency sealing key.

<a id="今回の対応と未対応"></a>

## This response and unsupported

This time, I actually returned the order of processing with the loop value OCALL and nonce copy of attestor.
CLI, print return value, common index split, file name dependency, memory setting, fiber-bench cycles measurement,
The total ELF condition of long-nop is not restored.
Especially, changes to rdtime are not reflected in the original Benchmark result, with improved feasibility and reduced cycles measurement function.

Normal report length, status inspection, uninitialized value correction, failure non-0 transmission,
ABI adapts to the current SDK. Function reduction is handled as another judgment, and it is not called "improvement".

RECRUIT[Integration Description](keystone-examples-integration.md)、[Normal validation results](../../samples/results.md)、
[Loop Restoration Trail](../../samples/evidence/loop-restored.json)See
