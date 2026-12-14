**English** | [日本語](../ja/make-build-install.md)

<a id="makefile-buildとinstallの分離"></a>

# Makefile: Separation of build and install

<a id="基本操作"></a>

## RECRUIT

Runs directly under the repository. If there is no dependency package,
`sudo bash scripts/install-build-deps.sh` Please do not use the following:

```bash
make JOBS=4           # 全体のbuildのみ。make buildと同じ
make install          # ビルド済み成果物のinstallのみ
```

If you do both with one command:

```bash
make build-install JOBS=4
```

The initial version of Makefile was installed with build and install, but it is now separated.
`make install` does not depend on the build target and does not start compile.
If you don't have any results, you will be an error, so please run the necessary build.
install does not determine the freshness of the old product. After the source change, it is used in the order of build→install.

<a id="op-teekeystone同居試験のビルド"></a>

## OP-TEE・Keystone

| executable command | Result |
| --- | --- |
| `make optee-coexist JOBS=20 CROSS_COMPILE=riscv64-linux-gnu-` | Include TA for verification `.build-k3/optee-coexist/out/core/tee.elf` for sampling64 `optee_client` |
| `make optee-coexist-test` | `.build-k3/optee-coexist/boot.dtb` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `coexist.cpio` |

The two targets for the same-purpose trial are explicitly executed when needed.
`optee-coexist-test` Before `make build` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `make install` ,
GET STARTED `make optee-coexist` for sampling64 `optee_client` Prepare.
If there is no commodity in the default location,`optee-coexist` GET / Build.
When using another location `OPTEE_CLIENT_OUT` ..
[Build and QEMU test procedure](../../verifications/optee-coexistence/README.md#keystoneの統合試験に同居試験を追加)

<a id="設定変数"></a>

## Configuration variable

In the standard procedure, `export` No need to be used. `PATH` lay
Propeller for Living Test64 `optee_client` generates the default directory if necessary.
Overwrite for each target `make ターゲット 変数=値` ..
The relative path of the table below is the repository root criteria.

| Parameters of Route Makefile | Default value | RECRUIT |
| --- | --- | --- |
| `CROSS_COMPILE` | `riscv64-linux-gnu-` | Beginner64 Cross Tool Chain Prefix. Prefixes with absolute paths can also be specified |
| `JOBS` | `nproc` Result | Number of Concurrent Builds |
| `PREFIX` | `install/keystone` | Installed. `make run` and the destination of preparation for the same test |
| `K3_BUILD_DIR` | `.build-k3` | QEMU, Linux, OpenSBI build output destination |
| `KEYSTONE_BUILD_DIR` | `.build-keystone` | SDK, driver, stage, etc. |
| `OPTEE_CLIENT_OUT` | `.build-k3/optee-coexist/client/usr` | For sampling64 for living test `include/tee_client_api.h` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `lib/libteec.a` The parent directory of |
| `KEYSTONE_SM_OPT_LEVEL` | `2` | SM optimization level. `0`、`1`、`2`、`3`、`s`、`z` |
| `ROOTFS_ARCHIVE` | AIR | Custom rootfs archive path |
| `ROOTFS_SHA256` | AIR | SHA-256 for custom rootfs archive validation |

The following is a script of the project called from the rootMakefile.
Additional environment variables.

| } else { | Default and Use |
| --- | --- |
| `KEYSTONE_PMP_PROFILE` | `mixed`.SM PMP Profile |
| `KEYSTONE_SM_TRACE` | `0`. If you prefer SM trace `1` |
| `KEYSTONE_CRYPTO_SEED_FILE` | `${XDG_STATE_HOME:-$HOME/.local/state}/keystone-k3/qemu-dev.seed`.Key generation seed for QEMU development |
| `XDG_STATE_HOME` | Unset `$HOME/.local/state`.Use to the default saver of development seeds |
| `CFLAGS`、`CXXFLAGS` | No additional flags. Additional flags passed to the SDK/Eyrie C/C++ build |

If you call the idle test preparation script directly,`KERNEL_OUT` Linux build output
(default) `.build-k3/linux`). Make targets
`K3_BUILD_DIR/linux` sudo. If you call Core build script directly
`JOBS` Default `20` 3 Result for living `.build-k3/optee-coexist/`
Create underneath.

