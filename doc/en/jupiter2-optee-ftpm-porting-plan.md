**English** | [日本語](../ja/jupiter2-optee-ftpm-porting-plan.md)

<a id="milk-v-jupiter2へのop-teeftpm-ta移植計画"></a>

# OP-TEE/fTPM TA transplantation plan to Milk-V Jupiter2

Mik-V Jupiter2 SBC with SpacemiT K3 ( 4604). The survey criteria is Jupiter2.
`main`（`cf42df851`). The implementation and test plan and progress are described.

<a id="目標と進め方"></a>

## Goals and Directions

The base of transplantation is**Jupiter2 Reposity Current Keystone Configuration**. .
MOD OpenSBI+Keystone SM, FSBL/U-Boot,
`linux-k3/` Add OP-TEE and fTPM TA to the verification environment of DTB, K3 QEMU, rootfs and Keystone.
Enables both Keystone and OP-TEE in the default startup of the same-family configuration.
The order and acceptance conditions for the operation of the 16 PMP common in the actual machine are[16 PMP implementation plan](jupiter2-coexistence-16-pmp-plan.md)..
The first real-world reach is Keystone Enclave while running the same firmware and Linux.
fTPM TA works, and can run TPM 2.0 commands from Linux, and NV data for testing is
Remains after restarting and re-input. Key management for Meas, Boot, IMA and products will be continued.

