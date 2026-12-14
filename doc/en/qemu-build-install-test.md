**English** | [日本語](../ja/qemu-build-install-test.md)

<a id="jupiter2-qemuの3構成をビルドして試験する"></a>

# Jupiter2 Build and test QEMU 3 configurations

| RECRUIT | OpenSBI | OP-TEE Core | QEMU |
| --- | --- | --- | --- |
| Keystone and OP-TEE | Keystone SM | Built-in verification TA | Enclave and TA domicile, fTPM and Linux IMA |
| Keystone | Keystone SM | No installation | Keystone Guest Validation and SBI Abundancy Test |
| OP-TEE | K3 standard setting, Keystone SM no | Built-in verification TA | 16 TA-parallel calls from CPU |

The command is executed in Bash. Each configuration is selected after the common preparation is completed.
QEMU is the subject of this procedure.

<a id="共通準備"></a>

## Common preparation

Use the APT environment equivalent to Ubuntu 24.04. First, put Git and get Jupiter2.

```bash
sudo apt-get update
sudo apt-get install git
git clone https://github.com/yutaka-ishikawa/Jupiter2.git
cd Jupiter2
sudo bash scripts/install-build-deps.sh
```

GNU Make, Meson, Ninja, CMake, Groonga64 cross compiler,
Clang/LLVM、Python 3、`dtc`...`fdtget`...`fdtput` We introduce
The relative paths after the following are the repository root criteria. QEMU, OpenSBI, Linux, Keystone
Sources in checkout `qemu/`、`opensbi/`、`linux-k3/`、
`keystone/` test source `verifications/` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `scripts/tests/` ..

In the two configurations using OP-TEE, Python ELF library is introduced.

```bash
sudo apt-get install python3-pyelftools
python3 -c 'from elftools.elf.elffile import ELFFile'
```

<a id="1-keystoneとop-teeを同梱する"></a>

## 1. Include Keystone and OP-TEE

<a id="ソースと成果物"></a>

### Sources and Propends

Use the source of the common preparation. First time `make optee-coexist` , if not acquired
Get the following repository with a fixed commit. Existing checkouts will check and reuse the commit.

