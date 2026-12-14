**English** | [日本語](../ja/jupiter2-fsbl-measured-boot-verification.md)

<a id="jupiter2-fsbl-measured-boot-検査手順書"></a>

# Jupiter2 FSBL Measured Boot

<a id="準備と取得する証跡"></a>

## Preparing and acquiring trails

1. [RECRUIT](jupiter2-fsbl-measured-boot-design.md)Fix PCR assignment, event type, measurement range. FSBL, integrated FIT, DTB, TA, Linux, OpenSBI/SM, setting, TPM, 4 bank, reservation area.
2. List the selected configuration and measurement range of the target firmware and specify each SHA-256 on the host. Save the sampling of the entire FIT and the payload unit separately.
3. Save UART, binary TCG log, log length, analysis result, PCR value per startup. QEMU injection log and actual machine FSBL generation log are saved in another test record.

<a id="検査項目"></a>

## Inspection

| ID | RECRUIT | Procedures and Passing Conditions |
| --- | --- | --- |
| MB-01 | Host SPL | Creates the same input log twice. Check headers, SHA-256 banks, PCRs, order, target name and digest with independent decoder, and match the design table and pre-calculation values. Check that the SPL size and load area are in existing limits. |
| MB-02 | 16 hart QEMU | Launch the known normal log in the reserved area. OP-TEE receives a specified length byte column from the address above 4 GiB, and fTPM processes all. QEMU trials that do not use the bootable FSBL record FSBL generation unverified. |
| MB-03 | QEMU / Start of real-machine RAM | Cold boot and fTPM. Play the log and play all target PCR `/dev/tpmrmN` The actual value of the OP-TEE is calculated. The actual length of the FSBL is matched with the received length of the OP-TEE. |
| MB-04 | Host/Real RAM | Change the startable known separate build to one target and start FIT. The digest of the corresponding event changes and matches the PCR played from the beginning. If the target is multiple, the difference is specified and retested. |
| MB-05 | QEMU | Make sure to check empty log, length mismatch, fixed-based mismatch, out of reservation range, unsupported bank, and overload. You can get the reason for determining the test without returning the measurement. Check the recursion of the existing normal startup configuration. |
| MB-06 | QEMU / Start of real-machine RAM | Close and reopen TPM devices with the same start. Make sure that the target PCR is not reextended. Normally, restart and re-input are performed, and match the result of playback according to the Startup policy designed. |
| MB-07 | Launching real-time RAM | FSBL to Linux is collected and the number of objects that FSBL has been issued, the length of the log, the reservation and protection of OpenSBI, the receipt of OP-TEE, and the registration of fTPM. The corresponding PMP/IOPMP setting is confirmed that the protection area is not normally written in the world or DMA. |
| MB-08 | QEMU / Start of real-machine RAM | Create, execute, and destroy Keystone Enclave, check the usual command of fTPM, and the existing stop of startup. In the IMA enabled configuration, PCR 10 is updated by running measurement and it can be distinguished from the boot measurement PCR. |
| MB-09 | Launching real-time RAM | Return from the development version to the standard FSBL/FIT pair, and check the Linux launch of the standard configuration in UART. |

<a id="最初のfit接続をuartで検査する"></a>

## Checking the first FIT connection with UART

To Reference Builder `--spl-measurement-log` FSBL is activated and
`J2MB FIT log bytes=` and then `J2MB <16進データ>` Get a line.
In the UART file, log this test once and extract it as follows:

```sh
awk '$1 == "J2MB" && NF == 2 { print $2 }' uart.log | xxd -r -p > spl-fit-eventlog.bin
wc -c spl-fit-eventlog.bin
python3 scripts/jupiter2-measured-boot-replay.py spl-fit-eventlog.bin
```

Consolidate the length of the extract with the UART length display. In the order of OpenSBI, U-Boot
There are two events for PCR 0, and the digest is loaded with the actual data
Make sure to match. If OP-TEE is included, the Core loaded
Determine the byte column and ESOS will match the entire ELF deployed to RCPU.
PCR 1 contains the configuration name including the NUL end and packaged DTB with 0 cell length of log
Digest. DTB is not a value after Linux startup, but SPL is to OpenSBI
Get the value at the time of passing control. The reflection to PCR is done by a subsequent inspection.