tpm2-tools → /dev/tpmrmN → tpm_ftpm_tee → Linux OP-TEE
(SBI MPXY) → OpenSBI OP-TEE domain → fTPM TA`.
To read TAs and storage RPCs, depending on the configuration you selected `tee-supplicant` is involved.

| RECRUIT | Current Status and Recruitment Policy |
| --- | --- |
| Start | [Keystone RAM](jupiter2-ram-boot-procedure.md), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,[FIT Script](../../scripts/build-jupiter2-ram-boot-image.py)Extend |
| OpenSBI | [K3 Keystone Configuration of OpenSBI](../../opensbi/platform/generic/configs/k3_keystone_audit_defconfig), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,[Existing MPXY dispatcher](../../opensbi/lib/utils/mpxy/fdt_mpxy_opteed.c)..`CONFIG_K3_KEYSTONE_SM` s[Disable domain switch](../../opensbi/lib/sbi/sbi_domain_context.c)to enable the Isolation and Transition Design that is common to SM. |
| Linux | `linux-k3/` and current K3/Bianbu defconfig[MPXY path](../../linux-k3/drivers/tee/optee/mpxy_sbi.c), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,[fTPM Driver](../../linux-k3/drivers/char/tpm/tpm_ftpm_tee.c)Use the same image to use Keystone driver and TEE/TPM. |
| OP-TEE・TA | SpacemiT `k3-br-v1.0.y` OP-TEE body and boot DT difference reference source to match current MPXY ABI.`optee_ftpm` and build with the K3 TA ABI, fixing the Microsoft TPM 2.0 reference implementation. |

<a id="第1第2段階の進捗"></a>

## Progcution of Stage 1 and 2

- OpenSBI MPXY shared memory size modification (KSB-045,`d32afa86c`)Remove,
  K3 Keystone Configuration `fw_dynamic.bin` Build 16 hart in K3 QEMU
  I tried to launch the firmware and checked the banner and SM timer initialization log of OpenSBI v1.6.
  This trial does not include Linux and OP-TEE payload.
- K3 OP-TEE `2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59` for '64'
  Build.[Living Verification Program and Validation TA](../../verifications/optee-coexistence/README.md)
  Added host executable and signed TA for Groonga64.
  host link to opte_client `9f4414f62dfc5692fd39f760515ce2d344d07b6d` Use
- `scripts/run-k3.sh` } else { `--dtb FILE --optee-elf FILE` Added.
  QEMU's generic loader loads into ELF physical address and CPU start PCs are delegated to the firmware.
  16 hart・2 With DTB added reservation area with GiB K3 QEMU `tee.elf` GET
  QMP physical address `0x171000000` ELF load part was read and matched with the original file.
  In this trial, I checked the load contents while the CPU was stopped.
- Add the caller and ABI length inspection to OPTEED dispatcher, and make the switch result MPXY
  KSB-Series4 `4b0f75220`). Switching is performed in the current Keystone configuration.
  Disable requests before updating shared memory or context with dispatcher.
  Normally build K3 configuration and K3 Keystone configuration, and then start the firmware log of the latter
  16. I checked with hart K3 QEMU.
- [DTB generation script for QEMU](../../scripts/prepare-k3-qemu-optee-dtb.py), ,
  K3Default Core Area (`0x171000000`) and static sharing areas (`0x172000000`) :
  16 MiB, each `reserved-memory` } else { `no-map` Add to the page.
  QEMU `dumpdtb` DTB has added the following domain definition to input files.
  `python3 scripts/prepare-k3-qemu-optee-dtb.py base.dtb boot.dtb` execute
  Output of the startup script `--dtb` specified. In the development host `fdtput` necessary.
  16 hart・2 Fixed the start log of OpenSBI by specifying DTB and OP-TEE ELF generated by GiB.
  Fixed the generation of duplicates with existing reservations and if the target range is not RAM in 1 GiB.
  This reservation is a memory placement information for Linux, and Isolation by PMP is implemented separately.
- DTB generation adds OPTEED reference and mailbox/OP-TEE nodes on Linux every time.
  Input `/chosen/opensbi-domains` RECRUIT `optee-domain`（`phandle` necessary
  `untrusted-domain` required. If you use another trusted domain name for an existing DTB
  `--mpxy-domain NAME` Specify the existing K3 channel. `0x1000`〜`0x100f` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  Creates in hart order and pairs with TEE protocol ID 2 on Linux side.
  The result is to add a test pod node to the DTB of QEMU,`fdtget` . . . .
  This inspection does not include domain start and PMP switch.
- In the OP-TEE pre-start test of the same residence `--optee-first` Specify the input.
  `untrusted-domain` point to hart 0 CPU phandle `boot-hart` Linux
  `next-addr`(This QEMU profile is `0x102200000`).
  16. Assign to OP-TEE when hart is launched, DTB physical range `0x181e00000` s
  2 Include the definition of MiB, GEU, PMUMAIN, and PMU AP in the fixed PMP plan.
- S-mode start address of OP-TEE when DTB is generated (in Japanese)`0x171000000`) , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  Check the OpenSBI domain authority for Core and shared domains. Core is RWX on OP-TEE,
  Linux is not accessible, and the shared area is RW on both sides.
  Rejects duplicate policies for smaller areas.
  Accept the intended configuration in the DTB for testing and enable the Core read permission on the Linux side.
  I confirmed that the DTB generation is disabled.
- OpenSBI recognizes domain settings, so `/chosen/opensbi-domains` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  `compatible = "opensbi,domain,config"` 'DTB' is required.
  **Host-side inspection**I confirmed that this attribute is missing.
  **QEMU firmware test**16 hart・2 GiB K3 QEMU test DTB
  OP-TEE ELF is passed, and the OpenSBI UART log is used to register both domains and to share the Core area.
  I checked the S-mode start address of the OP-TEE.
  No control migration to OP-TEE is performed without starting Linux.
- DTB generation is 16 hart in the initial state `untrusted-domain` to assign,
  Both domains `possible-harts` Register to both domains `phandle` necessary.
  **QEMU firmware test**boot hart
  `untrusted-domain` Supports the S/U access prohibition and shared area RW of the belonging and Core area
  I checked the PMP setting of OpenSBI readback with UART. Linux and OP-TEE are not launched.
- **QEMU S-mode handover test**Linux
  [Minimum Payload](../../verifications/optee-coexistence/README.md)Start.
  16 hart・2 GiB, boot hart `untrusted-domain` Keystone SM
  Initialization completed,`0x102200000` The SBI console output from the payload has been confirmed.
  OP-TEE ELF is also loaded, but no control transition to OP-TEE is performed.
- **QEMU Linux Startup Test**De
  `6.12.107+deb13-riscv64` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,[Min initramfs](../../verifications/optee-coexistence/README.md), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  I used DTB for living, Keystone SM with OpenSBI, OP-TEE ELF.
  Linux in UART `/init` Run and check 16 CPU online.
  Jupiter2 in the result of De-Kernel for comparison `linux-k3` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  OP-TEE is not enclave and TA calls, until the ELF load.
- **Jupiter2 Linux Keystone Guest Test**, ,`a70e2fae0` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  `linux-k3` 6.18.3 to 16 hart QEMU test image build,
  Build with the same kernel symbol information `keystone-driver.ko` Loaded.
  Kernels SMP, FPU/Vector, AP, AP, IMSIC, CMA, Module, initramfs
  Uses the minimum configuration enabled. Kernel Image SHA-256 is
  `b6fc49c85c714892cdd038ba6d534f4f103cc177bd17fb94f9508767d3ffab3b`。
  16 CPU online with DTB for living, 16 hart・2 GiB K3 QEMU
  `hello`...`hello-native` のEnclave executable, ending 0, DESTROY successfully confirmed.
  First DTB `untrusted-domain` No reset permission, and no power disconnection.
  For DTB `system-reset-allowed` Both samples are successfully tested and
  QEMU returned the exit code 0 after disconnection. OP-TEE is up to ELF load.
- **OP-TEE alone TA test in QEMU**.Regular K3 OpenSBI,`linux-k3` 6.18.3
  (TEE・OPTEE・MPXY mailbox), OP-TEE Core
  `2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59` Use
  In the default setting for K3 real machine, data-ab was specified by access to eFuse MMIO during initialization of key management.
  CFG_K3_EFUSE=n CFG_K3_PRNG=n CFG_K3_IOPMP=n
  CFG_TE200_CRYPTO_DRIVER=n CFG_MMP_RTC=n CFG_DRIVERS_RTC=n CFG_RTC_PTA=n`
  Build with the efficacy setting `CFG_WITH_SOFTWARE_PRNG=y`、
  `CFG_K3_HUK_ALLOW_UNFUSED=y`.The configuration for the development of HUK.
  QEMU started with 16 hart and enabled only hart 0 on DTB for testing.
  OP-TEE is 1 core, 1 thread, MPXY channel `0x1000`、
  TA for verification `EARLY_TA_PATHS` embedded.
  Linux user space `TEEC_InitializeContext` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `TEEC_OpenSession` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  I checked that 42 and predetermined markers were returned to the input 41 to TA.
  The pass range of this test is MPXY・TA round trip with OP-TEE alone. Keystone is in the same place,
  16 OP-TEE operation, fTPM, and hardware protection in hart are not verified.
