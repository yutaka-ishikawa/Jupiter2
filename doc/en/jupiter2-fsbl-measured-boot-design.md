**English** | [日本語](../ja/jupiter2-fsbl-measured-boot-design.md)

<a id="jupiter2-fsbl-measured-boot-設計書"></a>

# Jupiter2 FSBL Measured Boot Design

<a id="対象と信頼の起点"></a>

## The origin of the target and trust

SpacemiT K3 FSBL (U-Boot SPL) defines the startup image and makes TCG 2.0 event log. OpenSBI protects the log and passes it to OP-TEE, and fTPM TA reflects the digest of the log to PCR at the initial startup. The initial implementation is intended for existing RAM startup routes and passes firmware and settings from FSBL. Linux Image, initrd, final Linux DTB, and bootargs are designed separately for the final stage of U-Boot.

FSBL requires the first measurement of this method. The premise that the measurement is trusted by the product must be BootROM or the predecessored trusted stage to authenticate FSBL. The test in USB RAM startup verifies the function of cooperation. The actual machine confirmation of the verification range, key management and rollback measures of the vender is required separately.

<a id="測定対象とpcr"></a>

## PCR

| RECRUIT | PCR | Target and measurement |
| --- | --- | --- |
| 1 | 0 | OpenSBI+Keystone SM. Measure before running after arriving the payload of the selected FIT |
| 2 | 0 | U-Boot body. The byte column is used to actually pass by the same FIT configuration. |
| 3 | 0 | OP-TEE Core. The payload method that is actually placed from the integrated FIT. |
| 4 | 0 | ESOS load target. Measure the target core before starting, and fix the FIT order if multiple |
| 5 | 1 | DTB when the selected FIT configuration and the start-up passed to OpenSBI/OP-TEE/U-Boot. Measured after applying the final correction of the address etc. |

The order and PCR number are the initial profile of Jupiter 2. The SPL does not depend on the actual load order, and the measurement is changed before each target starts. If the order is different from the fixed table, the digest is temporarily held and recorded in the final order. The data of compression and ELF are involved is left in the build record so that the file format, load range, address and size can be identified. If the target is changed, DTB correction, or cache rewriting, the corresponding to the measured expression and the delivery content is shown in the test.

<a id="固定専用領域"></a>

## Fixed area

In the first K3 co-op profile, the end of the existing OP-TEE private area 64 KiB
Make a reservation only for log. The end address of the table is not included in the range.

| RECRUIT | Start | Close | Size |
| --- | --- | --- | --- |
| OP-TEE Private | `0x171000000` | `0x172000000` | 16 MiB |
| OP-TEE Core・TA | `0x171000000` | `0x171ff0000` | `0x00ff0000` |
| FSBL Event Log | `0x171ff0000` | `0x172000000` | 64 KiB |
| TEE Static Shared Memory | `0x172000000` | `0x173000000` | 16 MiB |

M-mode code of FSBL and OpenSBI confirms the log. For Linux and Keystone Enclave
OP-TEE Core has a private range of PMP limits.
See the map for non-running and read-only, and TA gets a copy via PTA.
This allocation fits into the existing 16 MiB PMP range and does not require additional PMP frames.
Core・TA does not leave the virtual address that can be written to the same physical page on the Core side,
Include load, heap, and page assignments. Each FIT road section is also excluded.
Deny the duplicates with the log area before launching. In DT for Linux, the entire 16 MiB is
No need to book and add another reservation node that overlaps the same range.

FSBL, OpenSBI, and OP-TEE are imported from the build input.
Fixed base and log for handover DTB**RECRUIT**Write a place in DTB
Please select the base. OpenSBI and OP-TEE match the base perfectly and
The length is positive, and it is 64 KiB or less, and the page is rounded and it is within the dedicated range.
If the log configuration fails to match or map, the measurement will not be returned.
The maximum length of the buffer capacity and TA can be the same value, but the limit is the
If you want to secure on a stack, check how to secure it before increasing the capacity.

