**English** | [日本語](../ja/jupiter2-ftpm-ta-test.md)

<a id="jupiter2向けftpm-taのビルドとqemu試験"></a>

# Build fTPM TA for Jupiter2 and QEMU test

K3 QEMU Linux to `libteec → OP-TEE Driver → SBI MPXY →
OpenSBI → OP-TEE Core → fTPM TA`, and verify the response of the TPM 2.0 command.
[Transplantation Plan](jupiter2-optee-ftpm-porting-plan.md)use the same-family configuration.

FTPM TA for Linux and Core for Real Machine `tee-supplicant` , ,
Prepare in the actual machine build procedure.
[Build of fTPM for real machine](jupiter2-build-install-test.md#hardware-ftpm-build)

<a id="前提"></a>

## RECRUIT

- '64 Linux Cross Compiler'. Use Buildroot GCC 13.3.0 for testing.
- SpacemiT OP-TEE Core `2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59` s
  Build `tee.elf` Contact Us `export-ta_rv64`.In the test
  [eFuse clock mapping patch](../../patches/optee/k3-map-efuse-clock-registers.patch), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  CFG_TEE_CFG_CFG_CFG_CFG_CFG_CFG_CFG_CFG_K3_EFUSE=y
  CFG_REE_FS=y CFG_REE_FS_TA=y CFG_RPMB_FS=n` build.
- K3 QEMU, Keystone SM `fw_dynamic.bin`(KSB-083 Correction
  `16721a577` Include), OP-TEE, SBI MPXY, devtmpfs, initramfs are enabled
  `linux-k3` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `Image` and the same Linux build `usr/gen_init_cpio`。
  DTB is for OP-TEE and Linux domains,
  eFuse and PMU MMIO, including reservation area and MPXY channels. Settings include
  [DTB generation and eFuse testing of transplantation plans](jupiter2-optee-ftpm-porting-plan.md)See
- To sign TA, use the key that Core trusts. This key and unwritten eFuse
  The development of QEMU is for testing only.

<a id="ftpm-taのクロスビルド"></a>

## fTPM TA Cross Build

Run the Jupiter2 repository root. The first two paths are matched to the build.

```sh
set -eu
CROSS=/path/to/toolchain/bin/riscv64-buildroot-linux-gnu-
OPTEE_OUT=/path/to/optee-build
OUT="$PWD/.build-k3/ftpm-test"
UUID=bc50d971-d4c9-42c4-82cb-343fb7f37896
mkdir -p "$OUT"

git clone https://github.com/OP-TEE/optee_ftpm.git "$OUT/ftpm-src"
git -C "$OUT/ftpm-src" checkout --detach 6f99e783eb9bb57c314a881433d4ec970de87959
git clone https://github.com/microsoft/ms-tpm-20-ref.git "$OUT/ms-tpm"
git -C "$OUT/ms-tpm" checkout --detach 98b60a44aba79b15fcce1c0d1e46cf5918400f6a

make -C "$OUT/ftpm-src" -j8 O="$OUT/ta" \
    TA_DEV_KIT_DIR="$OPTEE_OUT/export-ta_rv64" CROSS_COMPILE="$CROSS" \
    CFG_MS_TPM_20_REF="$OUT/ms-tpm" CPPFLAGS=-DRADIX_BITS=64

test -s "$OUT/ta/$UUID.ta"
"${CROSS}readelf" -h "$OUT/ta/$UUID.elf"
```

`CPPFLAGS` explicitly specify the word width of the multi-long integer of Microsoft reference implementation for '64'.
Measured Boot and PPI are disabled as default. TA is default `TEE_STORAGE_PRIVATE` ,
In this case, we will save it to the REE file system. Initial candidate `f09f4cdad210` :
Not in current Core `TA_FLAG_INSTANCE_KEEP_CRASHED` To request this test,
Before the flag is introduced `6f99e783eb9b` fixed. Restart TA after crash
The behavior to suppress is not subject to this combination.

<a id="テストコードとtee-supplicantのビルド"></a>

## Build test code and tee-supplicant

```sh
git clone https://github.com/OP-TEE/optee_client.git "$OUT/client-src"
git -C "$OUT/client-src" checkout --detach 9f4414f62dfc5692fd39f760515ce2d344d07b6d

make -C "$OUT/client-src/libteec" -j8 OO="$OUT/client" \
    CROSS_COMPILE="$CROSS" CC="${CROSS}gcc" AR="${CROSS}ar"
make -C "$OUT/client-src/tee-supplicant" -j8 OO="$OUT/client" \
    CROSS_COMPILE="$CROSS" CC="${CROSS}gcc" LDFLAGS=-static \
    CFG_TEE_SUPP_PLUGINS=n RPMB_EMU=0
"${CROSS}gcc" -static -O2 -Wall -Wextra -Werror \
    -I"$OUT/client-src/libteec/include" scripts/tests/jupiter2-ftpm-smoke.c \
    "$OUT/client/libteec/libteec.a" -pthread -o "$OUT/ftpm-smoke"
```

[Test Code](../../scripts/tests/jupiter2-ftpm-smoke.c)sssssssssssssssssssssssssssssssssssss
Command ID 0 `TPM2_GetRandom(16)` Passing.TPM response tag,return code,
Check the total length and return bytes. If you are running from an existing guest, the signed TA will be used.
`/lib/optee_armtz/` RECRUIT `tee-supplicant` Start `./ftpm-smoke` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
executing. The exit value 0 passes.

<a id="最小initramfsでのqemu試験"></a>

## QEMU test in minimal initramfs

```sh
LINUX_OUT=/path/to/linux-k3-build
QEMU="$PWD/.build-k3/qemu/qemu-system-riscv64"
BOOT_DTB=/path/to/coexist-boot.dtb
SBI=/path/to/fw_dynamic.bin

cat > "$OUT/init.list" <<EOF_LIST
dir /dev 0755 0 0
nod /dev/console 0600 0 0 c 5 1
dir /lib 0755 0 0
dir /lib/optee_armtz 0755 0 0
dir /var 0755 0 0
dir /var/lib 0755 0 0
dir /var/lib/tee 0700 0 0
file /lib/optee_armtz/$UUID.ta $OUT/ta/$UUID.ta 0644 0 0
file /tee-supplicant $OUT/client/tee-supplicant/tee-supplicant 0755 0 0
file /init $OUT/ftpm-smoke 0755 0 0
EOF_LIST
"$LINUX_OUT/usr/gen_init_cpio" "$OUT/init.list" > "$OUT/init.cpio"

timeout 120 "$QEMU" -accel tcg,thread=multi \
    -M jupiter2,wtm-rng=on \
    -cpu rva23s64,k3-pmacfg=true,pmp=true,num-pmp-regions=16,pmp-granularity=16 \
    -smp 16 -m 2G -display none -monitor none -serial stdio \
    -dtb "$BOOT_DTB" -bios "$SBI" -kernel "$LINUX_OUT/arch/riscv/boot/Image" \
    -initrd "$OUT/init.cpio" \
    -append 'console=ttyS0,115200 earlycon=sbi keep_bootcon printk.devkmsg=on rdinit=/init cma=512M@4G-16G' \
    -device "loader,file=$OPTEE_OUT/core/tee.elf" > "$OUT/qemu.log" 2>&1

grep -F 'smp: Brought up 1 node, 16 CPUs' "$OUT/qemu.log"
grep -F 'fTPM PASS: TPM2_GetRandom returned 16 bytes' "$OUT/qemu.log"
grep -F 'reboot: Power down' "$OUT/qemu.log"
```

Test code running as PID 1 mounts devtmpfs and outputs
`/dev/kmsg` Send to UART via tee-supplicant. Call TA and turn off the power.
The test result is determined by the UART PASS line.

<a id="linuxのtpmリソースマネージャー経由の試験"></a>

## Testing via Linux TPM Resource Manager

Jupiter2 default Linux build (`scripts/build-linux-k3.sh` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`k3_bianbu_defconfig`) : `CONFIG_TCG_TPM=y` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`CONFIG_TCG_FTPM_TEE=m` use the same kernel build in the test
`Image` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `drivers/char/tpm/tpm_ftpm_tee.ko` Use:

The TA of this procedure is loaded from the REE file. The OP-TEE Core used is
To do not enumerate the TA of the REE placement on the TEE bus,
`microsoft,ftpm` platform device. The test node is
To verify the transfer of TPM commands, the event log of the Meas
not configured. In the minimum guest `tee-supplicant` after startup
`/init` loads the module.

Make a copy of the test while leaving the original DTB and initramfs using the same variables as above.

```sh
cp "$BOOT_DTB" "$OUT/ftpm-boot.dtb"
fdtput -c "$OUT/ftpm-boot.dtb" /tpm
fdtput -t s "$OUT/ftpm-boot.dtb" /tpm compatible microsoft,ftpm

cp "$OUT/init.list" "$OUT/tpm-init.list"
printf 'file /tpm_ftpm_tee.ko %s 0644 0 0\n' \
    "$LINUX_OUT/drivers/char/tpm/tpm_ftpm_tee.ko" >> "$OUT/tpm-init.list"
"$LINUX_OUT/usr/gen_init_cpio" "$OUT/tpm-init.list" > "$OUT/tpm-init.cpio"
```

QEMU command `-dtb` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `-initrd` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`"$OUT/ftpm-boot.dtb"` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `"$OUT/tpm-init.cpio"` Change to `-append` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
tail ` -- /dev/tpmrm0` Add. When measuring `timeout 180` ...
Output destination `"$OUT/qemu-tpm.log"` ,
Determine the pass by the following line.

```sh
grep -F 'fTPM PASS: TPM2_GetRandom returned 16 bytes via /dev/tpmrm0' \
    "$OUT/qemu-tpm.log"
```

Configuring TA, DTB, on running Linux `tee-supplicant` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`modprobe tpm_ftpm_tee` After registering with the device, tap the relevant device.
`./ftpm-smoke /dev/tpmrm0` can be executed. If you have multiple TPMs, fTPM
Specify the assigned number.

<a id="実測結果"></a>

## Result

Groonga64 ELF and signed TA ( ,376 bytes) were generated. K3 QEMU UART on Linux
16 FTPM TA load from REE by CPU startup, OP-TEE, and check the following response and power failure.
QEMU was 0.

```text
smp: Brought up 1 node, 16 CPUs
fTPM PASS: TPM2_GetRandom returned 16 bytes
reboot: Power down
```

`tpm_ftpm_tee.ko` 16 hart QEMU test combined
`/dev/tpmrm0` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`TPM2_GetRandom(16)` がち。In UART
`fTPM PASS: TPM2_GetRandom returned 16 bytes via /dev/tpmrm0` and confirm the power disconnection.
First time I had a timeout of 180 seconds after TA loading. IPI for Linux for KsB-084
After the fix, 16 hart QEMU successfully tested it from module registration to power failure.
Details of investigation and modification
[Disability Record](keystone-bug-report.md#ksb-084-qemuのftpmモジュール登録中に間欠的にタイムアウト)
...

16 hart co-host QEMU, while running Enclave on CPU 2,
CPU 3 `/dev/tpmrm0` s `TPM2_GetRandom(16)` Called.
In the first trial, one of the three startups failed in PMP Synchronization during Enclave.
After fixing KSB-086, take a 16-byte response in all 5 startups, and send and receive commands
I observed the timer interrupt of Enclave. I also confirmed the normal termination, destruction and power failure of Enclave.
[Disability Record](keystone-bug-report.md#ksb-086-ftpm同居qemuでenclaveのcreateが間欠的に失敗する)

The cold boot test of NV retention is described later. Operation on actual machine is not verified.

<a id="tpmコマンドと障害復旧"></a>

## TPM Commands and Disability Recovery

KSB-086 fixed firmware, with 16 hart Jupiter2 QEMU,
`/dev/tpmrm0` send the TPM 2.0 command to avoid the impact of existing data.
REE FS and NV index for testing initramfs `0x01500020` ...

| Test | Result |
| --- | --- |
| GetCapability | Fixed Properties `TPM_PT_FAMILY_INDICATOR` Check the response and success code. |
| PCR_Read / PCR_Extend | Read PCR 16 of SHA-256 banks and extended with known digests. Matches the SHA-256 value calculated independently. |
| supplicant unstarted probe | TPM device was not registered without opening the TA session. When supplicant is launched and platform driver is bind, the command is successfully registered. |
| Ree FS | NV_Write is a panic. If you just return the call permission, the old session is `TEE_ERROR_TARGET_DEAD`.When the platform driver is unbind/bind, the NV value reading before the failure and the new value writing and reading succeeded. |
| Stop and restart supplicant after operation | NV_Write returned TPM success even though RPC failure. The contents of the file in REE FS were not changed and NV_Read returned unsave value after restart. Another NV_Write after restart returned TPM success, but the file contents did not change. Automatic recovery of NV permanentization was unsuccessful. |

[UART Log Extract](../evidence/jupiter2-ftpm-recovery/uart.txt)。
The guest was successfully turned off. NV retention is not verified after the failure test.

<a id="nv永続化のコールドブート試験"></a>

## Cold boot test for NV persistence

[Test Code](../../scripts/tests/jupiter2-ftpm-nv.c)NV index for testing
`0x01500020` RECRUIT `/dev/tpmrm0` Write 4 bytes via
[QEMU Runner](../../scripts/tests/jupiter2-ftpm-nv-qemu.sh)empty REE FS
Recovers the saved files from the guest who wrote. After the first guest is disconnected,
initramfs.
NV index is read and verified by four byte match without re-setting.
Finally, try to launch again in the empty REE FS and make sure that the same index is not present.

Empty, used in the above TPM device testing `/var/lib/tee` ...
`tpm-init.list` and DTB. Cross compiler, OpenSBI,
Linux, OP-TEE and QEMU specify the same as above.

```sh
QEMU="$QEMU" SBI="$SBI" IMAGE="$LINUX_OUT/arch/riscv/boot/Image" \
DTB="$OUT/ftpm-boot.dtb" OPTEE_ELF="$OPTEE_OUT/core/tee.elf" \
GEN_INIT_CPIO="$LINUX_OUT/usr/gen_init_cpio" CROSS_COMPILE="$CROSS" \
bash scripts/tests/jupiter2-ftpm-nv-qemu.sh "$OUT/tpm-init.list" "$OUT/nv-qemu"
```

Specify a new directory. The first UART log is a REE FS for testing.
Includes serialization results. The validation target is fTPM status recovery from the saved file.
The flash operation of the medium when power is turned off is separately verified.

16 Hart QEMU survey recovers 36 files for the first time and in a separate process
`NV_Read` successfully write value `TEST` 4 bytes matched.
In contrast tests using the empty REE FS, the same index `NV_Read` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`TPM_RC_HANDLE`(No.2 handle,`0x28b`).
I switched off to normal 3 times.[UART Log Extract](../evidence/jupiter2-ftpm-nv/uart.txt)。

<a id="ftpmとlinux-imaのqemu試験"></a>

## QEMU test of fTPM and Linux IMA

16 hart Jupiter2 QEMU,`CONFIG_IMA=y`、`CONFIG_SECURITYFS=y`、
`CONFIG_IMA_MEASURE_PCR_IDX=10`、SHA-256、`ima-ng` ...
fTPM is the same REE placement TA as the existing `CONFIG_TCG_FTPM_TEE=m` . . . .
The comparison kernel calls the CV on initramfs before IMA initialization
Added a temporary boot option for testing. The command line is
`tee-supplicant` Launched and loaded the fTPM module.

- **Register fTPM first from IMA**.Load IMA file measurement rules,
  I read the test file. I have recorded one PCR 10 event in SHA-256 IMA log.
  Determines the value of the file digest in the log independently from the test file,
  `SHA256(更新前のPCR 10 || IMAのテンプレートダイジェスト)` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  `/dev/tpmrm0` I read from the PCR 10 after the update.
- **Register fTPM in normal order**.Try boot options and
  fTPM as usual `/init` . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
  IMA did not detect TPM when initialization, but PCR 10 did not change.

Both startups successfully turned off. This result was registered fTPM before initializing IMA.
Checked the Linux execution time measurement. Built-in and actual machine testing to standard startup is not implemented.
[UART Log Extract](../evidence/jupiter2-ftpm-ima/uart.txt)。

<a id="連携試験をビルドして再実行する"></a>

### Build and re-run collaborative tests

Run in the root of the repository.

```bash
make build JOBS=20
make install
make ftpm-ima JOBS=20
make optee-coexist-test
bash scripts/tests/jupiter2-ftpm-ima-qemu.sh
```

`make ftpm-ima` OP-TEE Core is a fixed commit fTPM TA and static sampling 64 version.
`tee-supplicant` Cross-build. The only kernel for testing is Linux source.
Git Tree ID `.build-k3/ftpm-ima-source/` Check out
Check test patches and settings. `Image`、`tpm_ftpm_tee.ko`、
`gen_init_cpio` and for testing `ftpm-ima-init` : `.build-k3/ftpm-ima-linux/`
generates. `make linux` The result can be used as it is.
`make optee-coexist-test` for rival use `boot.dtb` to generate
Linux fTPM driver recognizes the DTB for living `microsoft,ftpm` Node required.
Runners `fdtput` New to DTB copy per startup `rng-seed` Pass.
`fdtput` Desper/Ubuntu `device-tree-compiler` Include

Runners are built test programs, TA, supplicant, and fTPM drivers
Store in initramfs and start QEMU twice using initramfs with the same kernel.
UART by default `.build-k3/ftpm-ima/early.log` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `late.log` Save to
Displays the start, measurement, and power failure sections, the elapsed time per 10 seconds, and the execution time of each case.
QEMU limit time is 1 case 180 seconds by default. The total wait time when two cases are executed is
Up to 6 minutes. If the case is on the way, stop there.
In early registration, the file digest and PCR 10 SHA-256 extend are matched.
In the delay registration, PCR 10 will not change even if the same file is measured.
If both pass, you can check the exit code 0.

To change default path [List of configuration variables](make-build-install.md#ftpmとimaの試験設定)
See. Test patches `ima_test_ftpm=1` ...
Initramfs sampling before initializing IMA.

QEMU confirmed both early registration and late registration with the registered rival.
This retest is a module that corresponds to previous Linux Image,
OP-TEE Core, DTB, and TA are used.