- **QEMU eFuse reading test**.K3 QEMU `wtm-rng=on` PMU
  Unwritten GEU eFuse (physical address) linked to the clock model
  `0xf0702800` Size `0x400`) Added GEU reload request and start
  Receive and return ready. Fuse banks return zero and write
  OP-TEE Core
  [PMU mapping correction](../../patches/optee/k3-map-efuse-clock-registers.patch), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  Apply to a fixed commit `CFG_K3_EFUSE=y` rebuild.
  GEU, PMUMAIN with DTB for testing `0xd4050000` PMP Range 16 KiB),
  PMUAP（`0xd4282000` OP-TEE only allowed access to YAMAHA KiB.
  When you specify the model with the same DTB/OP-TEE ELF, you can specify data-ab by reading PMUMAIN.
  Enabled to detect unwritten banks and proceed to development HK, and from Linux
  A successful round-trip TA for verification. One hart enabled independent trial, and other hardware dependencies
  Same as the previous paragraph. Actual HUK, fuse writing, IOPMP, TE200, and RTC operation are not verified.
- **QEMU 16 hart OP-TEE alone test**.K3 OpenSBI, same normally `linux-k3`、
  `CFG_TEE_CORE_NB_CORE=16 CFG_NUM_THREADS=16 CFG_K3_EFUSE=y` OP-TEE Core
  16 channels of DTB. In the standard OpenSBI heap, the CPU 13 initialization log is used,
  `opensbi,config` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `heap-size` Only 256 KiB is now online.
  [Guest Test](../../verifications/optee-coexistence/optee-16-hart-init.c)to each CPU
  Fixed, and all 16 TAs were able to convert 41 to 42 inputs to return markers.
  256 KiB minimum value is set for DTB generation for living room, and Keystone is generated by the result.
  `hello` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `hello-native` I checked the success of the QEMU.
  Keystone, OP-TEE and TA-parallel calls are not performed on the same guest.