Linux source and output destination for non-consolidated build scripts `KERNEL_SRC`...`OUT_DIR` , ,
SM Build `KEYSTONE_RNG_BACKEND`...`KEYSTONE_CRYPTO_PROVIDER` . .
The root Makefile is installed in Linux source and destination, and the firmware settings are
`opensbi`、`rng`、`crypto` Select by target.

<a id="ftpmとimaの試験設定"></a>

### Test settings for fTPM and IMA

`make ftpm-ima` : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : } , } , } , } } , } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { `JOBS` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `CROSS_COMPILE` ..
`LINUX_OUT` Once you change the value, pass the same value to both build and rude.
Specify the output destination different from the usual Linux build.

NEXT `scripts/tests/jupiter2-ftpm-ima-qemu.sh` Configuration variable.
The path is based on the repository root, and the default value is used by the script to convert to absolute path.

| Environment Parameter | Default value | RECRUIT |
| --- | --- | --- |
| `PREFIX` | `install/keystone` | QEMU and OpenSBI |
| `QEMU` | `$PREFIX/bin/qemu-system-riscv64` | QEMU executable file |
| `SBI` | `$PREFIX/firmware/k3/fw_dynamic.bin` | OpenSBI+Keystone Firmware |
| `BOOT_DTB` | `.build-k3/optee-coexist/boot.dtb` | 16 hart・2 OP-TEE pre-start DTB of GiB |
| `TEE_ELF` | `.build-k3/optee-coexist/out/core/tee.elf` | OP-TEE Core |
| `FTPM_TA` | `.build-k3/ftpm-test/ta/bc50d971-d4c9-42c4-82cb-343fb7f37896.ta` | SIGNED FTPM TA |
| `TEE_SUPPLICANT` | `.build-k3/ftpm-test/client/tee-supplicant/tee-supplicant` | Static sampling 64 version supplicant |
| `LINUX_OUT` | `.build-k3/ftpm-ima-linux` | Linux Image, Module, Initramfs Tool, Test Command Line Build Output |
| `OUT` | `.build-k3/ftpm-ima` | initramfs and UART log output destinations |
| `TIMEOUT` | `180` | Limit time for each QEMU startup (sec) |
| `SSTC` | `on` | QEMU's Sstc Settings (in Japanese)`on` } else { `off`).Default value is for the same-day test `--sstc on` } else { |

For example, if you want to change the time limit, you can:

```bash
TIMEOUT=300 bash scripts/tests/jupiter2-ftpm-ima-qemu.sh
```

<a id="個別のbuildとinstall"></a>

## Separate build and install

| RECRUIT | build command | install command | RECRUIT |
| --- | --- | --- | --- |
| QEMU | `make qemu` | `make install-qemu` | system emulator, qemu-img, QEMU data |
| OpenSBI＋SM | `make opensbi` | `make install-opensbi` | Normal auto version of firmware that has been linked to OpenSBI by compiling SM |
| Keystone SM | `make sm` | No install | Link to OpenSBI `sm-combined.o`.Firmware for startup `make opensbi` Make it |
| Linux | `make linux` | `make install-linux` | Image, DTB, config, kernel modules |
| Eyrie＋SDK | `make eyrie` | `make install-eyrie` | Package with SDK, Eyrie, hello/hello-native runtime |
| Keystone | `make keystone` | `make install-keystone` | Build drivers and guest tools with SM, Stella/Eyrie and supported Linux. Install to rootfs |
| Number 3 | `make rng` | `make install-rng` | Zkr/Jupiter2/counter version of firmware. Create random number validation package when build. |
| 3002/3003Development profile | `make crypto` | `make install-crypto` | QEMU development key firmware, public pin/regulator, dedicated verification |
| verifications | `make verifications` | `make install-verifications` | Kernel Modules for Guest Verification Programs and Verification |
| samples | `make samples` | `make install-samples` | `samples/Makefile` Build Hello/native/attestor/tests from |

`make sdk` build of SDK/Eyrie/examples,`make firmware` : `make opensbi` '''
As a alias of spelling `make erie` / `make install-erie`、
`make openSBI` / `make install-openSBI` ...
`make guest` : `make keystone` alias, only build.

Builds the dependencies you need in individual build.
for example, because verifications .ko requires a full Linux build,
`make verifications` build Linux and SDK/Eyrie.
In the existing SDK script, we can process Eyrie and example together,
`make eyrie` also handles SDK/examples.

Keystone SM is linked to OpenSBI instead of a separate startup image.
The following order is to reflect SM changes to the start.

```bash
make opensbi JOBS=4
make install-opensbi
```

If you want to update hello in rootfs after Eyrie change:

```bash
make keystone JOBS=4
make install-eyrie install-linux install-keystone
```

`install-keystone` rootfs update. `install-opensbi` . .
If the SHA256 of the kernel Image and the SHA256 of the image recorded at the driver build are not matched
Disables the reflection of rootfs.

<a id="build成果物とinstall先"></a>

## build Result and install destination

build does not update the final installation destination or existing rootfs.
to avoid 9p sharing, only crypto development device root saves between rebuild and
Saves the host's state directory.
[crypto verification](../../verifications/crypto/README.md) See
The output of the existing build-install script is also directed to the stage for build.
SDK `cmake --install` is the process to place the SDK for development in the build directory.

| RECRUIT | Default location |
| --- | --- |
| QEMU/Linux/normal working area of firmware | `.build-k3/` |
| SDK/Eyrie/driver/number of working areas of firmware | `.build-keystone/` |
| Result before installation | `.build-keystone/stage/` |
| The file group reflected in rootfs | `.build-keystone/guest-overlay/` |
| build/sample | directory `build/` と検証.ko |
| Final installation | `install/keystone/` |

Main configuration of the install destination:

```text
install/keystone/
├── bin/                         QEMU、qemu-img等
├── boot/k3/                     Linux Image、DTB、config
├── firmware/k3/                 通常firmwareとrng-*別firmware
├── lib/modules/                 ホスト側に配置するゲスト用kernel modules
├── rootfs/keystone-rootfs.img    ゲストイメージ
├── sdk/                         開発用SDK
├── runtime/{hello,hello-native}/ Eyrie、loader、runtime設定記録
└── share/keystone/
    ├── examples/                hello/hello-nativeパッケージ
    ├── verifications/           ソース・build成果物・実行スクリプト
    └── samples/                 ソース・build成果物
```

9p `/mnt/host` You can also run it.
The directory installed is also the host's result. It is not a process to copy a validation expression to the rootfs.
Only build/install will not run guest tests.

<a id="既存rootfsの更新"></a>

## Update existing rootfs

**Before install, please shutdown QEMU and disconnect unmounted loop if mounted on host.**
If rootfs is not installed, create new files from Bianbu.
This is a package processing, and it does not start the compiler. In the first time, you may download the archive.

The existing rootfs will be updated with a temporary copy of the same directory.
The target is the corresponding kernel modules, Keystone driver, hello, and guest tools.
keeps the added other guest files. SHA256 of the update files retrieved in debugfs
replaces the e2fsck inspection. The original image is preserved when the update fails.

The space for temporary copy is required (reflink is used in the corresponding FS).
We check the POSIX lock and loop connection, but we do not guarantee the detection of QEMU etc. that has been de-locked independently.
If the original FS has an inspection error, the update will be canceled. The old release module will not be deleted automatically.
The whole install rollback is not done. All the necessary installs are successfully installed and then start.

<a id="変数と依存関係"></a>

## Variables and Dependencies

```bash
make build JOBS=8
make build PREFIX="$PWD/install/dev" K3_BUILD_DIR="$PWD/.build-k3-dev" \
     KEYSTONE_BUILD_DIR="$PWD/.build-keystone-dev" JOBS=4
make install PREFIX="$PWD/install/dev" K3_BUILD_DIR="$PWD/.build-k3-dev" \
     KEYSTONE_BUILD_DIR="$PWD/.build-keystone-dev"
make install ROOTFS_ARCHIVE=/absolute/path/bianbu-base-26.04-base-riscv64.tar.gz
```

Specify the same directory configuration in build and install.
`ROOTFS_ARCHIVE` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `ROOTFS_SHA256` は、It is only used when creating new rootfs。
Processes are processed in order, and the number of lines in the process `JOBS` ..
`make -j` not `make JOBS=N` Please use

Each route defines the process to each build system. Each build system determines dependencies.
If you add a new C/C++ file, you can also use the corresponding CMakeLists.txt, Meson, Kbuild, SM source list, etc.
Please register as necessary. Since setting confirmation and firmware relink are not changed, it is not possible to close immediately.

<a id="確認範囲"></a>

## Check range

Build and final PREFIX of OpenSBI/SM, S.A.E.E., and samples via Makefile
I confirm. Also install OpenSBI, S/runtime, and samples to PREFIX temporarily,
I compared the original result and SHA256. I have confirmed that the rootfs update, failure retention, and refusal using actual ext4 is also confirmed. Because the full Linux result is not in the working environment,
All components are not supported by the build/install and the guest after updating.
Integrated testing [verification procedure](../../verifications/README.md)、
For random number testing [SBI 3001 Verification](../../verifications/random/README.md) See

FID 4000 for SDK driver and firmware update `make build-install`..
`make verifications`:`sbi-4000`'guest package' and 'kernel probe',
`make install-verifications` are also placed.
multimem is enabled in default K3 firmware.
[FID 4000 README](../../verifications/sbi-4000/README.md)See

<a id="samplesへのexample統合"></a>

## Example integration into samples

`make sdk` は、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、、`samples/Makefile` Make all apps.
After the app has changed `make -C samples`, Individual `make -C samples/attestation` Good in etc.
`make install-samples` is a common script, the README, and the 4 package.

Eyrie working directory `.build-keystone/sample-runtimes/{hello,hello-native}/{src,build}`。
} else {`.build-keystone/examples/{hello,hello-native}` put the compatible runtime/package.
Original `keystone/examples/` CMake app build is not usually called from workflow.
[Sample](../../samples/README.md), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,[Compatibility Differential](keystone-examples-integration.md)See

<a id="smの最適化レベル"></a>

## SMART OPTIFIED LEVEL

Normal `make opensbi`、`make sm`、`make keystone` SM `-O2` compile.
Makefile `KEYSTONE_SM_OPT_LEVEL ?= 2` export, and also compile script directly with SM build script
Use 2 when not specified. No experimental compiler wrapper is required for normal image creation.

```bash
make opensbi JOBS=4
# 診断・比較用。0/1/2/3/s/zのみ指定できる。
make opensbi JOBS=4 KEYSTONE_SM_OPT_LEVEL=0
# 既定のO2へ戻す
make opensbi JOBS=4
```

SM recompiles all translation unit for each call, and OpenSBI also updated SM object
Relink as dependencies. No manual clean is required to change the optimization level.
`sm-build-options.json` Prepare the compiler version, optimization, all sags, and target sources.
The destination is `K3_BUILD_DIR/firmware/` make stage placement, usually
`KEYSTONE_BUILD_DIR/stage/firmware/k3/`。`make install-opensbi` PREFIX `firmware/k3/` Configure it.
If there is no JSON in the old stage `make opensbi` Re-run from.

The final ITB of the O2 version is 271,903 bytes(mkimage 2023.01).
[Reduced capacity](jupiter2-firmware-size-reduction.md)See and check the final capacity even in the toolchain used.
QEMU guest and actual machine operation of the optimization version are not confirmed, and the operation confirmation of the capacity and operation is handled separately.
