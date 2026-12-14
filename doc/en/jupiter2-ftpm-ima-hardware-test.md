**English** | [日本語](../ja/jupiter2-ftpm-ima-hardware-test.md)

<a id="jupiter2実機でimaとftpmの連携を確認する"></a>

# Jupiter2 Check the link between IMA and fTPM with the actual machine

SHA-256 Bank PCR 10 with IMA file measurement is launched by USB RAM.
Please update. In 16 hart Jupiter2 QEMU, you can use fTPM before initialization of IMA.
PCR 10 was updated to the expected value calculated from the measurement log, and PCR 10 was not changed after initialization.
Pico-ITX real machine confirmed early registration and PCR 10 update.[QEMU test results](jupiter2-ftpm-ta-test.md#ftpmとlinux-imaのqemu試験)

The test kernel is normal `/init` s `/ima-ftpm-prepare` . . .
This is the reason `tee-supplicant` Launch and load the fTPM driver.
IMA is initialized with fTPM registered, and then for testing `/init` is necessary for measuring and PCR matching
Output the information to UART and power off. The test is completed within initramfs.

<a id="1-開発pcで試験用imageとinitramfsを作る"></a>

## 1. Create the test image and initramfs on the development PC

Run in the root of the Jupiter2 repository. Mix the same build module as the test kernel.

```bash
make ftpm-ima JOBS=20
```

`make ftpm-ima` Tested Kernel, fTPM TA, statically linked sampling 64 version
`tee-supplicant` and the test value is generated. The following command is QEMU ru-up and
Create initramfs of the same content. Created with QEMU test `.build-k3/ftpm-ima/init.cpio` to reuse
Same as the image used in the same execution `probe` GET IN
[QEMU Runner](../../scripts/tests/jupiter2-ftpm-ima-qemu.sh)

```bash
(
    set -eu
    LINUX_OUT="$PWD/.build-k3/ftpm-ima-linux"
    FTPM_OUT="$PWD/.build-k3/ftpm-test"
    OUT="$PWD/.build-k3/ftpm-ima-hardware"
    UUID=bc50d971-d4c9-42c4-82cb-343fb7f37896
    mkdir -p "$OUT"
    printf 'Jupiter2 fTPM IMA test probe\n' > "$OUT/probe"

    cat > "$OUT/init.list" <<LIST
dir /dev 0755 0 0
nod /dev/console 0600 0 0 c 5 1
dir /lib 0755 0 0
dir /lib/optee_armtz 0755 0 0
dir /var 0755 0 0
dir /var/lib 0755 0 0
dir /var/lib/tee 0700 0 0
file /lib/optee_armtz/$UUID.ta $FTPM_OUT/ta/$UUID.ta 0644 0 0
file /tee-supplicant $FTPM_OUT/client/tee-supplicant/tee-supplicant 0755 0 0
file /init $LINUX_OUT/ftpm-ima-init 0755 0 0
file /tpm_ftpm_tee.ko $LINUX_OUT/drivers/char/tpm/tpm_ftpm_tee.ko 0644 0 0
dir /sys 0755 0 0
dir /sys/kernel 0755 0 0
dir /sys/kernel/security 0755 0 0
slink /ima-ftpm-prepare /init 0755 0 0
file /ima-probe $OUT/probe 0644 0 0
LIST

    "$LINUX_OUT/usr/gen_init_cpio" "$OUT/init.list" > "$OUT/init-ftpm-ima.cpio"
    cp -- "$LINUX_OUT/arch/riscv/boot/Image" "$OUT/Image-ftpm-ima"
    (cd "$OUT" && sha256sum Image-ftpm-ima init-ftpm-ima.cpio)
)
```

`Image-ftpm-ima` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `init-ftpm-ima.cpio` copy to the root of the actual startup partition.
`probe` is used for validation of UART log, so leave it on the development PC.

<a id="2-jupiter2を一時起動する"></a>

## 2. Jupiter2

USB RAM is launched with Keystone and OP-TEE included FIT for actual machine that confirmed the basic operation, and U-Boot is launched with UART.
Enter the prompt. For practical use `k3-pico-itx-keystone-optee.dtb` FIT is the same
`/tpm` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `compatible` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `microsoft,ftpm` Use the
In the FIT Core, you need to set up a signature key that can verify the fTPM TA for testing.
The existing basic test of eFuse unwritten machine uses the evaluation Core that permits development HK.
[USB RAM startup and DTB loading for real machine](jupiter2-ram-boot-guide.md#coexistence-linux-boot) ·
[FTPM basic operation result on actual machine](milkv-jupiter2-stack-install.md#pico-itx-ftpm-pass)

Start recording UART. The following is the startup partition `scsi 0:2` Examples:
`scsi scan` Then check the location of the actual machine and DTB.
RECRUIT `load` Check the success of the next step and save the size immediately after importramfs is loaded.

```text
scsi scan
setenv kernel_addr_r 0x140000000
setenv ramdisk_addr 0x130000000
setenv fdt_addr_r 0x138000000
setenv dtb_dir spacemit/6.18.3-generic
load scsi 0:2 ${kernel_addr_r} /Image-ftpm-ima
load scsi 0:2 ${ramdisk_addr} /init-ftpm-ima.cpio
setenv initrd_size ${filesize}
load scsi 0:2 ${fdt_addr_r} /${dtb_dir}/k3-pico-itx-keystone-optee.dtb
fdt addr ${fdt_addr_r}
fdt print /firmware/optee
fdt print /tpm
```

`/firmware/optee` } else { `linaro,optee-tz` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `mboxes`、`/tpm` } else {
`microsoft,ftpm` When the start argument is displayed, execute this start argument.
`ima_test_ftpm=1` Please check that the program is not launched early.`setenv` Changes are used for this launch.

```text
setenv bootargs console=ttyS0,115200 earlycon=sbi keep_bootcon printk.devkmsg=on loglevel=8 ima_test_ftpm=1 rdinit=/init ima_hash=sha256
booti ${kernel_addr_r} ${ramdisk_addr}:${initrd_size} ${fdt_addr_r}
```

<a id="3-uartログで判定する"></a>

## 3. Determine by UART Log

- `QEMU fTPM preparation status=0` After that, the fTPM registration before initialization of IMA was completed.
  `QEMU` is a fixed statement of the test patch, and the same display is also on the board.
- `IMA_MEASUREMENT 10 ... /ima-probe` , ,`IMA_PCR_BEFORE` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
  `IMA_PCR_AFTER` . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
- `IMA_GUEST_RESULT=0` Check the power disconnection and match the PCR 10 value on the development PC.

Log `pico-itx-ima-uart.log` A sample of the saved sample. If you reuse initramfs made with QEMU,
created with initramfs `probe` ...

```bash
python3 scripts/tests/jupiter2-ftpm-ima-verify.py --cpus 8 early \
    pico-itx-ima-uart.log .build-k3/ftpm-ima-hardware/probe
```

`--cpus 8` The number of CPUs that were launched in the following actual machine trial. If the number of CPUs is different in the test configuration, the specification is adjusted.
Consolidation is a digest of the test file
`SHA256(更新前のPCR 10 || IMAのテンプレートダイジェスト)` Verify
`PASS: IMA SHA-256 extension matches fTPM PCR 10` . . .
If the early registration fails, UART `IMA prep:`、`ftpm-tee`、`HUK` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`fTPM preparation status=` check before and after.
When you return to Bianbu, you can select the conventional Image, initrd, and start arguments in the following startup.
The premature registration of the Bianbu startup is built-in after this test.

<a id="4-pico-itx実機の結果"></a>

## 4. Pico-ITX

On November 29, 2026, Linux made 8 CPUs online with the test image and USB RAM launch using initramfs.
IMA is a success in early aging `/ima-probe` I had a problem. The guest exit code was 0 and the power out log was also released.

```text
smp: Brought up 1 node, 8 CPUs
ima: QEMU fTPM preparation status=0
IMA_PCR_BEFORE bf0d858e3904704b36740bc2ddcf4820b93a9323c1098338b7c38e338735257b
IMA_PCR_AFTER a70fe73f317011f0b14b721677660d0b85e5b71ce3a841a464aabfcf85c16753
IMA_MEASUREMENT 10 521d33344b5a3b5260a03d761807b3405dae1089cdaf551155f9ac43da3f3638 ima-ng sha256:4498bebfaf8fa9056287f568526dbee37e38f53399155a3df5c48ccd4463b5c4 /ima-probe
IMA_GUEST_RESULT=0
reboot: Power down
```

PC Development `probe` SHA-256 and file digest of the measurement log were matched.
The expected value of PCR 10 that has been recalculated from the measurement log is also `IMA_PCR_AFTER` The actual machine collaboration has passed since the match was matched.
The QEMU script at the time required the startup marker of 16 CPU fixed, so the actual machine log of 8 CPUs is
The same digest calculation was executed separately. Normal Bianbu startup is not covered by this test.