- **QEMU 16 hart concurrent call**. Usually using the same OP-TEE Core as K3 OpenSBI,
  `-accel tcg,thread=multi` ran in. The 16 child in the guest is released at once,
  I matched different inputs and TA responses for each CPU. The whole child succeeded,
  `PASS: parallel OP-TEE TA calls on all 16 CPUs` I checked it.
  QEMU power cut after the test was timed out.
- **QEMU’s same guest room test**.Keystone SM-filled OpenSBI, DTB for living,
  TEE and MPXY `linux-k3` 6.18.3. Use the corresponding Keystone driver.
  Linux starts with 16 CPUs and registers 16 channels of MPXY mailbox.
  OP-TEE probe MPXY error `-524` after `-22` fails
  Test `TEEC_InitializeContext=0xffff0008` . . . . . . .
  Keystone running on the same guest `hello-native` は、 ending value 0・DESTROY success。
  PMP implementation that safely changes domains to OP-TEE is not completed, so the same residence is not passed.
- **Keystone allocation inspection for direct switch in each hart**。
  The EPM and UTM domains are called on the K3 Enclave domain.
  S-mode OP-TEE Core
  The area is excluded before EID assignment and PMP update by this inspection.
  16 With DTB for living in the same room with hart K3 QEMU `linux-k3` Launch Keystone
  `hello`、`hello-native` power failure successfully. Denied testing, which specify the protection area
  Please note that the private reservation of TEE shared area that can be read and written by both domains is not confirmed.
- **Fixed PMP slots start-up**.2 GEU, to DTB for GiB K3 QEMU
  PMUAP, PMUMAIN and DTB policies have been added. The startup DTB is the end of the RAM.
  2 MiB（`0x181e00000`〜`0x181ffffff`) : `no-map` BOOK NOW
  16 OpenSBI with Hart’s QEMU `opensbi-mask=0x83ff` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  `keystone-mask=0x7c00` Set up and read PMP in full hart successfully.
  In this configuration, the actual slot order is 0-2, GEU, PMUAP, PMUMAIN, and 3 to 5
  AP sampling timer IMSIC for M-mode, firmware 6 and DTB 7 start,
  8/9 shared with Core RAM, 10-14 fallback Keystone dynamic frame, 15.
  Linux `hello` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `hello-native` was successful and power was disconnected.
  No restriction of OP-TEE and dynamic frames.
- **Inspection of the target range of the changeover at run time**.Keystone configuration OPTEED initialization,
  Each domain accessed by trusted domain is fixed slots and
  Check whether the address, size, MMIO type matches. Firmware protection frame,
  Keystone dynamic frames and all range fallbacks are excluded from the target.
  Real QEMU fixed mask `0x387` Keystone Mask `0x7c00` Check
  `linux-k3` The 16 CPUs successfully disconnected with both Keystone samples.
  DTB with the addition of all RWX to trusted domain rejects inspections and
  The minimum S-mode payload delivery to the Linux side domain has been successfully delivered.
  PMP CSR will not be updated at this stage and control will not be transferred to OP-TEE.
- **CSR writing and restoration test of fixed PMP slots**.In M-mode when each hart is launched
  Change the fallback value and set permissions to the fixed frame for OP-TEE and read back.
  Then, revert the fixed frame to the Linux side authority and restore the fallback to the end.
  The hart failed to read is not going to S-mode.
  16. Check the success log of the round-trip with the K3 QEMU of hart, and the same after the restoration
  `linux-k3` Both Keystone samples and power failures were successfully delivered to guests.
  S-mode has not been migrated while OP-TEE is enabled.
- **Fixed PMP Switching Start Status Inspection and Recovery**. OP-TEE side from Linux side,
  Both OP-TEE and Linux are used to write the original address, shape, and authority before writing.
  Read back from PMP CSR. When the application error is applied, set the original authority and inspect it again.
  Stop hart if you can not confirm recovery. After successful recovery `sfence.vma` ..
  16. The K3 QEMU of hart is used to return to the start of the process and
  Keystone after restoration `hello`、`hello-native` I confirmed the power disconnection.
  Injecting CSR writes or changing the running domain is not tested.
- **Isolation of OP-TEE and Keystone allocation**. Verified OP-TEE domain
  Keystone : EPM, UTM, and backing
  Include TEE RAM and DTB.
  16 Run the test kernel module with a hart K3 QEMU Linux guest
  RAM and DTB are specified as UTM separately.
  `SBI_ERR_SM_ENCLAVE_REGION_OVERLAPS`(100006)
  Keystone with the same guest `hello`、`hello-native` and power cut successfully.
  The switch to OP-TEE is not included in this test.
