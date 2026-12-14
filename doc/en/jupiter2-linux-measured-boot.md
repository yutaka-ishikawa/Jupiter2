**English** | [日本語](../ja/jupiter2-linux-measured-boot.md)

<a id="jupiter2のブート測定対象とpcr割り当て"></a>

# Jupiter2 boot measurements and PCR assignments

The upstream column refers to the U-Boot Measured Boot path for booting Linux
directly (`CONFIG_MEASURED_BOOT=y`). That path extends a TPM as measurements
are made. The UEFI/TCG2 path uses a separate profile.

| What is measured | Upstream U-Boot | Jupiter2 | Where the measurement is made |
| --- | --- | --- | --- |
| OpenSBI, U-Boot proper, OP-TEE Core, and ESOS payloads | Outside this path | PCR 0 | Jupiter2 SPL |
| Selected FIT configuration name and the DTB handed to the next stage | Outside this path | PCR 1 | Jupiter2 SPL |
| Linux Image | PCR 8 | PCR 8 | Upstream PCR assignment. Jupiter2 U-Boot hashes the Image in memory. |
| initrd | PCR 9 | PCR 9 | Upstream PCR assignment. Jupiter2 U-Boot hashes the relocated initrd passed to Linux. |
| Linux DTB | PCR 1 with `CONFIG_MEASURE_DEVICETREE=y` | PCR 1 | Upstream PCR assignment. Jupiter2 U-Boot hashes the DTB after fixups. |
| Linux kernel arguments | PCR 1 from the `bootargs` environment variable | PCR 1 from `/chosen/bootargs` in the final DTB | Upstream PCR assignment. Jupiter2 hashes the string actually passed to Linux. |
| Linux IMA boot aggregate and runtime measurements | Depends on the Linux IMA configuration | PCR 10 | Linux IMA |

[Upstream U-Boot Measured Boot](https://docs.u-boot.org/en/latest/usage/measured_boot.html) ·
[Upstream PCR assignments](https://github.com/u-boot/u-boot/blob/master/boot/bootm.c)

<a id="jupiter2での引き渡し"></a>

## Jupiter2 event log handoff

Build OP-TEE Core, the fTPM TA, and the FIT as a matching set with
`JUPITER2_MEASURED_BOOT=1`. SPL records the initial PCR 0 and PCR 1 events
and uses the OP-TEE DTB to indicate that later events are required.

Immediately before transferring control to Linux, U-Boot proper passes four
digests to OpenSBI through an SBI call, in order: PCR 8 for the kernel,
PCR 9 for the initrd, PCR 1 for the DTB, and PCR 1 for the kernel arguments.
OpenSBI enforces the event types, PCR indices, and order, and appends the
events in reserved protected memory. It publishes the final length after all
events are present. OP-TEE checks that length before exposing the log, and
the fTPM TA replays it into the SHA-256 bank. Linux IMA then measures its
boot aggregate using PCRs 0–9.

Trust in U-Boot's digests depends on the U-Boot binary actually executed
and the stages that precede it. Use the FSBL and combined FIT from the same
build, with the matching OP-TEE Core and fTPM TA.

<a id="qemuの読み出し結果"></a>

## QEMU readout results

Linux 6.18.3 for testing, U-Boot (plu-up) patched on Jupiter2 QEMU (16 hart)
`booti` . The initial 2 events of SPL are injected with the QEMU loader,
U-Boot start address for general purpose RSC-V QEMU and RAM limit are aligned with the memory placement of Jupiter2.
Fixed the image, initrd, input DTB, and initial events, and the startup argument `audit=0` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `audit=1` Switched.

```bash
tpm2_pcrread -T device:/dev/tpmrm0 sha256:0,1,2,3,4,5,6,7,8,9,10
```

The SHA-256 bank is shown below.

| PCR | `audit=0` | `audit=1` |
| --- | --- | --- |
| 0 | `58e2a9440454d4956cd33867c368245098ce386870e16b62da65617563de5290` | `58e2a9440454d4956cd33867c368245098ce386870e16b62da65617563de5290` |
| 1 | `393470638815dd297a024507f03728c714672670c6a813587e936804faa63679` | `9ef8bd3382de1244fbea9ff6c03774a4d2c3f5979458d97413827910b46339a9` |
| 8 | `b69789ee7bbd8d3f76e87e8e4ad154fcd45fb5db2985f41bb351f7720f7e8880` | `b69789ee7bbd8d3f76e87e8e4ad154fcd45fb5db2985f41bb351f7720f7e8880` |
| 9 | `369f30fc6360c13f442a79ca9181209eb611bc2acdd2ca9000862cff868ba34d` | `369f30fc6360c13f442a79ca9181209eb611bc2acdd2ca9000862cff868ba34d` |
| 10 | `dbf2882a936f2257353a9735a5a90f65fce9189ab52aaa8c71d8d812e807a28b` | `2a32754840c490ddcdd5f47d5d63850aad8302f29b89b6c748d6f498ab15e0eb` |


Both PCR 2 and 7 start up zero. Both start-ups match the reading value of all PCRs.
The image, initrd, and bootargs digest output by U-Boot, the memory range of the image for testing,
Initramfs file, SHA-256 of the startup argument displayed by Linux.
The boot_agg-ate of Linux IMA was recalculated from the consolidated PCR 0 to 9 and reflected in PCR 10 was also reflected.
SPL log generation on actual machine, start and log delivery of actual machine FIT including ESOS is not verified.