The same area is valid in the actual aircraft, and the transfer buffer of FSBL, ESOS, DTB,
Check the first thing that does not cross the OP-TEE ELF load area. For IOPMP,
OP-TEE A locale is protected to the end of the log even after it is excluded
The above table is the initial design based on the published K3 memory arrangement,
No inspection of the actual machine placement and authority.

<a id="ログ形式と引き渡し"></a>

## Log format and delivery

1. **FSBL**.Initial evaluation, use SHA-256 bank. The first TCG EFI `Spec ID Event03` Served and followed `TCG_PCR_EVENT2` Determines PCR number, event type, digest, and target identification information. The algorithm supporting event type matches with the fixed version fTPM parser. It checks and operates that the SHA-256 bank is actually valid. FSBL does not issue the TPM command and confirms the complete log before delivery.
2. **OpenSBI**.Fixed area of the table is FIT-placed, PMP, IOPMP, and existing booking memory. Recorded in Base, capacity, actual length, owner-start configuration, and use the same real address and length in FSBL → OpenSBI → OP-TEE. OpenSBI checks the range and deliverer and protects it from the backward normal world and DMA. Unprotected configurations are for evaluation.
3. **OP-TEE**.Recrient version `2fbd6ae54d89` on the RSC-V side `tpm_map_log_area()` call. In Core `CFG_CORE_TPM_EVENT_LOG=y` Enable and map protected log when RSC-V is launched,`PTA_SYSTEM_GET_TPM_EVENT_LOG` Pass to TA. Existing `arm,tpm_event_log` Even when using DT compatible names, read and examine both the upper and lower cells of the physical address. The current implementation uses only the lower 32 bits, so the slicing is caused by slicing on slicing from slicing GiB. The address included in the external DT is adopted after the matching with the range protected by the firmware.
4. **fTPM**.Recrient version `6f99e783eb9b` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `CFG_TA_MEASURED_BOOT=y` use. The actual use of Core `CFG_TA_EVENT_LOG_SIZE` The maximum limit of the TA stack is also checked. The current TA adds an explicit failure judgment in the measurement mandatory configuration to return the success of the TA initialization even if the log acquisition and processing fails. The header, length, algorithm, PCR, and event column are verified first, and the measurement completion is only after the extend success of all events.
5. **Verification Tool**. Enables to get event log corresponding to protected originals for validation. In the initial test, it is obtained with test output, and the Linux standard TPM log is designed as a separate delivery. Even if you publish a log for Linux, it is not used as a variable shared buffer of the original for TA.

In the Measured Boot configuration, FSBL generates new log for each startup
`TPM2_Startup(CLEAR)` Check the success of this log and reflect it to the initial PCR once.
Previous `TPM2_Shutdown(STATE)` ... This configuration is
`Startup(STATE)` . The permanent NV index and the permanent key will be kept in the existing storage.
Do not play with reconnection to the initialized TA.
If an instance is destroyed, the handling of the PCR is verified separately. The matching of PCR is log playback and
Determines by matching the target binary.

<a id="参照"></a>

## RECRUIT

- [Application Form](jupiter2-fsbl-measured-boot-development.md)
- [Inspection Procedure](jupiter2-fsbl-measured-boot-verification.md)
- [SpacemiT K3 Launch Material](https://github.com/spacemit-com/docs-buildroot/blob/main/en/k3_buildroot/device/boot.md)
- [Example of Meas-Boot implementation of TF-A and fTPM](https://trustedfirmware-a.readthedocs.io/en/v2.14.0/design_documents/measured_boot_poc.html)
- [SpacemiT version OP-TEE log receipt code](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89/core/kernel/tpm.c)
- [Fixed version fTPM log processing](https://github.com/OP-TEE/optee_ftpm/blob/6f99e783eb9b/platform/fTPM_event_log.c)
