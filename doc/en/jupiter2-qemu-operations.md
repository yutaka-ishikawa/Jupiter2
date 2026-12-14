**English** | [日本語](../ja/jupiter2-qemu-operations.md)

<a id="jupiter2-qemu起動guest操作既存環境の更新"></a>

# Jupiter2 QEMU: Startup, guest operation, update existing environment

This is a page that separates QEMU-specific operation description from the page.
RAM setting and RAM start[Phase 3 of the sintering ME](../../README.md#phase-deploy)、
build/install[make](make-build-install.md)See
The following commands for the development PC run on the root of the public repository:

<a id="1-起動に使う配置先とファイル"></a>

## 1. Placement and files to use for startup

| RECRUIT | Default location | guest rootfs |
| --- | --- | --- |
| Keystone | `install/keystone/` | `rootfs/keystone-rootfs.img` |
| Bianbu | `install/bianbu/` | `rootfs/bianbu-rootfs.img` |

Both use QEMU/OpenSBI/Linux source for the same K3, and add the corresponding driver/S/Eyrie sample/guest tool to the Keystone side.
QEMU `jupiter2` upstream keystone `virt` Not a configuration to switch to.
However, Jupiter2 model is `virt` This is a partial model based on the board.[Default List](jupiter2-qemu-hardware-test-gaps.md)See

In normal Makefile, build it first and place it in the directory for the development PC.

```bash
make build JOBS=20
make install
```

**Before updating the existing rootfs with install, please shutdown QEMU and disconnect unmounted loop if it is on the host.**
`make install` does not compile. If you don't have any necessary results, run the build that corresponds to the future.

<a id="2-qemuの起動オプション"></a>

## 2. QEMU startup options

```bash
bash scripts/run-k3.sh
bash scripts/run-k3.sh --image keystone
bash scripts/run-k3.sh --image bianbu

# 同じソースで、従来構成とPMP16/32個混在を比較
bash scripts/run-k3.sh --image keystone --pmp-profile uniform16
bash scripts/run-k3.sh --image keystone --pmp-profile mixed
```

`--image` is the option to select the default location, and does not rebuild.
16 Hart, 2 GiB RAM, for diagnosis `init=/bin/bash`. .
`uniform16` 16 pieces of Hart, 16 bytes of granularity,`mixed` Hart 0 to 7 16 pieces, Hart 8 to 15 32 pieces, all Hart particle size 4 KiB.
The mix profile reproduces the PMP configuration, and does not reproduce the entire X100/A100 connection or periminary equipment.

Example of specifying a different installation destination or individual file.

```bash
bash scripts/run-k3.sh --prefix "$PWD/install/keystone-v2"

bash scripts/run-k3.sh --image keystone \
  --qemu /path/to/qemu-system-riscv64 \
  --bios /path/to/fw_dynamic.bin \
  --kernel /path/to/Image \
  --rootfs /path/to/keystone-rootfs.img
```

| OPTION | RECRUIT |
| --- | --- |
| `--hostfs DIR` | Host directory shared to guest. The default is the repository |
| `--sstc on` / `--sstc off` | Comparison of the coexistence path between host Sstc and SM M_TIMER |
| `--gdb` | Stop with reset and wait for connection to 127.0.0.1:1234 |
| `--console` | serial/mon.xer.Ctrl-A C |
| `--monitor` | 127.0.0.1: Enable 4444 mon-mount |
| `--memory SIZE` | Guest memory capacity |
| `--append TEXT` | Linux Start Argument Overwrite |

When Sstc is supported, Linux Sstc is maintained and Enclave is handled by SM’s independent M_TIMER.
[Collaborative method](keystone-sstc-coexistence.md)See
The previous explanation of "Remove Sstc Overall" is not the current method.

<a id="3-guestの共有ディレクトリモジュールshutdown"></a>

## 3. Guest shared directory module shutdown

Next, run in QEMU's Linux guest.

```bash
mkdir -p /proc /sys
mountpoint -q /proc || mount -t proc proc /proc
mountpoint -q /sys || mount -t sysfs sysfs /sys
mount-hostshare
/usr/bin/run-keystone-hello
/usr/share/keystone/examples/hello-native.ke
```

`mount-hostshare` 9p Share `/mnt/host` mount to. Specify the argument if you use an alias.
`init=/bin/bash` proc/sysfs
`run-keystone-hello` mount, load the corresponding driver, execute hello.
If there is no basic command, the guest tools include static RSC-V BusyBox.

```bash
shutdown -h now
# または
poweroff
```

shutdown helper ends after the read-only remount of the rootfs.
If rootfs cannot be read-only, the stop processing is canceled.
`sbi_hsm_exit: ERR: The hart is in invalid state [0]`, if you want to start
[Reset](keystone-system-reset.md)Please check the following.

Module Network Command, Depmod, and Guest Tools
[Guest Commands](keystone-guest-commands.md)See
QEMU tool is not a procedure to copy the tool to bundle for real machine.

<a id="4-sampleとverificationを実行する"></a>

## 4. executing sample and verification

<a id="基本sample群"></a>

### Basic sample group

After build/install, run on the development PC.

```bash
python3 samples/run-qemu.py --basic --crypto unavailable --sstc on
```

This execution runs sample from Linux of system QEMU, and records log and input hash.
`--basic` explicitly skips an example of using attestation/sealing.
If you include a cigarette sample, use the corresponding QEMU development key profile and the public metadata,
[Sample](../../samples/README.md), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,[cryptocurrency](../../verifications/crypto/README.md)Please follow.

Current `samples/run-qemu.py` Use the regular launcher setting to avoid the mixer PMP options.
The mixed configuration is performed manually in guest or separately in the following dedicated tests.

<a id="ksb-073の二種sample混在pmp回帰試験"></a>

### KSB series 3 sample and mixed PMP reciprocating test

Use dedicated initramfs, including real Linux, compatible driver, RSC-V shared library, hello/native.
executable command, test kernel configuration, modifications before and after UART, binary hash
[Comparison Test for UTM Restoration](jupiter2-utm-host-access-issue.md#6-実qemuでのsample回帰試験結果). . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
Script `../scripts/tests/jupiter2-ram-boot/`. . . . .

<a id="verification全体"></a>

### GET IN

Build the guest program and corresponding kernel modules required for development PC.

```bash
make verifications JOBS=20
make install-verifications
```

Then, in the corresponding real Linux guest[verification procedure](../../verifications/README.md)Run run-all.
Please record the result of build, sample, dedicated startup test, and verification separately.
[QA Method](keystone-verification-methods.md)The test range is distinguished.

<a id="5-既存環境を更新する"></a>

## 5. Update existing environments

<a id="smopensbiだけを更新する"></a>

### Update only SM/OpenSBI

After stopping guest, run on the development PC.

```bash
make firmware JOBS=20
make install-opensbi
bash scripts/run-k3.sh --image keystone
```

`PREFIX` Specify the same directory in the same directory in the help build/install/run.
You don't need to replace kernel or rootfs with SM only. Please rerun sample with the updated firmware.

<a id="sdkeyriesampleを更新する"></a>

### Update SDK/Eyrie/sample

Rebuild on the development PC and update the placement for the stopped guest.

```bash
make keystone JOBS=20
make install-eyrie install-linux install-samples install-keystone
```

`make keystone` re-create the current package and the corresponding driver.
`install-keystone` overlay is reflected in rootfs.

You can also update the basic package only from the shared directory of the booted guest.

```bash
mount-hostshare
cp /mnt/host/.build-keystone/examples/hello/hello.ke /usr/share/keystone/examples/hello.ke
cp /mnt/host/.build-keystone/examples/hello-native/hello-native.ke /usr/share/keystone/examples/hello-native.ke
chmod +x /usr/share/keystone/examples/*.ke
run-keystone-hello
```

`--hostfs` or change the build destination, adjust the path.

<a id="guest-helperだけを更新する"></a>

### Only guest helper is updated

Build helper on your development PC.

```bash
bash scripts/build-keystone-guest-tools.sh
```

Disable sharing with guest and run installer.

```bash
mkdir -p /mnt/host
mountpoint -q /mnt/host || mount -t 9p -o trans=virtio,version=9p2000.L hostshare /mnt/host
bash /mnt/host/scripts/install-keystone-guest-tools.sh
```

Keystone drivers and samples are not added to the usual Bianbu image only by the helper placement.

<a id="6-bianbu用旧一括スクリプトを使う場合"></a>

## 6. Bianbu script

Normally, use build/install separation by make of README.
The entrance to use existing bunch script is as follows.

```bash
# Bianbu側のQEMU/kernel/firmware/rootfs
bash scripts/build-install-k3.sh --jobs 20

# Bianbu rootfsだけを作成
bash scripts/build-install-k3.sh --only rootfs

# SDK/Eyrie/sampleだけを準備
bash scripts/build-install-keystone.sh --only sdk --jobs 20
```

`build-install-k3.sh`:`--only qemu|firmware|linux`、`--prefix`、`--build-dir`. .
Keystone bunch scripts can reuse existing Bianbu QEMU/kernel, and the firmware builds from the current SM/OpenSBI.
kernel build Image and Module.

```bash
# 既存imageを残し、新しい配置先に作る例
bash scripts/build-install-keystone.sh \
  --base-prefix "$PWD/install/keystone" --prefix "$PWD/install/keystone-v2" --jobs 20
bash scripts/run-k3.sh --prefix "$PWD/install/keystone-v2"
```

rootfs[Bianbu 26.04 base](https://archive.spacemit.com/bianbu-base/bianbu-base-26.04-base-riscv64.tar.gz)8 GiB sparse ext4
If you prepare the archive manually `--rootfs-archive FILE` If there is a hash, independently acquired `--rootfs-sha256 HASH`..
In old mke2fs, use directory input in flakeroot and hold the owner, mode, link, and device node.
This fallback does not restore extensions and file capability.
To create and update rootfs and start compiler, check and distinguish the role of make target scripts to use.

<a id="7-停止位置の調査とbuildのcleanup"></a>

## 7. Stop position investigation and build cleanup

The timer cannot be determined by the RCU 's display.
Stop running guest and enable SM progress log only if necessary.

```bash
KEYSTONE_SM_TRACE=1 make firmware JOBS=20
make install-opensbi
bash scripts/run-k3.sh --image keystone
```

Check the trace valid display at boot time and record the final completion position of ATE, PMP broadcast/ , hash, RUN, etc.
To return `KEYSTONE_SM_TRACE=0 make firmware` rebuild/install.
This is not a procedure to uncheck PMP or to increase timeout only without checking the stopping point.

| Symptoms and Objectives | RECRUIT |
| --- | --- |
| Eyrie Inlet Illegal instruction, build-id/loader problem | [Eyrie Inlet Survey](keystone-eyrie-entry-build-id.md)、[cumulative correction record](keystone-cumulative-changes.md) |
| 139 ending with UTM read in host dispatch | [KSB-073](jupiter2-utm-host-access-issue.md) |
| Large capacity EPM and CMA | [Large capacity EPM](keystone-large-epm.md) |
| module/network command missing | [Guest Commands](keystone-guest-commands.md) |
| Source changes for each update | [make](make-build-install.md) |

If you want to clean the generated build intermediate, you can stop running build and use the dedicated script.

```bash
bash scripts/clean-k3.sh --dry-run
bash scripts/clean-k3.sh --only firmware
```

`--only qemu|linux`、`--build-dir DIR` can also be specified.
separate from source, stored rootfs, and deleted files.

<a id="8-現在の確認範囲"></a>

## 8. Current confirmation range

If you want to make DTB acquired from the actual machine,[How to align real machine DTB and QEMU](jupiter2-qemu-hardware-test-gaps.md#8-実機dtbを基準にqemuの再現範囲を調べる)See

The previous sample execution result is[samples/results.md](../../samples/results.md)、
KSB: 8 times of real Linux before and after the KSB: 2[Comparison Test](jupiter2-utm-host-access-issue.md)See
The above example is not the meaning that all profiles, sample and verification have been re-run.
QEMU and actual machine differences, and verified ranges[Default List](jupiter2-qemu-hardware-test-gaps.md), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,[Bulletin](keystone-bug-report.md)track