- **PMP interface for domain change**.Registered Linux/OP-TEE
  Enabled to transition targets, Enclave execution status, and Keystone frames
  Check that there is no S/U access permission. To reconstruct the fixed frame from the placement of the Linux side,
  You can use the same PMP number even if you restore from the OP-TEE side.
  The 16 hart test is used to test the same CSR update route.
  The keystone sample and power supply disconnection after restoration were confirmed with K3 QEMU.
- **Connect fixed PMP updates to domain switch**.K3 Keystone configuration has fixed frame privilege update
  Switch hart, source, and CPU context after successful.
  If the update fails, the caller information is held and the error is returned.
  K3 QEMU Keystone alone configuration `hello` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `hello-native` OP-TEE
  16 Fixed a concurrent TA call from CPU. Switching from MPXY in K3 Keystone configuration
  QEMU execution of the connected route is not confirmed as it is still suppressed.
- **Timer processing**。`5008b3157` Added in the test `stimecmp` Save and restore
  Revoked and reverted to the timer processing of the imported OpenSBI. Keystone in the same-day trial
  If the timer problem caused by adding is reproduced, narrow down to the cause and correct it.
  In K3 QEMU after cancelling, OP-TEE alone configuration succeeded in the concurrent TA call of all 16 CPUs.
  Linux starts with 16 hart in the same-day configuration, and Keystone `hello-native` . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
  MPXY requests for OP-TEE are rejected by existing guards,`TEEC_InitializeContext` :
  `0xffff0008` return.
- The remaining memory MMIO policy of the DTB for the launch is confirmed, and the common PMP
  Changed domains with policy and hart interlock, and the communication and semantic and concurrent tests with guests.
  The current K3 Keystone configuration suppresses domain changes.

<a id="実装順序と完了条件"></a>

## Implementing Order and Completion Conditions

<a id="1-改造opensbiでop-tee通信を有効にしk3-qemuで確認する"></a>

### 1. Enable OP-TEE communication with OpenSBI and check with K3 QEMU

- OpenSBI+Keystone SM,`linux-k3` fixed the commit and configuration of K3 QEMU,
  Start the standard configuration and record the results of Keystone existing validation. From the SpacemiT SDK,
  Identify the required boot DT difference with the OP-TEE body corresponding to the current MPXY ABI.
