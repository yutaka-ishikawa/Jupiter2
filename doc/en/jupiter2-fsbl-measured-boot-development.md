**English** | [日本語](../ja/jupiter2-fsbl-measured-boot-development.md)

<a id="jupiter2-fsbl-measured-boot-開発手順書"></a>

# Jupiter2 FSBL Measured Boot

[RECRUIT](jupiter2-fsbl-measured-boot-design.md)The initial profile of the implementation step by step. The following is the development plan. The point where existing commands and new implementations are required is shown step by step.

<a id="1-既存ram起動とビルドの固定"></a>

## 1. Fixed existing RAM startup and build

- FSBL/U-Boot fixes by reference builder `ganboing/u-boot-k3@4c294a06c14e` OP-TEE `spacemit-com/optee_os@2fbd6ae54d89` FTPM `OP-TEE/optee_ftpm@6f99e783eb9b` : Include Jupiter2 commits, Groonga-k3 settings, Keystone/OpenSBI, ESOS, TA reference implementation, toolchain and SHA-256.
- Existing Reference Builder [RAM Startup Guide](jupiter2-ram-boot-guide.md) Follow the instructions to ensure FSBL, FIT, configuration and standard UART. The reference builder has a fixed source deployment and board configuration changes. When implemented, the difference on the fixed commit is managed and the patch application stage can be added to the builder.
- Check the RAM startup and recovery path with the standard combination. Use the RAM startup to keep the startup file on the current permanent media even when the refurbishment version is first done.

<a id="2-fsblでログを作る"></a>

## 2. Create Logs with FSBL

[SPL Log Generation Patch](../../patches/jupiter2-spl-measured-boot-log.patch)
adds the SHA-256 Spec ID header and event serialization.
[First FIT Connection Patch](../../patches/jupiter2-spl-measured-boot-fit.patch), ,
FIT for which OpenSBI is specified in the firmware, and its OpenSBI and U-Boot loadable
Measure the loaded byte column with SHA-256 and put the log for PCR 0 to UART.
For existing reference builders `--spl-measurement-log` Apply a set of measuring patches for sampling and SPL,
SPL measurement settings are available. The default build is as usual.
[Handover patches to fixed areas](../../patches/jupiter2-spl-measured-boot-handoff.patch)
copy the log in the temporary buffer to the fixed area just before the OpenSBI call,
DTB Delivery `/tpm-event-log` 64-bit physical address
`tpm_event_log_sm_addr`,Regular use `tpm_event_log_size` set as:
The reference builder passes the same option to FIT generation and avoids duplicates with the load and reservation range.
When defining OP-TEE `--optee-bin /path/to/tee.bin` RECRUIT
[Payload Measurement Patch](../../patches/jupiter2-spl-measured-boot-payloads.patch)
は、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、
[DTB Measurement Patch](../../patches/jupiter2-spl-measured-boot-dtb.patch)
The configuration name (with the NUL end) and the packaged DTB with zero log length are recorded for PCR 1.
The fixed log address is included in the measurement. The DTB passed will return the actual length and the rear change space.
SPL series is used to match the OP-TEE startup domain and ELF load range with DTB for real aircraft.
Check the PCR for startup and real-time measurement.

- Fixed Plate `common/spl/spl_fit.c` , ,`spl_load_fit_image()` after success
  You can refer to the load information of firmware and loadables.
  `common/spl/spl_opensbi.c` ... `board_load_extra_fits()` after
  Pass DTB to OpenSBI. Including ESOS to load and start each route, the exact
  Defining the measurement range and order.
- Check the size limits of the SPL and incorporate the available SHA-256 implementation and the serialization of the TCG format. The booking area is matched with the FRU, FIT download range, OpenSBI, OP-TEE, and TEE shared areas. Check the effect of Keystone’s use frame when you consume PMP.
- Measure before execution and measure the maximum, actual length, and number of events after logging. Match the first output with independent log decoder and digest calculation on the host side.
- Extends the existing reference builder and FIT generation script to make the integration FIT and FSBL pairs with the addition of OP-TEE. It is not assumed that you can generate this measured payload with the current reference builder argument.

<a id="3-opensbiとop-teeの受領経路を作る"></a>

## 3. Create a route to receive OpenSBI and OP-TEE

Use existing DTB to deliver. FSBL describes the position and the actual length of the log,
OpenSBI is a fixed area `[0x171ff0000, 0x172000000)` check the match with and then pass to OP-TEE.
[Fix patches for 64-bit addresses](../../patches/optee/k3-tpm-event-log-address.patch)
fixed commit `2fbd6ae54d89` Apply to

- Verify FSBL delivery information when the OpenSBI is launched. Determine the boundaries and permissions of the RAM area to protect the log, protect the fixed area on the spot, and pass the fixed base and the actual length to OP-TEE.
- Separate the OP-TEE a locale range and the 16 MiB protection range, and remove the log area from the allocation and writeable mapping.
- After applying address correction to fixed version OP-TEE,
  [Receiving patches for fixed areas](../../patches/optee/k3-tpm-fixed-event-log.patch), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  [Exceptable Mapping Patches](../../patches/optee/k3-tpm-event-log-no-writable-alias.patch)
  Apply to K3 build `CFG_K3_FSBL_EVENT_LOG=y` Specify.
  OP-TEE does not use this area as a shared memory or general TA memory,
  `MEM_AREA_ROM_SEC` ...
- Connect the log mapping when K3’s RSC-V OP-TEE is launched to disable 64-bit recovery of physical addresses. Check the limit, address addition and page round, and the booking range. Use the booking area above 4 GiB in QEMU to match the received byte column and length.
- Preparing known test log in the protected area with QEMU, and confirming PTA and TA playback independently with FSBL. The pass range of this stage is received and regenerated. The generation and actual delivery in FSBL is confirmed by the integrated RAM startup.

<a id="4-op-teeftpmlinuxをビルドして結合する"></a>

## 4. Build and join OP-TEE, fTPM, and Linux

- [fTPM](jupiter2-ftpm-ta-test.md)Use Core `CFG_CORE_TPM_EVENT_LOG=y`,TA make arguments `CFG_TA_MEASURED_BOOT=y CFG_TA_EVENT_LOG_SIZE=<確定した最大バイト数>` Add. Create the dev kit and signed TA with the same build configuration.
- [fTPM Regeneration Results Inspection Patch](../../patches/ftpm/jupiter2-measured-boot-replay-status.patch)
  SHA-256 log of initial profile is checked first and
  After confirming the success of PTA acquisition and PCR extend, complete the initialization of TA.
  NEXT [Startup CLEAR Patch](../../patches/ftpm/jupiter2-measured-boot-startup-clear.patch)
  は、Meas `Startup(CLEAR)` after confirming the success of
  Play the log. The build that has Meas bot is used to use the conventional Startup route. Check the initial state and completion condition of PCR at startup, and return the TA reconnection on the same startup.
- Linux Default Module `tpm_ftpm_tee`、`tee-supplicant` Defining the REE FS for testing and DTB for Linux. Leave the list of files for startup and testing. For concurrent use of Linux IMA, fTPM registration before initialization is required.
- QEMU FIT is made with the result that passed the receipt test and the actual machine [RAM activation procedure](jupiter2-ram-boot-guide.md) FSBL and FIT are transferred for inspection. Users perform actual operation and UART collection. Result is [Inspection Procedure](jupiter2-fsbl-measured-boot-verification.md) Determine by