<a id="固定領域の検査"></a>

## Inspection of fixed area

The host FIT generation test defines the OpenSBI range across the fixed log range,
Checked to allow the neighboring sections to end at the beginning of the range.
DTB of the delivery method when the actual SPL is launched `/tpm-event-log` Get
`tpm_event_log_sm_addr=<0x1 0x71ff0000>` matches the actual length of UART
`tpm_event_log_size` align.


- Compare the FSBL roadmap, OpenSBI region table, OP-TEE assignment limit,
  Log-only range `[0x171ff0000, 0x172000000)` Make sure that each is the same.
- Use length 0, 64 KiB, just over 64 KiB, inspect different bases individually.
  Normal case of capacity boundary is written in the legitimate TCG log of just 64 KiB.
- No additional PMP in Linux/Enclave status, and no refusal of existing 16 MiB private domains
  Set that all hart is applied and read back. On the OP-TEE side,
  The dedicated mapping is read-only, and the memory for TA and the weight are added.
- Make sure that the range of IOPMP protection is included to the end of the log.

<a id="pcr照合の操作"></a>

## PCR matching operation

1. In the first launch, the test environment is prepared, and after fTPM registration, the target device is identified by sysfs. `/dev/tpmrm0` Examples

   ```sh
   tpm2_getcap -T device:/dev/tpmrm0 pcrs
   tpm2_pcrread -T device:/dev/tpmrm0 sha256:0,1
   tpm2_eventlog ./fsbl-eventlog.bin
   python3 scripts/jupiter2-measured-boot-replay.py ./fsbl-eventlog.bin
   ```

2. `fsbl-eventlog.bin` is a binary for testing the log protected when it starts. Linux standard `binary_bios_measurements` If you use the same log, check the length and SHA-256 if it is not published.
3. Check the initial PCR value at the time of cold boot. In the configuration that the target PCR starts with 32 bytes zero of SHA-256, the value from the log order `SHA256(旧PCR || イベントのSHA-256ダイジェスト)` Debug. If the start is different, identify and record the origin. Non-extend events such as Spec ID are excluded from calculations.
4. Compare the calculation and actual metering of PCR 0 and 1. Record each that the parser can view the log, the measurement digest matches the target binary, and the actual PCR of fTPM match.

PCR playback tool confirms calculation of PCR 0 and 1 and rejection of fraudulent input in the host commodity log.
QEMU results of existing fTPM and IMA are [Test Record](jupiter2-ftpm-ta-test.md) See

<a id="opensbi受領検査の実測"></a>

## OpenSBI

16 Passed DTB directly to the jupiter2 QEMU of hart.
Fixed address, length 116 bytes, DTB matching and existing sampling area
I passed the PMP plan inspection. 16 CPU startup on Linux, 16 bytes by fTPM
I obtained a random number and confirmed the normal power supply.
OpenSBI uses metadata to specify the length of the case with 65,537 bytes.
I didn't go to Linux.

This test is intended for testing metadata and PMP plans. The receipt of the log generated by FSBL,
OP-TEE log acquisition, reflection on PCR, and confirmation of actual machine IOPMP will be carried out separately.
[UART extract of OpenSBI receipt inspection](../evidence/jupiter2-fsbl-measured-boot/opensbi-dt-uart.txt)

<a id="op-tee受領とftpm再生の実測"></a>

## OP-TEE receipt and real-time measurement of fTPM playback

16 116 bytes of synthetic TCG log in hart Jupiter2 QEMU
`0x171ff0000` .. The same address and length were set up with DTB.
OpenSBI Receipt Inspection, OP-TEE `ROM_SEC` Checked mapping and log recognition.
SHA-256 PCR 0 of fTPM launched from NV storage for empty testing
`/dev/tpmrm0` The value of the PCR playback tool of the host was matched.
Linux starts with 16 CPUs and the guest turned off.

The target is to start from QEMU injection log and empty NV storage.
Log generation by FSBL, restart with NV status recovery, and IOPMP inspection of actual machine remains.
[QEMU UART Excerpts and PCR Consolidation](../evidence/jupiter2-fsbl-measured-boot/ftpm-replay-uart.txt)

<a id="startup-clearとnv保持のqemu試験"></a>

## QEMU test for Startup CLEAR and NV retention

