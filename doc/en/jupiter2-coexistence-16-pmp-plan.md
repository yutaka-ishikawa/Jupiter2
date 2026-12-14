**English** | [日本語](../ja/jupiter2-coexistence-16-pmp-plan.md)

<a id="jupiter2実機でkeystoneとop-teeを同居させる16枠pmp実装計画"></a>

# Jupiter2 16 frame PMP implementation plan to accompany Keystone and OP-TEE

Jupiter2 Pico-ITX USB RAM is launched, and OP-TEE and Keystone are used while running the same Linux.
Keep ESOS and RTI protection and operation, and operate with the PMP frame 0–15 of each hart.
The A100 frame 16–31 is disabled. The actual machine’s OP-TEE is also enabled by RTC, TE200, PRNG, and IOPMP.
[16 assignments and basis](keystone-optee-coexistence-design.md#103-実機のop-tee既定機能を維持する割り当て)

RECRUIT `captures/20261108-075700/` Linux DTB, DTB for Pico-ITX,
FIT `keystone-optee-geu-20261126-184408` and the actual UART record that the region setting matches.
The current initialization route requested 21 frames. The new table was statically collated with actual materials,
QEMU has been confirmed for all the rules. In actual aircraft, we will switch and verify the frames to suit each device.
[KSB-092 Survey Record](keystone-bug-report.md#ksb-092-実機の同居ram起動でopensbiのドメイン初期化が停止する)

The scope of the sampling is one Enclave that can express EPM and UTM in one NAPOT framework.
Maximum number of EPMs are 16 in Linux/U-Boot, and 15 in OP-TEE and Enclave.
If the additional areas for additional Enclave, TOR, and paging are not fit in the frame, follow the existing 'ATE contract'
Report the lack of PMP capacity. Check MPXY calls from each CPU and the concurrent execution of Enclave and fTPM in another hart.

<a id="pmp枠数調整を始める前の基準点"></a>

## Standard points before starting PMP number adjustment

`Record baseline before Keystone and OP-TEE PMP slot adjustment` PMP frame count adjustment of the bundled configuration
The standard commit before starting. The implementation is followed by this commit and refers to this commit when returning to the state before adjustment.

<a id="状態別pmpアドレスの定義先"></a>

## Defining the PMP address by state

Selected B to 2026-11-27 (JST). PMP address shared by Linux, OP-TEE, and Enclave is available.
Defining the OpenSBI K3 code. When starting, the domain area registered is matched with the fixed definition,
After the change, the address, size and authority are read back from the actual PMP CSR.

If the B-draft cannot confirm the placement of the target machine I/O and the protection can be both confirmed, the reproduction conditions, constraints and test results
Recorded in KSB-092 and changed to A to specify the state-specific placement in DTB generated from actual machine information.
AThe target is to be accepted by the target area, the maximum of 16 frames, and the return of CSR after the switch, and the restoration of failure.
When the frame is cut back, the common area of 15 has been verified. `e01f41a4d` and refer to the judgment record of this section.

<a id="1-実装順序"></a>

## 1. IMPLEMENT QUESTION

OpenSBI and Keystone SM are responsible for the implementation of the frame change. Linux is based on the confirmation of the generated DTB and kernel setting,
Disable the driver when necessary for the selected MMIO brokerage or DMA protection. The following path is
The path in the external source of OP-TEE and U-Boot is relative to the route.
For real machines `optee_os` : `.build-k3/optee-hardware/optee_os/` RAM Builder `u-boot-k3` :
`$OUT/source/` set to. Changes to external sources are on the Jupiter 2 side `patches/` RECRUIT
"New" is a candidate for the file name when adding.

| RECRUIT | RECRUIT | Next |
| --- | --- | --- |
| 1 | Determine the address, authority, and priority from actual aircraft materials and confirm the framework contract at the time of the residence | Fixed area and EPM/UTM in 16 different situations, and can explain the required I/O and the duplicate conditions. |
| 2 | Implementing state-specific applications and full hart EPM protection to OpenSBI and Keystone SM | Real QEMU guest can check the barrier readback, EPM Sync, capacity error, and existing single recursion |
| 3 | Connect the generation of FIT/Linux DTB for OP-TEE and the actual machine | FIT configuration and reservation area are matched, and QEMU co-hosts can check the OP-TEE initialization, TA execution, and Linux return. |
| 4 | Connect access to real-machine clock reset and public eFuse value | OP-TEE and hosts need to confirm the operation and authority and check the outcome using QEMU |
| 5 | IOPMP and DMA protection are confirmed and the default function Core is used to test USB RAM startup | Start from ESOS to Linux and the validity of both clusters PMP and DMA meets the conditions of passing |
| 6 | Perform Keystone, OP-TEE, fTPM, and IMA inspections on the same Linux startup | Test both TEE simultaneous execution, restart, and return to the standard image, and enable the UART and the deliverable |

<a id="工程1実機の枠契約と検査条件を確定する"></a>

### Step 1 Defining the actual machine’s contract and inspection conditions

- `hardware/jupiter2/` Compare the results of the collection and the DTB for OpenSBI in FIT. `ranges` s
  Check the PMP particle size of KiB and NAPOT boundary of the device which is effective in physical address conversion and startup route.
  `0xf0000000–0xf1ffffff` Check the handling of hosts I2C3, APBC2 and public eFuse in the range of protection.
- ESOS fixes four lock frames in full state. Place the frame 1 of the shared queue first ahead of the lock frame 6 of RCPU1,
  M-mode access. The timer is all in the state of the doorbell and M-mode interrupts.
  Defining direct access from S/U-mode. In other than the standard machine, the same table is checked after comparing the results of the collection.
- Core and SHM use default physical range. SHM is not supported by Linux and OP-TEE.
  EPM framework 13 tracks all hart and uses the framework 14 for DCIU protection and UTM permissions in Enclave.
  The last frame 15 is denied by the host and all areas in OP-TEE and Enclave.
  EPM/UTM is included in the pre-exahibition of TESATE that the reservation range and weight of Core, SHM, ESOS, and RTI are included.
- Determines the application conditions, configuration identification, and the owner of each frame, and collates with the DTB test and the OpenSBI start-up inspection.
  Report before delivery to S-mode if the area or priority conflict, particle size violation and capacity shortage are found.

[Comparison of actual machine information and collection results](../../hardware/jupiter2/jupiter2-hardware-compatibility.md) · [Current PMP Frame Inspection](../../opensbi/include/sbi/k3_keystone_boot_slots.h)

<a id="変更予定ファイル"></a>

#### Changed file

| RECRUIT | File | Changes |
| --- | --- | --- |
| ROOM | `doc/en/keystone-optee-coexistence-design.md` | Defining the border number, priority, and application conditions per state |
| Real-time calibration survey record | `hardware/jupiter2/jupiter2-hardware-compatibility.md` | Adding the sampling ID of the standard machine and items that need to be compared with another actual machine |

`hardware/jupiter2/captures/20261108-075700/running.dtb`、`hardware/jupiter2/vendor/u-boot-k3-pico-itx.dtb`、
`hardware/jupiter2/vendor-fit.json` is the input used for matching.

<a id="工程2opensbiとkeystone-smの枠切替を実装する"></a>

### Step 2 Implement the frame change between OpenSBI and Keystone SM

- `sbi_hart.c` The current inspection requires the matching of the PMP entry base, size and MMIO attribute between Linux and OP-TEE.
  In the same room, the table of each execution state is checked and the shared frame is updated with the frame 15 by one M-mode route.
  Keystone alone and OP-TEE alone start with existing routes of each configuration.
- Keystone’s startup frame inspection and a localizer are supported. In the same case, the dedicated frame for control of the entire existing OS is used.
  Include the frame 15. EPM in the frame 13 uses the existing all-hart Sync. UTM reservations are confirmed in GroongaATE and the frame 14 is
  Configures the hart to execute the Enclave. Configures the hart to check if both EPM and UTM are available.
  Use existing PMP error path in short frame. Records the range duplicate and full hart-sync failure.
- Use existing transition points of MPXY and SM to match the original setting and then set the frame to 15. Change the target hart
  Update and switch the status of execution after the readback of PMP CSR and the necessary Sync. Return to host,
  After the host rule is confirmed, the frame 15 is returned to the permission. If the switch fails, the inspected old state is restored and the
  The hart cannot be returned to S-mode.
- aligns the MPXY/Enclave switch of one hart and the whole hart EPM update.
  Use existing Sync and Generation Verification to avoid EPM protection while another hart runs OPM-TEE.
  Check current protection when starting and returning. Recursive checks for timer, IPI, and Sstc and contextual return.

[OpenSBI's Current PMP Plan and CSR Update](../../opensbi/lib/sbi/sbi_hart.c) · [Domain Switch](../../opensbi/lib/sbi/sbi_domain_context.c) · [Keystone PMP Management](../../keystone/sm/src/pmp.c) · [Keystone Enclave Management](../../keystone/sm/src/enclave.c)

<a id="変更予定ファイル-1"></a>

#### Changed file

| RECRUIT | File | Changes |
| --- | --- | --- |
| OpenSBI Framework Definition and Inspection | `opensbi/include/sbi/k3_keystone_boot_slots.h`、`opensbi/include/sbi/k3_pmp_partition_evidence.h` | Disables the number of frames at the same time, the owner and the start-up inspection |
| OpenSBI PMP implementation | `opensbi/lib/sbi/sbi_hart.c`、`opensbi/include/sbi/sbi_hart.h` | Implement PMP settings by state, read back and restore CSR, and connect the contact point used by SM |
| OpenSBI domain change・MPXY | `opensbi/lib/sbi/sbi_domain_context.c`、`opensbi/lib/utils/mpxy/fdt_mpxy_opteed.c` | Connect existing transitions between Linux and OP-TEE to PMP processing for living |
| Keystone SM PMP Management | `keystone/sm/src/pmp.c`、`keystone/sm/src/pmp.h`、`keystone/sm/src/sm.c` | Implement the communal of the frame reservation and the frame 15 of EPM and UTM at the same time |
| Keystone SM Enclave Management | `keystone/sm/src/enclave.c` | Connect UTM settings for GroongaATE range and capacity inspection, EPM whole hart Sync, RUN, RESUME and return |
| OpenSBI HSM (Conditional) | `opensbi/lib/sbi/sbi_hsm.c` | Add PMP confirmation before S-mode migration if connection to existing startup and return routes |
| QEMU startup script, DT setting for testing | `verifications/crypto/run-qemu.py`、`verifications/optee-coexistence/boot.dts`、`verifications/optee-coexistence/boot-pmp16-geu.dtso` | Check the number of PMP frames, address change and lack of frames in the same-position test of mixed PMP |
| QEMU Guest Test Code (Conditional) | `verifications/optee-coexistence/coexist-init.c`、`verifications/optee-coexistence/host.cpp` | Adding confirmation of EPM Synchronization and Capacity Errors in Existing Tests |

OpenSBI build `opensbi/platform/generic/configs/k3_keystone_audit_defconfig` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
Use the existing Keystone SM/OPTEED configuration. If you find that you need to select a build for the same configuration, check the file.

<a id="工程3op-tee用の私有dtbとビルド経路を接続する"></a>

### Step 3 Connect your own DTB and build path for OP-TEE

- Book a DTB buffer that can be written within 16 MiB of the OP-TEE Core. Initialize Core,
  TA assignment, Meas `0x171ff0000–0x171ffffff` and the area is overlapping
  Check the check at the time of the linker and build. Check the size of the OP-TEE after adding the node and reservation.
- OpenSBI inspects the range, format and length of the DTB passed, and copies it to a private buffer and passes it to OP-TEE.
  DTB updates of OP-TEE are not included in the copy. U-Boot passes the original DTB and keeps the measured delivery DTB and the log.
- DTB and Core for OpenSBI are stored in the actual machine FIT and output in DTB for Linux. `/firmware/optee`,MPXY and
  `reserved-memory` check from the same setting. Use the existing MPXY, boot hart and 16 hart start order of K3.
  Connect the build and test procedure for QEMU and the default cross build for the actual machine to the existing procedure.

[DTB unmatched when KSB-093 is launched](keystone-bug-report.md#ksb-093-実機同居用のop-tee起動dtbが読み取り専用) · [DTB generation for OpenSBI](../../scripts/prepare-jupiter2-optee-opensbi-dtb.py) · [DTB generation for Linux](../../scripts/prepare-jupiter2-optee-linux-dtb.py) · [FIT and Real-Time Core Build Procedure](jupiter2-build-install-test.md#ram-boot-images)

<a id="変更予定ファイル-2"></a>

#### Changed file

| RECRUIT | File | Changes |
| --- | --- | --- |
| OpenSBI DTB Delivery | `opensbi/lib/utils/mpxy/fdt_mpxy_opteed.c` | Prepare and pass private DTB before OP-TEE starts |
| OpenSBI DT setting reading (with condition) | `opensbi/lib/utils/fdt/fdt_domain.c` | Adding a reading and inspection when receiving information from DT in private copy areas |
| OP-TEE Core linker setting and startup code | RECRUIT `optee_os` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `core/arch/riscv/kernel/kern.ld.S`、`core/arch/riscv/kernel/boot.c` | Make sure to use your DTB to install Core memory and use it from your existing DT process when you start. `patches/optee/k3-private-boot-dtb.patch` Add new |
| DTB and FIT generation script for OpenSBI | `scripts/prepare-jupiter2-optee-opensbi-dtb.py`、`scripts/build-jupiter2-reference-ram-boot.py`、`scripts/build-jupiter2-ram-boot-image.py` | Consistently matching the real-machine region definition with K3 code state-specific arrangements to generate reservation area, Core placement and FIT selection configuration |
| DTB Script for Linux | `scripts/prepare-jupiter2-optee-linux-dtb.py` | `/firmware/optee`、MPXY、`reserved-memory` Check the consistency at the time of build |
| Core Build Scripts and Real-Time Procedures | `scripts/build-k3-optee-coexist.sh`、`doc/en/jupiter2-build-install-test.md` | QEMU and each build for actual machine to patch OP-TEE |
| Host-side test for FIT generation | `scripts/tests/jupiter2-ram-boot/test_fit_packaging.py` | Checking the personal DTB, the booking range and the matching of inputs in the FIT |

`records/opensbi-uboot.dtb` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `release/images/k3-pico-itx-keystone-optee.dtb` is the build generation.

<a id="工程4実機のmmioとefuseを接続する"></a>

### Step 4 Connect the MMIO and eFuse of the actual machine

- K3 version OP-TEE and real machine Linux/U-Boot caller, PMU AP, PMU MAIN, APBC2, DCIU
  List the necessary register operations. Linux I2C3, OP-TEE RTC, GEU, TE200, PRNG
  Identify the necessary operation for common clock, HSDMA reset clock, CPU startup and return.
- M-mode brokerages to match the execution status, register, operation width, and allowed bits to update shared registers
  Serialize. The operation of the CPU startup address and return control and the IOPMP protection change is displayed under the control of M-mode.
  Linux includes the public eFuse item required for temperature correction and SoC identification. Core works on existing eFuse and HUK routes.
- The method of intermediary connection is comparing two. In the case of using an existing PMU AP access broker, Linux, U-Boot, and
  Check whether you can maintain or narrow the call to OP-TEE. In the case of using SBI calls by application,
  Check the amount of changes to each driver and the impact on existing builds. If both plans are established, the change points and the scope of protection are
  In this case, we will explain the implementation of this process.

[Existing K3 MMIO Brokerage](../../opensbi/platform/generic/spacemit/spacemit_k3.c) · [K3 Clock in Linux](../../linux-k3/drivers/clk/spacemit/ccu-k3.c) · [K3 clock operation of OP-TEE](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/k3_ccu.c)

<a id="接続方式を決めるための照合結果"></a>

#### Result of collation to determine the connection method

- Linux and reference U-Boot AES/WTM clocks are used by OP-TEE for eFuse/TE200
  Operate PLL gate and AES clock reset control. Multiple environments have the same control
  To update, manage the settings to share with M-mode.
- Linux DTB of standard machines enables I2C3 and HDMA. Linux DCIU clock reset
  OP-TEE's HSDMA start order was matched. The DMA clock reset shared is
  Handles the IOPMP to be able to be transferred to normal without having to keep the status of the IOPMP.
- Linux eFuse drivers read banks in probe.
  Determines the scope of the public items by matching the SoC-identifier cells and the temperature compensation cells of the Linux DTB used.
  OP-TEE is responsible for the acquisition of key.

| RECRUIT | Connection range and confirmation point |
| --- | --- |
| Expand existing MMIO brokerage | OpenSBI handles approved registers and masks for existing access processing. Linux of the standard machine is Sv39, and existing brokerage is compatible with Bare and Sv39. It is possible to keep the existing driver read, update, and wait. |
| SBI calls by application | OpenSBI accepts applications with limited applications. Connect the driver to the call, and check the CV to the body that runs after OpenSBI in U-Boot. |

Normal Living QEMU `riscv-virtio` 'DTB'. Return of PMP, fTPM, IMA alone
Check here, the clock reset of Pico-ITX and the eFuse and IOPMP operation will affect the actual results.
[Linux DTB](../../hardware/jupiter2/captures/20261108-075700/running.dtb) · [eFuse driver for Linux](../../linux-k3/drivers/nvmem/spacemit-efuse.c)

<a id="採用した方式"></a>

#### RECRUIT

Selected to extend the existing MMIO brokerage to 2026-11-27 (JST). In the Pico-ITX fixed PMP configuration,
OpenSBI matches Linux, U-Boot and OP-TEE 32-bit access with the permission table.
Reset limits write to the bit of ownership per register. To read host eFuse,
This is a public bit used for SoC identification and temperature correction. Secure Core initializes with existing eFuse routes.
[K3 MMIO brokerage](../../opensbi/platform/generic/spacemit/spacemit_k3.c) ·
[Pico-ITX](../../opensbi/platform/generic/spacemit/k3_pico_itx_mmio.c)

<a id="変更予定ファイル-3"></a>

#### Changed file

| RECRUIT | File | Changes |
| --- | --- | --- |
| OpenSBI K3 Platform Code | `opensbi/platform/generic/spacemit/spacemit_k3.c`、`opensbi/platform/generic/spacemit/k3_pico_itx_mmio.c`、`opensbi/platform/generic/spacemit/k3_pico_itx_mmio.h`、`opensbi/platform/generic/spacemit/objects.mk` | See the permission table of clock reset and public eFuse value from existing access fort processing |
| OpenSBI PMP Placement and Domain | `opensbi/lib/sbi/sbi_hart.c`、`opensbi/include/sbi/sbi_hart.h` | Determine the Pico-ITX configuration and OP-TEE domains that have been tested to intermediaries |
| Linux clock reset driver (conditional) | `linux-k3/drivers/clk/spacemit/ccu-k3.c`、`linux-k3/drivers/reset/reset-spacemit.c` | Connect the target clock reset operation when you select the SBI call by application |
| Linux eFuse Driver (Conditional) | `linux-k3/drivers/nvmem/spacemit-efuse.c` | Connect to the route that receives the public item if the driver side change is required to get the public eFuse |
| Linux DT Settings (Conditional) | `scripts/prepare-jupiter2-optee-linux-dtb.py`. Original definition `linux-k3/arch/riscv/boot/dts/spacemit/k3.dtsi` | In the case of changing the source of clocks and eFuse, reflect it in the Linux DTB generated |
| K3 clock code of OP-TEE Core (with condition) | RECRUIT `optee_os` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `core/arch/riscv/plat-k3/k3_ccu.c` | Connect to the application of SBI call. The patch on the Jupiter 2 side is `patches/optee/k3-mmio-sbi.patch` '' |
| K3 clock code (with condition) | RECRUIT `u-boot-k3` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `drivers/clk/spacemit/ccu-k3.c` | Candidates who need SBI for U-Boot body operation.`patches/jupiter2-u-boot-mmio-sbi.patch` Add `scripts/build-jupiter2-reference-ram-boot.py` RECRUIT |

The U-Boot candidate path was confirmed by the commit that the reference RAM builder is fixed.
[Reference Version U-Boot K3 Clock Code](https://github.com/ganboing/u-boot-k3/blob/4c294a06c14e46e9c9cc934373c3e63919703017/drivers/clk/spacemit/ccu-k3.c)

<a id="工程5dma保護を照合し実機でram起動する"></a>

### Step 5 : RAM starts with real machine in order to match DMA protection

- RECRUIT `INT2` OP-TEE Core is a RW rule.
  Verify the effectiveness of Core, measurement log, and EPM.
  Check the normal transfer required for TE200/PRNG. The result is recorded separately from the PMP readback of the CPU.
- If you can not confirm the protection of EPM in the current IOPMP setting, you can use the method to protect the reserved EPM pool and
  We will examine the feasibility of how to protect and securing EPM. If both are established, we can respond to the situation.
  Deem the policy by comparing the DMA requirements, EPM assignment and release, and the impact on existing I/O.
- Create FIT with Core and new OpenSBI using the default feature for real machines. `FSBL.bin` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  Transfer FIT to RAM with USB, ESOS response, RPMI, OpenSBI, OP-TEE initialization,
  U-Boot and Linux are confirmed with UART. The result of X100 and A100 is recorded separately.
  Real Machine Core `CFG_K3_EFUSE=y`、`CFG_K3_HUK_ALLOW_UNFUSED=n` Build it and check whether it can be initialized with the left key path.
  Check the standard FSBL and FIT with USB RAM startup during inspection.

[IOPMP Policy](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/k3_iopmp_policy.c#L453) · [USB RAM activation procedure](jupiter2-ram-boot-guide.md)

<a id="変更予定ファイル-4"></a>

#### Changed file

| RECRUIT | File | Changes |
| --- | --- | --- |
| OP-TEE Core IOPMP (Conditional) | RECRUIT `optee_os` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `core/arch/riscv/plat-k3/k3_iopmp_policy.c`、`core/arch/riscv/plat-k3/k3_iopmp.c` | To define the necessary policies and initializations according to the DMA requester confirmed by the actual machine. `patches/optee/k3-iopmp-coexistence.patch` '' |
| DTB Keystone for Linux (if you choose a fixed EPM pool) | `scripts/prepare-jupiter2-optee-linux-dtb.py`、`keystone/linux-keystone-driver/keystone-page.c`、`keystone/sm/src/enclave.c` | Book your EPM pool with DTB and choose the pool with a Linux driver if necessary. SM checks that the EPM fits within the protected range. |
| OpenSBI Keystone SM (if you choose to update the protection for each EPM) | `opensbi/platform/generic/spacemit/spacemit_k3.c`、`keystone/sm/src/enclave.c` | Connect EPM securing and release and IOPMP M-mode management |
| Build setting and RAM start-up procedure of real machine OP-TEE Core | `doc/en/jupiter2-build-install-test.md`、`doc/en/jupiter2-ram-boot-guide.md` | Specify build of eFuse and HUK and default functions, and disable USB RAM startup and rewind procedure |

`FSBL.bin` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `ram-boot-keystone.itb` ESOS is a RAM builder `hardware/jupiter2/vendor/esos.itb` is input.

<a id="工程6実機linuxで同時実行と再起動後を確認する"></a>

### Step 6 Checking after simultaneous execution and restart on real-machine Linux

- Determine the DTB for the booted Image, module, and Linux. Move the keystone sample and OP-TEE TA,
  fTPM `/dev/tpmrmN` Identify. Run the Enclave and fTPM commands in another hart,
  Keep the execution time overlapped and the normal end of both.
- Re-start and re-inforce the NV data for testing, IMA measurement and PCR 10 matching, and when Meas
  TCG event log and PCR 0 and 1. Record the FSBL and FIT pairs that are inspected together with the build procedure.

<a id="変更予定ファイル-5"></a>

#### Changed file

| RECRUIT | File | Changes |
| --- | --- | --- |
| Linux Kernel Settings (Conditional) | `hardware/jupiter2/linux.config` | If you need additional settings such as TEE, MPXY, fTPM, IMA, etc., please write here.`scripts/build-linux-k3.sh` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `linux-k3/arch/riscv/configs/k3_bianbu_defconfig` Config file overlapping |
| Linux Kernel Settings for QEMU Test (Conditional) | `scripts/tests/jupiter2-ftpm-ima.config` | Update if you need additional settings for fTPM/IMA QEMU test |
| Simultaneous execution test on actual machine (new) | `scripts/tests/jupiter2-coexistence-hardware.sh` | Add to the time and end result of Enclave and fTPM in another hart using existing commands |
| Introduction and Test Procedure | `doc/en/milkv-jupiter2-stack-install.md`、`doc/en/jupiter2-keystone-app-test.md`、`doc/en/jupiter2-ftpm-ta-test.md` | Describe the operation, execution example and passing conditions of both TEE and fTPM |
| Test results of defect record and actual machine | `doc/en/keystone-bug-report.md`、`doc/evidence/jupiter2-coexistence-16-pmp/uart.txt`(New) | KSB-092・093 fixed commit, check range and real machine UART |

Linux `linux-k3/drivers/tee/optee/mpxy_sbi.c` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `linux-k3/drivers/char/tpm/tpm_ftpm_tee.c` , ,
This is a target to check the operation using existing MPXY and fTPM routes.

<a id="2-検証項目と合格条件"></a>

## 2. Verification and Passing Conditions

| RECRUIT | Test | Pass Terms and Procedures |
| --- | --- | --- |
| PC | Build・DTB・FIT | Builds the same residence, Keystone alone, OP-TEE alone, and then matches the FIT configurations selected from the booking of Core, SHM, DTB, and Log.[Real-Time Build Procedure](jupiter2-build-install-test.md) |
| K3 QEMU | Single structure and condominium | Existing `run-qemu.py --all --sstc on --optee-coexistence` Pass Core ELF, DTB, initramfs to confirm power failure, including 16 CPUs, Enclave 16 times, OCALL 33 times. OP-TEE alone also checks with existing TA trials.[QEMU build and test procedure](qemu-build-install-test.md) |
| K3 QEMU | Mixed PMP and State Transition | Existing living test `mixed` Connect to the profile and read all hart PMP with 16/32 frames mixed and 4 KiB grain size. Invalidate additional frames, lack of capacity, check EPM Synchronization after TESATE/DESTROY, MPXY of another hart, and HSM start and return.[QEMU Mixed PMP Profile](jupiter2-qemu-hardware-test-gaps.md#3-今回追加したqemuプロファイル) |
| K3 QEMU | fTPM・IMA and NV recursion | `make ftpm-ima` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `scripts/tests/jupiter2-ftpm-ima-qemu.sh` Use the PCR 10 update of early registration, the result of the delay registration, and the measurement list. Match test values after cold boot with existing NV rans.[fTPM and IMA test procedure](jupiter2-ftpm-ta-test.md) |
| USB RAM | ESOS, RPMI, eFuse, DMA | Check the PMP readback of both clusters, 16 CPU online, ESOS/RPMI, interrupt timer, necessary I2C and clock, initialize Core using eFuse, and IOPMP's effective right.[Real-machine conformity survey](../../hardware/jupiter2/jupiter2-hardware-compatibility.md) |
| Linux | Simultaneous execution, function inspection after startup | Keystone `hello`...`hello-native` TA, FTPM, OP-TEE `/dev/tpmrmN` Check the operation via the fTPM and Enclave overlap with another hart. Hold after NV restart and IMA PCR 10 ·`ascii_runtime_measurements` . When Meassian Boot is enabled, the event log of FSBL and PCR 0 and 1.[Linux Test Procedure](milkv-jupiter2-stack-install.md) · [Measured Boot Inspection Procedure](jupiter2-fsbl-measured-boot-verification.md) |

Normal QEMU rans start at 16 or 16 bytes.
Include startup options and actual CSR readback. The contents confirmed by the GEU model of QEMU, and the eFuse of the actual machine,
The results of the ESOS, RPMI, IOPMP, RTC, and TE200 are specified in each execution environment.

<a id="全域枠の共用を確認したqemu試験"></a>

### QEMU test with a common area

If 13 normal frames are required in the same-family configuration, OpenSBI and Keystone SM share the entire rule of the frame 15.
Frame 13 is used for EPM and Framework 14 is UTM. In the startup of OP-TEE to Linux,
Use existing HSM transitions to stop sharing configurations with the OP-TEE denied rule.
GET IN[16 PMP tests for guests living in the same room](../../verifications/optee-coexistence/README.md#k3-qemuでの16枠pmp試験)See

4 I read the frame 0–15 when Enclave was executed in 16 and 16/32 mixed columns of KiB grain.
In order to enter 14 normal frames, total 17 frames are required, so they are refused before Linux startup.

In conventional living tests, PMP placement using the same address range was checked in Linux and OP-TEE.
[CSR Reversal and UART Test Records](../evidence/jupiter2-coexistence-16-pmp/qemu-pmp16.txt)

<a id="k3コードで定義したgeu枠の切替試験"></a>

### GEU-frames switched tests defined in K3 code

In the first implementation of the B, the Linux denied window including GEU and the GEU page used by OP-TEE were defined as K3 code.

Mixed 16/32 frames implement 32 frames in QEMU hart 0–7, and hart 8–15, and in real machine X100 and A100
The PMP implementation is a configuration that reproduces different conditions. The frame to be used is 0–15 in all hart,
CSR confirmed that the 32-frame frame 16–31 is invalid.

QEMU, 16 and 32 interlocked frames, reads all 16 hart frames 7 when starting.
`0xf0700000`・16 From the refusal of KiB `0xf0702000`・4 Checked the resection of KiB RW and Linux restore.
16 Enclave and 33 TA calls were successfully executed in both configurations.

QEMU's empty eFuse model and development HUK are used for the test.
[Retest Procedures](../../verifications/optee-coexistence/README.md#geuのアドレス切替) ·
[CSR Reversal and UART Test Records](../evidence/jupiter2-coexistence-16-pmp/qemu-pmp16.txt)

<a id="枠14の共用と私有dtbの確認"></a>

### Sharing of Frame 14 and confirming private DTB

The location of Pico-ITX by state was defined as the K3 code of OpenSBI. When starting, the domain registered from the actual DTB,
Determines the scope of the OpenSBI execution, the lock range of the ESOS and the precedent of the RPI. The framework 14 defines DCIU on Linux,
Disable with OP-TEE and RW UTM with Enclave. Keystone’s whole hart PMP update is added to the EPM framework 13.
[Pico-ITX fixed frame definition](../../opensbi/lib/sbi/k3_pico_itx_pmp.h)

4 The GEU and 14 frames were switched with the QEMU of 16/32 mixed KiB grains and 16 single frames. OP-TEE and Enclave
I read and revoked DCIU when I was using Linux. I checked up to 16 boxes. I have a private DTB that I have reserved in Core.
Even if the configuration of OpenSBI is duplicated and passed, the normal power supply was confirmed, 16 CPUs, Enclave and 33 TA calls.
In the specification of private DTB with incorrect capacity, MPXY initialization stopped before delivery to S-mode.
[QEMU test procedure in the frame 14](../../verifications/optee-coexistence/README.md#枠14のdciuとutmの切替) ·
[QEMU's CSR and UART Records](../evidence/jupiter2-coexistence-16-pmp/qemu-pmp16.txt)

For real machines, we cross-build OP-TEE Core with default I/O function, and generate FSBL, FIT for integration and DTB for Linux.
Core・DTB, private DTB position, shared RPMI queue, and SHA-256.
[How to generate FIT for real machines](jupiter2-build-install-test.md#16枠同梱構成のfit生成検査)

<a id="mmio仲介を追加した状態でのqemu回帰"></a>

### QEMU recursion in the state where MMIO brokerage was added

I built OpenSBI which added MMIO brokerage of Pico-ITX. Keystone alone, OP-TEE alone, QEMU
The 16 and 16/32 of the same residences were mixed. The maximum number of PMP CSR was 16 in the same room.
fTPM and IMA passed the early registration and delay registration, and the NV test confirmed the transfer of the storage status to another QEMU process.
The conflict between the launch ledger and the HSM launch request that was reproduced at this recursive was corrected due to the KSB-096 and KSB-097.
[Bulletin](keystone-bug-report.md#ksb-096-op-tee先行起動で副hartのpmp記録が失敗する) ·
[QEMU test record](../evidence/jupiter2-coexistence-16-pmp/qemu-pmp16.txt)

In Step 5, USB RAM is launched with the integrated FIT of the modified version, and the MMIO brokerage of Pico-ITX, ESOS, RPMI, eFuse and
IOPMP's validity rights have been confirmed. This QEMU guest was launched with DTB for QEMU.

<a id="pico-itx-ram-boot-2026-11-28"></a>
<a id="実機usb-ram起動の記録2026-11-28"></a>

### Real-time USB RAM startup record(2026-11-28)

I checked the UART log provided by the user when the FIT included with Keystone and OP-TEE was launched by Pico-ITX real machine.
The output of the first half of Linux and systemd belongs to another startup before the second half of BootROM USB download.
The following is the first USB RAM startup performed by KiB heap. The FSBL, FIT, and Core used in the test is accurate and accurate.
Source commits are not specified in this record.

| TEAM | UART |
| --- | --- |
| BootROM and SPL | Transfer FSBL to 411,776 bytes and start the reference SPL. Receive 2,624,029 bytes of integrated FIT |
| ESOS and OpenSBI | Both RCPUs are completed and OpenSBI v1.6 is launched. `optee-domain` Select |
| PMP | 16 hart `boot-host` 15 sets `0xdfff`）、`optee` 14 sets of conditions `0x9fff`)Returned. The number of implementations is 16 hart 0–7 and 8–15 32 . The particle size is 4 KiB. |
| OP-TEE Core | OpenSBI replicates 66,352 bytes of startup DTB to Core. After initializing Core, register the entry table. |
| U-Boot | Last valid lines `Registered OP-TEE entry table: 0x171000384`.The output of U-Boot main body banner, prompt, and Linux startup after that is not confirmed |

KSB-092 domain initialization stop point passed in this trial, and duplicate startup DTB added in KSB-093
UART. The PMP reading results on the board are limited to two state of the table. PMP at the time of Enclave execution after Linux return,
The operation of peri-machine and DMA protection and TA and fTPM is future confirmation item.

Last output `sbi_ecall_tee_domain_exit()` before the call. The next destination is
`untrusted-domain` S-mode, Address `0x102000000` U-Boot. Log only
I can't specify where the domain end processing and the U-Boot initial output occurred.
The previous step before the kernel module is loaded.
[OpenSBI Entry Table Registration and Domain Expiration](../../opensbi/lib/utils/mpxy/fdt_mpxy_opteed.c#L215)

OP-TEE has determined that eFuse Bank 1 and 2 is not written and the HUK is not introduced.
`tee_fs_init_key_manager()` After the initialization error, the initialization log of the periminary equipment and
The entry table has been completed. The cause of the HUK error and the last stop is not confirmed.
If you retest in the diagnostic version, the first domain end processing is `SBI_ENOMEM (-1004)` return the same as the actual machine
106 Reprogramming QEMU with KiB, and confirming that the assigned control frame is depleted with free data.
Set the FIT heap included with Pico-ITX to 192 KiB and put the OpenSBI execution range in the existing 1 MiB.
QEMU's mixed 16/32 and 16 single-level co-existence tests passed.
[106 KiB real machine UART and FIT checksum](../evidence/jupiter2-coexistence-16-pmp/2026-11-28-pico-itx-ksb-098-retest-uart.txt)

[First-time UART Excerpt](../evidence/jupiter2-coexistence-16-pmp/2026-11-28-pico-itx-ram-boot-uart.txt) ·
[Bug register KSB-098](keystone-bug-report.md#ksb-098)

<a id="192-kibの修正版でu-bootへ到達"></a>

#### 192 Reached to U-Boot with KiB's modified version

OpenSBI Heap 192 KiB and 752 KiB at runtime were checked with UART. `boot-host` 15 frames,
`optee` hart 8–15, 32 frames, 16 additional frames are disabled. `host` Condition
8 hart, which was read 15 frames. hart 0 `PMP rc=0` s `untrusted-domain` ....
U-Boot `=>` reaches.
[Agglomeration of the UART and PMP of the corrected version](../evidence/jupiter2-coexistence-16-pmp/2026-11-28-pico-itx-ksb-098-192k-uart.txt)

Linux 6.18.3 #4 on UFS was launched with DTB for the bundled U-Boot. The PMP inspection of the sub-hart 1-15 failed,
After initialization of CPU 0 only, panic was made with built-in watchdog register reading.
[Linux Startup UART](../evidence/jupiter2-coexistence-16-pmp/2026-11-28-pico-itx-linux-startup-uart.txt) ·
[KSB-099](keystone-bug-report.md#ksb-099) ·
[watchdog KSB-100](keystone-bug-report.md#ksb-100)

`223c5f2` Fixed PMP resetting and watchdog intermediary at the time of sub-hart resumption.
[Retest of the FIT included](keystone-bug-report.md#ksb-099-retest)

<a id="pico-itx-linux-pass"></a>
<a id="修正版でlinuxの16-cpu起動とkeystoneサンプルを確認"></a>

#### Check the Linux 16 CPU startup and Keystone sample with the fix version

Pico-ITX USB RAM is launched, and FIT is included with the OpenSBI and OP-TEE of the Heap 192 KiB.
FSBL is 411,776 bytes, FIT is 2,624,105 bytes. Users use Linux Image and module on November 27
Linux 6.18.3 #4 `Image-6.18.3-keystone`、`initrd.img-6.18.3`、
`k3-pico-itx-keystone-optee.dtb` UART. This is a real binary that used this trial.
SHA-256 and accurate source commits are not collected.
[UART and Keystone sample results](../evidence/jupiter2-coexistence-16-pmp/2026-11-28-pico-itx-linux-boot-pass-uart.txt)

| RECRUIT | The result of confirming with actual machine |
| --- | --- |
| Startup route | ESOS RCPU responded, and then OP-TEE Core initialization from OpenSBI and U-Boot body. Mount the root file system on UFS Linux, log in to Bianbu 4.0.4 and log in. `ls` Run |
| PMP with vice hart | Reconfigure PMP in hart 1-15 while running Linux SMP, in all `root-config PASS`.hart 8-15 disables 16 top frames. Linux starts 16 CPU |
| watchdog | Watchdog driver will show the reason why watchdog driver starts beyond the previous read exception. |
| Keystone | `sudo bash tools/run-hello.sh` s `hello` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `hello-native` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `enclave exit=0 DESTROY` |
| OP-TEE | DTB `/firmware/optee` 16 OP-TEE channels are available, and Linux MPXY registers 21 channels. Linux startup process is built-in. `device.pta` Open and close the session and the driver initialization of OP-TEE 4.5 is completed. |

U-Boot is a warning for 4 memory `fail to get alias node efuse_power` I went to Linux after I started.
Linux reserves OP-TEE Core and shared memory each 16 MiB, and duplicates of reserved area for RCPU1 and existing M-mode reservation area
reported. Linux `spacemit-rproc` When RCPU1 is returned, the resource table is checked. `-22` . . . .
OP-TEE was not written by eFuse Bank 1 and 2 and the HUK was not introduced.
You need to use HUK for loading.
[UART](../evidence/jupiter2-coexistence-16-pmp/2026-11-28-pico-itx-linux-boot-pass-uart.txt)

Next, check the TEE device with the same startup, and then install Core from the user space `device.pta` return the response.
Concurrent execution of Enclave and TA, fTPM, IMA, DMA protection, and PMP inspection at runtime are tracked in Section 2
[OP-TEE test procedure for real machine](milkv-jupiter2-stack-install.md#pico-itx-optee-ta-smoke)

<a id="3-完了時の記録"></a>

## 3. Recording at completion

Source commits and settings, hardware collection ID, FSBL, FIT, OpenSBI, Core, Linux Image, DTB
SHA-256, target hart, UART, and test results. Build, static matching, QEMU execution, and actual machine execution in each item
Defining the destination point. Add the amendment commit and confirmation range to KSB-092 and KSB-093, and add the actual machine build and introduction procedure.
Defining the passed input, validation command, and re-cutting procedure.

<a id="uboot-fdt-reservation-fix-plan"></a>
<a id="u-bootのメモリー予約とefuse電源の警告を解消する案"></a>

## U-Boot memory reservation and eFuse power warning

Fixed as of November 30, 2026. When Bianbu is launched with Keystone and OP-TEE included FIT,
U-Boot 4 memory `efuse_power` warning.
Linux startup and fTPM/IMA collaboration have been confirmed.
[Existing UART Logs](../evidence/jupiter2-coexistence-16-pmp/2026-11-28-pico-itx-linux-boot-pass-uart.txt) ·
[Bianbu Real Machine](jupiter2-ftpm-ima-bianbu.md#bianbu-hardware-result)

<a id="linux用dtbと予約順序の修正案"></a>

### DTB for Linux and order of booking

Decompile the pre-retained Linux DTB of input and matched with the current warning.
The end of the range is not included.

| UART address and size | Defining in DTB | RECRUIT |
| --- | --- | --- |
| `0x3f9760000`、`0x261b9c9` | FDT Header `/memreserve/`. When sampling `/chosen/linux,initrd-start` s `linux,initrd-end`（`0x3fbd7b9c9`) Match | When creating DTB for Linux, the reservation that matches the initrd at the time of collection and the corresponding old `linux,initrd-start/end` remove. The initrd range is set by U-Boot when it starts |
| `0x3fe000000`、`0x02000000` | `/reserved-memory/framebuffer@3,fe000000` | Conforms the actual range of U-Boot LMB registration source. Only if you are double-registering existing same applications and same ranges with compatible attributes |
| `0x100800000`、`0x00200000` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `0x100a00000`、`0x00200000` | `rcpu1_runtime@100800000` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `rcpu1_heap@100a00000` both `mmode_resv5@1,800000`（`0x100800000`〜`0x100c00000`) Included | Keep the address and phandle of both nodes referenced by RCPU1. `mmode_resv5` 2 different MiBs to see and protect the same 4 MiBs, if there is no independent user on the aggregate side `no-map` Representing a reservation with a node |

Initrd, U-Boot moved this time `0x3f9488000`〜`0x3fbd6dc6b` old when picking
Initrd reservations are overlapped. To put in the generator, make a reservation for the header in the address and size.
`chosen` If the range is missing, there are multiple candidates or the range does not match, the origin of the reservation
Check. Keep bookings for other applications, such as OP-TEE Core and shared memory.

Reference U-Boot `boot/bootm.c` ramdisk transfer followed by a route to register FDT for Linux to LMB
. .`lib/lmb.c` defines the same range of partial duplicates and attributes.
Determine the actual reservation range by obtaining the existing base, size, attribute, and registered source of LMB at the time of warning.
You can check the order change to import FDT valid booking for Linux before ramdisk/FDT reposition if necessary.
If you meet a legitimate existing reservation, you will not be able to distinguish the unsolved conflict and will not only cancel the warning message.
RCPU1 Resource Processing `-22` Determines the reference of the resource table and DT separately.
[RECRUIT](../../hardware/jupiter2/captures/20261108-075700/running.dtb) ·
[See U-Boot bootm](https://github.com/ganboing/u-boot-k3/blob/4c294a06c14e46e9c9cc934373c3e63919703017/boot/bootm.c) ·
[LMB implementation](https://github.com/ganboing/u-boot-k3/blob/4c294a06c14e46e9c9cc934373c3e63919703017/lib/lmb.c)

<a id="efuse電源の警告を解消する案"></a>

### Efuse Power Supply Warning

`drivers/misc/spacemit_k1x_efuse.c` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `find_efuse_regulator()` , ,
U-Boot control FDT (in Linux) different from DTB `gd->fdt_blob`) : `efuse_power` Search for:
In the current code, the default setting of probe will continue without alias.
If the PCB material and the control DT of the seller are matched and the write regulator is implemented, the
Reflects the correct node and alias to the control DT side of U-Boot.
In the configuration that does not provide a write power supply, write regulator search from the probe at the time of reading
Separate and inspect the power only when writing requests. If the power cannot be confirmed, the write request is specified.
This check is done by reading path and startup log, without assigning any regulator to alias.
[See U-Boot eFuse driver](https://github.com/ganboing/u-boot-k3/blob/4c294a06c14e46e9c9cc934373c3e63919703017/drivers/misc/spacemit_k1x_efuse.c)

<a id="実装と検証結果"></a>

### Implementing and Validation Results

- DTB generator for Linux `/chosen/linux,initrd-start/end` ... The reservation is fully matched to
  When there is only one, the reservation and two properties were excluded. In the known placement of RCPU1,
  2 Covering the same 4 MiB `no-map` Only the aggregated reservation that is not referenced, maintaining the area.
  [DTB generator for Linux](../../scripts/prepare-jupiter2-optee-linux-dtb.py)
- Added a patch to the builder of reference U-Boot to move eFuse search when writing.
  Fixed U-Boot commit driver.
  [eFuse Power Search Patch](../../patches/jupiter2-uboot-efuse-defer-regulator.patch)
- DTB for Linux and DTB for OpenSBI in real machine FIT.
  I confirmed that the reservation of RCPU1, framebuffer, OP-TEE remains.
  I confirmed that the initrd reservation is unmatched with the referenced aggregate booking.
- 16 : Started the same booking arrangement process in Jupiter2 QEMU of hart.
  SHA-256 Bank PCR 10 is a IMA measurement after the route switch, which remains both RCPU1 area on Linux.
  Recalculation value `a70fe73f317011f0b14b721677660d0b85e5b71ce3a841a464aabfcf85c16753`
  . The guest was successfully turned off. QEMU uses the path to launch OpenSBI, Linux, so
  See U-Boot warning loss and eFuse has not been verified. Duplicates of QEMU OP-TEE reservation are separate.
  This retest update DTB and OP-TEE Core for existing QEMU
  （`CFG_TEE_CORE_LOG_LEVEL=4`), fTPM TA for testing `tee-supplicant`、
  Reuse Linux Image for IMA enabled testing. Initramfs regenerated from existing test files.
  FIT for the console including the latest version of Core, the latest version of Bianbu build, and reference U-Boot
  This log is not tested.
  [QEMU UART Log Helper](../evidence/jupiter2-coexistence-16-pmp/2026-11-30-qemu-ksb-102-uart.log)
- Framebuffer LMB competence is not specified. This generator maintains framebuffer reservation.
  Reconfirm the actual machine operation of framebuffer and RCPU1 and warnings in U-Boot are performed by the following procedure.

<a id="最新ビルドでのqemu再試験"></a>

### QEMU Retest in the Latest Build

November 30, 2026 `main` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `01e1464565cc97284dc3399902fe8624b79ab616` ,
OpenSBI+Keystone SM, Linux Image and Module for IMA Test, FTPM TA and Static Link Edition
`tee-supplicant` OP-TEE Core is set for QEMU.
`CFG_TEE_CORE_LOG_LEVEL=2` Slice and fixing version `2fbd6ae54d89` Rebuild from.
Created an initramfs with the DTB for testing and the current early registration method.
QEMU is the same source built binary.

16. I started with hart and confirmed the fTPM registration before IMA initialization, the measurement after the route switch, and the normal power supply disconnection.
PCR 10 `a70fe73f317011f0b14b721677660d0b85e5b71ce3a841a464aabfcf85c16753` :
Matches the recalculation value from the IMA log and to UART `trace_syscall` . . . . .
This retest is a QEMU configuration that goes to OpenSBI Linux. Bianbu actual machine rootfs and reference U-Boot warnings are not included in the test.
[UART Log Helper](../evidence/jupiter2-coexistence-16-pmp/2026-11-30-qemu-latest-build-uart.log)

<a id="実機での判定"></a>

### Real-time judgment

1. Retains DTB for FSBL, FIT, and Linux. Prepare DTB for alias testing and
   First, start USB RAM with the configuration that only the old initrd reservation is excluded. The rest of the changes are shown one by one.
2. `dtc -I dtb -O dts` compare before and after the change,`/reserved-memory`、`/chosen` RCPU1
   `memory-region` and check the difference between U-Boot control DT. Kernel, initrd, and FDT after repositioning
   Please note that the initrd start and end of the initrd delivered to Linux is matched to the actual range without intersection with the valid booking area.
3. 5 targets disappear in UART, eliminating duplicates in Linux, and for screen and RCPU operation
   Check that you don't have a recursive. You can use Bianbu and use Keystone samples.
   Reconfirm the match between the PCR 10 and the actual metering value that was recalcated from the measurement log of IMA.
   The test of the included configuration uses USB RAM startup, and does not write to NOR or eFuse.