| saury | RECRUIT | Fixed commit |
| --- | --- | --- |
| [SpacemiT optee_os](https://github.com/spacemit-com/optee_os) | `.build-k3/optee-coexist/optee_os/` | `2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59` |
| [optee_client](https://github.com/OP-TEE/optee_client) | `.build-k3/optee-coexist/optee_client/` | `9f4414f62dfc5692fd39f760515ce2d344d07b6d` |

Core Build [Mapping correction of eFuse clock](../../patches/optee/k3-map-efuse-clock-registers.patch) Apply and
`verifications/optee-coexistence/` embeds the TA for validation.
`make ftpm-ima` : [optee_ftpm](https://github.com/OP-TEE/optee_ftpm) , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`.build-k3/ftpm-test/ftpm-src/`、[ms-tpm-20-ref](https://github.com/microsoft/ms-tpm-20-ref) , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
`.build-k3/ftpm-test/ms-tpm/`,optee_client in the same directory `client-src/` Get to
Fixed revision [fTPM・IMA build script](../../scripts/tests/build-jupiter2-ftpm-ima.sh) ...
Linux for IMA test `.build-k3/ftpm-ima-source/` Build in Git worktree.

<a id="ビルド配置試験"></a>

### Build, Place, Test

```bash
make build JOBS=20
make install
make optee-coexist JOBS=20
make optee-coexist-test

WORK=.build-k3/optee-coexist
python3 verifications/crypto/run-qemu.py --all --sstc on \
  --optee-coexistence "$WORK/out/core/tee.elf" "$WORK/boot.dtb" "$WORK/coexist.cpio"
```

`make install` QEMU, Linux, Keystone SM, OpenSBI, etc. `install/keystone/` Configure to
DTB and initramfs for OP-TEE Core `$WORK` Creates to pass directly to the ran.
In the case of the living room, 16 online CPUs, 16 Enclave runs, 33 TA calls including OCALL, and 33 normal power failures are checked.

If you are looking for fTPM and IMA, you can do the following:

```bash
make ftpm-ima JOBS=20
bash scripts/tests/jupiter2-ftpm-ima-qemu.sh
```

In early registration, the PCR 10 update value by IMA is determined and the PCR 10 is not changed even after measurement is confirmed.
Default log `.build-k3/ftpm-ima/{early,late}.log` . .

<a id="2-keystoneのみを使う"></a>

## 2. Keystone

Build with common preparation sources and tools. Bianbu rootfs are the first
This is provided when installing. When using the archive of the hand
`ROOTFS_ARCHIVE` and if necessary `ROOTFS_SHA256` ..

```bash
make build JOBS=20
make install
python3 verifications/crypto/run-qemu.py --all --sstc on
```

This command performs a guest validation and random number configuration test of Keystone,
`verifications/crypto/results/` Logs and `manifest.json` Save
If you want to enter a guest manually `make run` ..
If you already use rootfs, exit QEMU and
If you mount on the host, you can reinstall it after you finish unmount and loop cutting.

<a id="3-op-teeのみを使う"></a>

## 3. Use OP-TEE only

Sources are common preparations `qemu/`、`opensbi/`、`linux-k3/` and the same as the configuration 1
OP-TEE Core/client `make opensbi` to link Keystone SM
OpenSBI `make -C opensbi` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `k3_defconfig` Build directly.
No OP-TEE single bunch install target in the root Makefile.
Install QEMU and Linux separately and place OpenSBI for separate PREFIX.

```bash
OPTEE_PREFIX="$PWD/install/optee"
K3_OUT="$PWD/.build-k3"
WORK="$K3_OUT/optee-coexist"
OPEN_SBI_OUT="$K3_OUT/opensbi-optee"
JOBS=20
CROSS_COMPILE=riscv64-linux-gnu-

make qemu linux JOBS="$JOBS" CROSS_COMPILE="$CROSS_COMPILE"
make install-qemu install-linux PREFIX="$OPTEE_PREFIX"
make optee-coexist JOBS="$JOBS" CROSS_COMPILE="$CROSS_COMPILE"

OPEN_SBI_CONFIG="$OPEN_SBI_OUT/platform/generic/kconfig/.config"
OPEN_SBI_ARGS=(O="$OPEN_SBI_OUT" PLATFORM=generic PLATFORM_DEFCONFIG=k3_defconfig
  CROSS_COMPILE="$CROSS_COMPILE")
mkdir -p "$OPEN_SBI_OUT"
make -C opensbi "${OPEN_SBI_ARGS[@]}" "$OPEN_SBI_CONFIG"
OPENSBI_SRC_DIR="$PWD/opensbi" OPENSBI_PLATFORM=generic \
  OPENSBI_PLATFORM_SRC_DIR="$PWD/opensbi/platform/generic" \
  KCONFIG_CONFIG="$OPEN_SBI_CONFIG" \
  python3 opensbi/scripts/Kconfiglib/setconfig.py --kconfig opensbi/Kconfig \
    FDT_REGMAP=y FDT_REGMAP_SYSCON=y FDT_RESET_SYSCON=y
make -C opensbi -j"$JOBS" "${OPEN_SBI_ARGS[@]}"
install -D -m 0644 "$OPEN_SBI_OUT/platform/generic/firmware/fw_dynamic.bin" \
  "$OPTEE_PREFIX/firmware/k3/fw_dynamic.bin"
```

syscon configuration is in DTS below `syscon-poweroff` QEMU is used to successfully finish.

16 Create initramfs for hart validation. For Linux `CONFIG_TEE=y`、
`CONFIG_OPTEE=y`、`CONFIG_RISCV_SBI_MPXY_MBOX=y` necessary.

```bash
TEST_OUT="$K3_OUT/optee-only-test"
OPTEE_CLIENT_OUT="$WORK/client/usr"
mkdir -p "$TEST_OUT"

"${CROSS_COMPILE}gcc" -static -O2 -pthread \
  -I"$OPTEE_CLIENT_OUT/include" verifications/optee-coexistence/optee-16-hart-init.c \
  "$OPTEE_CLIENT_OUT/lib/libteec.a" -o "$TEST_OUT/init"

cat > "$TEST_OUT/init.list" <<LIST
dir /dev 0755 0 0
nod /dev/console 0600 0 0 c 5 1
file /init $TEST_OUT/init 0755 0 0
LIST
"$K3_OUT/linux/usr/gen_init_cpio" "$TEST_OUT/init.list" > "$TEST_OUT/init.cpio"

dtc -q -I dts -O dtb -o "$TEST_OUT/boot.dtb" verifications/optee-coexistence/boot.dts
```

This is the starting point of DTS in the repository. This DTS has 16 hart,
16 MPXY channel, 256 KiB OpenSBI heap, MMIO and OP-TEE domain for eFuse
This is not included. In a single trial, you can not include Keystone drivers and Enclave to initramfs.

```bash
timeout 90 "$OPTEE_PREFIX/bin/qemu-system-riscv64" \
  -accel tcg,thread=multi -M jupiter2,wtm-rng=on \
  -cpu rva23s64,k3-pmacfg=true,pmp=true,num-pmp-regions=16,pmp-granularity=16,sstc=on \
  -smp 16 -m 2G -display none -monitor none -serial stdio \
  -bios "$OPTEE_PREFIX/firmware/k3/fw_dynamic.bin" \
  -kernel "$OPTEE_PREFIX/boot/k3/Image" \
  -dtb "$TEST_OUT/boot.dtb" -initrd "$TEST_OUT/init.cpio" \
  -device "loader,file=$WORK/out/core/tee.elf" \
  -append 'console=ttyS0,115200 earlycon=sbi keep_bootcon printk.devkmsg=on rdinit=/init cma=512M@4G-16G' \
  </dev/null >"$TEST_OUT/uart.log" 2>&1 &&
  grep -aF 'PASS: parallel OP-TEE TA calls on all 16 CPUs' "$TEST_OUT/uart.log" &&
  grep -aF 'reboot: Power down' "$TEST_OUT/uart.log"
```

Check the TTA of all 16 CPUs, the guest disconnection, and QEMU exit code 0.
In the environment where timeout is performed in a concurrent TA test, the OpenSBI is rebuilt and placed,
Existing on the MPXY driver on Linux `-EAGAIN` Use Image with retry.
[KSB-095](keystone-bug-report.md)

<a id="カスタマイズできる変数"></a>

## Customizable Parameters

Route Makefile `make ターゲット 変数=値` to execute shell scripts directly
`変数=値 bash スクリプト` GET IN

| } else { | Default value | RECRUIT |
| --- | --- | --- |
| `JOBS` | Route Makefile `nproc` | Number of variants of each build process |
| `CROSS_COMPILE` | `riscv64-linux-gnu-` | Bullet 64 Cross Tool Chain Prefix |
| `PREFIX` | `install/keystone` | Route Makefile installation destination, idiopathic test preparation, and IMA ru-s |
| `K3_BUILD_DIR` | `.build-k3` | QEMU, Linux, and OpenSBI output of route Makefile. The working directory in the script of core and fTPM is fixed |
| `KEYSTONE_BUILD_DIR` | `.build-keystone` | Keystone SDK, Driver, and Stages Before Installation |
| `ROOTFS_ARCHIVE`、`ROOTFS_SHA256` | AIR | New rootfs archive and validation requirements |
| `KEYSTONE_SM_OPT_LEVEL`、`KEYSTONE_SM_TRACE`、`KEYSTONE_PMP_PROFILE` | `2`、`0`、`mixed` | Keystone SM optimization, trace, and PMP profile |
| `OPTEE_CLIENT_OUT` | `.build-k3/optee-coexist/client/usr` | Header for Groonga64 and `lib/libteec.a` The parent directory. Both built-in directories are available in the |
| `KERNEL_OUT` | `.build-k3/linux` | Linux output destination when running the live test preparation script directly. `K3_BUILD_DIR/linux` |
| `LINUX_OUT` | `.build-k3/ftpm-ima-linux` | Linux output destination for fTPM and IMA. Pass to both build and test when changing |
| `QEMU`、`SBI` | `$PREFIX/bin/qemu-system-riscv64`、`$PREFIX/firmware/k3/fw_dynamic.bin` | QEMU and firmware for fTPM and IMA RUUNNER |
| `BOOT_DTB`、`TEE_ELF` | `.build-k3/optee-coexist/boot.dtb`, in the same directory `out/core/tee.elf` | fTPM・IMA Runner DTB and Core |
| `FTPM_TA`、`TEE_SUPPLICANT` | `.build-k3/ftpm-test/` The following build Result | fTPM・IMA Runner signed TA and static supplicant |
| `OUT`、`TIMEOUT`、`SSTC` | `.build-k3/ftpm-ima`、`180` s `on` | fTPM/IMA Runner Log destination, Limit time for each startup, Sstc setting |

`run-qemu.py` Install, log, time limit, and Sstc
`--prefix`、`--logs`、`--timeout`、`--sstc` ..
Configuration 3 `OPTEE_PREFIX`、`OPEN_SBI_OUT`、`TEST_OUT` is a variable in the execution example.
When changing the location, use the same value with each command of the build, placement, and testing.
Additional SDK/SM variables and output destinations[Makefile configuration variable](make-build-install.md#設定変数)See