16. I started QEMU of hart twice in another process and modified different commodity TCG log.
First, write 4 bytes in NV index for testing,`Shutdown(STATE)` after success
Restore the saved file. The second time, restore the REE FS, and the same index
4 bytes were read without redefining. Both startups `Startup(CLEAR)` Success
SHA-256 PCR 0, which is acquired twice, and reopens the device once
The log of each startup was matched to the value played by the host. Both startups were successfully turned off.

This test uses a cold boot that inherits the saved file.
FSBL rerun on Linux normally restart, TA failure termination in the same boot,
FSBL is not delivered.
[UART Log and PCR Consolidation](../evidence/jupiter2-fsbl-measured-boot/ftpm-startup-clear-uart.txt)

<a id="spl完全ビルドと2本のpcrの確認"></a>

## SPL Complete Build and Check 2 PCRs

Apply a set of diagnostic patches and measuring patches for RAM startup referenced to fixed U-Boot,
`k3_defconfig` Enabled SPL measurement. SPL is enabled in RSC-V GCC 13.3.0
compilation link and sampling, byte `FSBL.bin` generated.
Checked the link of the matching header and embedded SPL DTB, the symbol of measurement and delivery.
This build is SPL alone, and the production of a single reference RAM activation using the actual ESOS FIT is
Not done.[Build Record](../evidence/jupiter2-fsbl-measured-boot/spl-build.txt)

In addition, 16 hart QEMU injected a log containing a single PCR 0 and 1 commodity event.
OP-TEE receives and fTPM `Startup(CLEAR)` NEXT `/dev/tpmrm0` s
SHA-256 PCR 0 and 1 read matched the independent playback value.
QEMU does not execute SPL. To test the integration with the log generated by FSBL
ESOS FIT for the corresponding actual machine and RAM start of the actual machine is required.
[UART Logs and Consolidation Results](../evidence/jupiter2-fsbl-measured-boot/dual-pcr-uart.txt)

<a id="不正なイベントアルゴリズムの拒否"></a>

## Rejecting fraudulent event algorithms

Prior to the SPL test, only SHA-256 was proclaimed in 16 hart QEMU
SHA-1 algorithm number was set to the event of commodity log.
Linux is launched, but fTPM is disabled to log playback, and TPM driver is TA
The session was not open. The test guest was not supported by PCR.
This is the result of the test denying. The RAM startup related host test passed 46.
[UART Log Extract](../evidence/jupiter2-fsbl-measured-boot/malformed-event-uart.txt)

<a id="measured-bootとlinux-imaの同居試験"></a>

## Measured Boot and Linux IMA

16 hart Jupiter2 QEMU puts the synthetic TCG log for PCR 0 and 1 into the fixed area,
OpenSBI, OP-TEE, fTPM, and Linux IMA were launched by the same guest.
`ima_test_ftpm=1` IMA pre-initialization fTPM.
`/ima-probe` Read the following files:

```sh
cat /sys/kernel/security/ima/ascii_runtime_measurements
```

```text
10 fa0760193115858acc46c2a389323d6aeabeba10 ima-ng sha256:837a515af126716323ce1bd5ba92603aea03227417afd84dcd0b6cbe72f7ed02 boot_aggregate
10 677960400c83fb676eef012427092eeede7c4c1e ima-ng sha256:6dff660d63e1d96096e4808576bfe39f0b736cb252c9d9cac3a5d3b6949a8399 /ima-probe
```

2 lines above. 2 columns are SHA-1 templates for traditional ASCII interfaces
DIGIST `sha256:` SHA-256 digest for measurement.
SHA-256 Bank PCR `ascii_runtime_measurements_sha256` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
Using template digest. PCR 0 and 1 matched the independent playback value of TCG log.
PCR 10 changes before and after file measurement, and the value after update
`SHA256(更新前PCR 10 || SHA-256テンプレートダイジェスト)` . . .
The guest was successfully turned off.

In this test, the event log was placed in the QEMU loader without FSBL.
FSBL starting point RAM with ESOS FIT for real aircraft is not started.
[ASCII Log Original](../evidence/jupiter2-fsbl-measured-boot/ima-ascii-runtime-measurements.txt) ·
[UART and PCR values](../evidence/jupiter2-fsbl-measured-boot/ima-combined-uart.txt)
