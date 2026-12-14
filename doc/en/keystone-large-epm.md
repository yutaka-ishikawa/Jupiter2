**English** | [日本語](../ja/keystone-large-epm.md)

<a id="256-mib-epmの準備と実sm統合試験"></a>

# 256 MiB EPM Preparation and Real SM Integration Test

<a id="ドライバと起動引数"></a>

## Driver and Start Argument

256 MiB class EPM uses the physical continuous area of CMA in addition to the usual buddy allocator.
The driver defines the boundary conditions including the maximum order, and sets the 64 bit DMA mask
`dma_alloc_pages()` CPU physical address and DMA handle to pass to SM
RAM of K3 is 4 GiB or higher, so it is not using 32 bit DMA.

Keystone `scripts/run-k3.sh` Default arguments:

```text
cma=512M@4G-16G
```

Specify the explicit range because the default CMA reservation range of the above SC-V is not included as K3 RAM in less than 4 GiB.
In actual machine, you can choose the actual RAM and reservation area.`--append` If specified
This argument is included by yourself. Changes to CMA bookings are reflected after guest restarts.

```bash
# ゲスト。必要なら先にprocfsをマウントする
cat /proc/cmdline
grep Cma /proc/meminfo
```

`CmaTotal: 524288 kB` Check. The capacity and fragmentation can fail to ensure.
256 MiB free memory is added to EPM overhead such as ELF/runtime,
The reservation is 512 MiB with a margin. It does not guarantee multiple large capacity enclave at the same time.
UTM is not subject to this modification.

<a id="ドライバの更新"></a>

## Driver Update

hosts with a complete kernel output that matches the image in use:

```bash
cmp install/keystone/boot/k3/Image .build-k3/linux/arch/riscv/boot/Image
test -s .build-k3/linux/Module.symvers
mkdir -p .build-keystone/driver
cp -a keystone/linux-keystone-driver/. .build-keystone/driver/
make -C linux-k3 O="$PWD/.build-k3/linux" ARCH=riscv \
  CROSS_COMPILE=riscv64-linux-gnu- M="$PWD/.build-keystone/driver" \
  KEYSTONE_SDK_DIR="$PWD/.build-keystone/sdk-install" modules
```

In the absence of enclave running on the guest:

```bash
mount-hostshare
# ロード済みの場合だけ。使用中なら強制しない
rmmod keystone_driver
insmod /mnt/host/.build-keystone/driver/keystone-driver.ko
cp /mnt/host/.build-keystone/driver/keystone-driver.ko \
  /usr/lib/modules/$(uname -r)/extra/keystone-driver.ko
depmod -a
```

Installing tools to existing images [Guest Commands](keystone-guest-commands.md) See
The new image is build-install-keystone.sh. The modified version of the driver is placed.

<a id="実際のsm実行まで確認する"></a>

## Check to the actual SM execution

Rebuild the SDK on the host:

```bash
bash scripts/build-install-keystone.sh --only sdk
make -C verifications guest
```

Guest:

```bash
cd /mnt/host/verifications/edgecall
EDGE_VERIFY_PACKAGE=build/guest-256/edgecall.ke bash run-guest.sh --data-only
```

256 The enclave of MiB setting is created and executed with real SM, and up to OCALL/RESUME and EXIT/DESTROY
A successful radar. It is different from reading and writing diagnosis to all capacity.
[All tests without omitting](../../verifications/README.md)executing real SBI error response and PMP probe.

Removed the simulated trial of previous epm-allocation and the dedicated test that does not FISIZE to SM.
Now use the above test through the normal life cycle of enclave.
4 MiB buddy and OCALL return success report are available for real guest,
256 MiB integration test has not been successfully executed.

CMA After Securing `PMP global set unavailable or incomplete` / 100003
TOR readback verification of former SM is not supported.[Causes and Fixes](keystone-tor-pmp.md): : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : } : } } } : } } } } else { } else { } else { } else { } else {
Please update the firmware and start QEMU.

TOR after modification `mm/mm.c` ''', if you want to fin with the aligning assert,
[Corresponsible CMA and cumulative correction on Eyrie side](keystone-cumulative-changes.md)See
Rebuild Eyrie/loader to update the test package.