- [ROOM](keystone-optee-coexistence-design.md)NEXT : NEXT : NEXT : NEXT : NEXT : NEXT : NEXT : NEXT : NEXT : NEXT : NEXT : NEXT : NEXT : NEXT : NEXT : NEXT : } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else {
  Connect to common PMP policies and domain changes in Linux, Enclave, and OP-TEE.
  hart, save and return CPU status, authorize caller, RPC, interrupt, timer,
  Handles recovery when switch failure. After implementing the switch path to maintain protection, the domain will be switched.
- K3 QEMU payload load DT generation, MPXY/mailbox and TEE setting of Linux,
  rootfs libteec `tee-supplicant` align. Build the fixed OP-TEE for QEMU,
  Initialize OP-TEE with the same guest, register for TEE on Linux, call for existing Hello World TA,
  Check Keystone Enclave's behavior.
- **Result and Completion Conditions**.Remove OpenSBI, build and start procedure for reproduction and leave UART log.
  QEMU is a real Linux → SBI MPXY → Remodel OpenSBI → OP-TEE
  Keystone’s standard test can be re-run.

<a id="2-通信同居のテストプログラムを作りk3-qemuで確認する"></a>

### 2. Create a test program for communication and living, and check with K3 QEMU

- `verifications/` Add Linux-side test program and validation TA to.
  Open TA sessions and Keystone Enclave in the same process, and match the input and response to TA,
  Repeat with the Enclave call. Check the return after the required RPC/OCALL.
- Current K3 QEMU requires 16 hart configuration. First, we are stably tested for single hart and then proceed to multiple hart-parallel tests.
  Isolation of protection area, returning to the time of communication and transition failure, and confirming the recursion of existing Keystone.
  The test runs through the K3 QEMU guest, Linux driver, OpenSBI/SM, Enclave and TA.
- **Result and Completion Conditions**.Test source, build-in-guest execution procedure, expect value,
  aligns the execution result. Defining the scope that can be verified by failure and skipping and QEMU.

<a id="3-改造opensbiの実機テスト手順書を作成する"></a>

### 3. Create a test procedure for the Remodeling OpenSBI

- [Existing Keystone RAM Startup Procedure](jupiter2-ram-boot-procedure.md)RECRUIT
  Checking the target equipment and startup media, backup the current environment, matching the results,
  Include the generation of integrated FIT, RAM transfer, start confirmation in UART, and return to the original configuration.
  Check whether existing FSBL/SPL and U-Boot can pass payload for OP-TEE test,
  Specify the corresponding loader, load destination, OpenSBI DT and Linux DTB if necessary.
- Using the second-stage test program and verification TA, the communication of the modified OpenSBI, the domain switch,
  Enables you to check Keystone recursives on your machine. Command execution location, expected log,
  Condition of discoupling, UART log to be collected and `dmesg` . .
- **Result and Responsive**Codex creates a list of the actual test procedures and the results required for the test.
  The user performs the operation and testing on the board. The actual machine is recorded based on the log provided.

<a id="4-op-teeとftpm-taをクロスコンパイルし実機への配置手順を示す"></a>

### 4. Cross-compile OP-TEE and fTPM TA to show how to place it on the board

- Output the same ABI TA dev kit from the fixed K3 OP-TEE.
  `TA_DEV_KIT_DIR` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `CFG_MS_TPM_20_REF` Create and build TA
  Check the generated ELF architecture, the results before and after signature, and the TA sign verification of the OP-TEE side.
  Initial Candidates `optee_ftpm` : `-D_ARM_` Search the application area,
  Evaluate the influence of integer width, alignment, time, random number, and NV access in Groonga64.
  Measured Boot and PPI are disabled in the first trial.
- K3 OP-TEE `2fbd6ae54d89` dev kit,`optee_ftpm`
  `f09f4cdad210` and specified Microsoft reference implementation `98b60a44aba7` ...
  ''' ''' '' '' '' `RADIX_BITS` not automatically determining and specifying 64 for testing
  compile goes to the TA header. The candidate version is required for the current dev kit
  `TA_FLAG_INSTANCE_KEEP_CRASHED` No, the build of this candidate version has stopped.
  The corresponding candidate is how to fix the compatibility fTPM version before the flag is introduced and the corresponding OP-TEE Core
  How to transplant the operation to K3 version. Even if you add only definition, the session operation after crash is not aligned.
- QEMU initial test before flag installation `6f99e783eb9b` Use and signed : 464 TA
  generated. K3 QEMU 16 hart co-hosted the ree to load TA and via libteec
  `TPM2_GetRandom(16)` is successful. Build and recreate steps
  [fTPM TA build and QEMU test](jupiter2-ftpm-ta-test.md)See
  `k3_bianbu_defconfig` s `tpm_ftpm_tee` Default module and QEMU
  `microsoft,ftpm` 'DT' node `/dev/tpmrm0` GET IN
  `TPM2_GetRandom(16)` 16 hart QEMU
  I succeeded in iteration testing from module registration to power supply failure. On November 28, 2026, I can also use Pico-ITX real machine.
  With Core that allowed development HK `/dev/tpmrm0` RECRUIT `TPM2_GetRandom(16)` I confirmed the success of the
  In this actual machine test, IMA and fTPM are not linked.
  [FTPM operation result on actual machine](milkv-jupiter2-stack-install.md#pico-itx-ftpm-pass)
- UUID `bc50d971-d4c9-42c4-82cb-343fb7f37896` and command ID/shared buffer
  ... [Linux Side Header](../../linux-k3/drivers/char/tpm/tpm_ftpm_tee.h) , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  Determine the driver. Initial evaluation is read after the signed REE-FS TA and rootfs start.
  ,`tee-supplicant` Check the TA search destination and start order.
- tee bus `microsoft,ftpm` DT platform path.
  Check the TA enumeration and the preparation time of supplicant and register in one route.
  If you need TPM from the initial RAM disk, etc., you can use the embedding of the early TA.
  Separately verify the time when the storage RPC is available.
- The completion condition is TA session and the target fTPM `/dev/tpmN` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  `/dev/tpmrmN` Linux to register. In an environment where existing TPM is present, sysfs
  Check the driver and test `-T device:/dev/tpmrmN` to indicate the object.

- Cross-compile OP-TEE and fTPM TA for Groonga64 on the development host.
  OP-TEE payload, signed TA, supported Linux Image, DTB, required
  Module, libteec `tee-supplicant` List the version, the location and the orientation.
  In the actual aircraft procedure, build on host, embed it into FIT, transfer to the actual machine, start RAM,
  Include TA placement to rootfs, service driver start-up order, and return to original configuration.
  If you place it in a permanent medium, confirm the corresponding compartment and recovery procedure.
- **Result and Responsive**.Codex has cross-compile deliverables and actual device deploying steps.
  The user will check the placement and the table below. After confirming the results of the third stage,
  Go to actual machine testing of configurations including fTPM.

| Test | RECRUIT |
| --- | --- |
| TPM command | `tpm2_getcap properties-fixed`、`tpm2_getrandom 16` Available Banks `tpm2_pcrread` GET STARTED |
| PCR | Extended known digest to the evaluation-only PCR, and match the expected value of the value that was read. After the start, PCR evaluates according to the target startup type. |
| NV Persistent | Specify the NV index for evaluation, write the known data, check the match after normal restart and power re-input. Unless the existing TPM data is included, the test index is cleaned up. |
| RPC/Storage failure | Please check that the supplicant is not activated, restarted, and unstorageable in the evaluation environment, and the error can be observed, and the existing NV data can be kept after recovery. |
| Same process and concurrent operation | Open the Keystone SDK and TPM device in the same Linux process, and execute Enclave calls and TPM commands alternately. Run in a series of hart, and return both sides correctly after RPC, OCALL, and interrupt. |
| Isolation and recursion | Check access control, common access, and transition failure recovery between Linux, Enclave, and OP-TEE. Check the actual PMP/DMA isolation and match the results of existing Keystone suite and OP-TEE target trials. |
| Startup recursion | Check the startup and stop of Linux in the same room configuration as the standard configuration, and measure the startup media, CPU configuration, and memory capacity. |

The trail is fixed manifest, different configurations, the DTB and FIT identification information, the UART log,
`dmesg`, output of TPM command, and NV test result for each configuration.
QEMU and actual machines are measured.

<a id="後続の判断"></a>

## NEXT

FSBL series
[RECRUIT](jupiter2-fsbl-measured-boot-design.md)、
[Application Form](jupiter2-fsbl-measured-boot-development.md)、
[Inspection Procedure](jupiter2-fsbl-measured-boot-verification.md)
This section is provided in the following steps: implementation and integration inspection.

- **Persistent Area and Product Key**.Ree FS is a candidate for evaluation.
  `CFG_FTPM_TA_TEE_STORAGE_ID` and core settings to actually select backend
  Check. Product configuration includes replay protection such as RPMB, device-specific HUK and random source,
  Verify the key to sign TA, Secure Boot, and rollback measures when updating.
  Jupiter2 UFS RPMB is not available for SDK and Linux routes.
  The configuration for which the development fallback of the NSK is for evaluation only.
  The eFuse setting for the product is handled after the design of recovery and provisioning.
- **IMA**. Boot event log, OP-TEE event log
  Match the event log playback results and PCR with the API and Linux TPM selection.
  [Existing Keystone PCR/Quote Design](keystone-tpm2-quote-design.md), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  Select the measuring destination at this stage.

<a id="参照"></a>

## RECRUIT

- [SpacemiT SDK OP-TEE Configuration Survey](optee-milk-v-jupiter2.md)
- [OpenSBI](optee-opensbi-keystone-merge-plan.md)
- [Jupiter2 Standing Storage Survey](jupiter2-persistent-storage-investigation.md)
- [Jupiter2 Security Engines and Random Numbers](jupiter2-security-engine-rng.md)
- [OP-TEE fTPM TA initial candidate (fixed commit)](https://github.com/OP-TEE/optee_ftpm/tree/f09f4cdad21028289d4e8fc573893b75f7228dc7)
- [Microsoft TPM reference implementation specified by the ATA](https://github.com/microsoft/ms-tpm-20-ref/tree/98b60a44aba79b15fcce1c0d1e46cf5918400f6a)
