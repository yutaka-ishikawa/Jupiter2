**English** | [日本語](../ja/keystone-guest-commands.md)

<a id="keystoneイメージのモジュールネットワークコマンド"></a>

# Keystone Image Module Network Command

<a id="原因と変更"></a>

## Causes and Changes

The previous BusyBox only incorporates insmod and lsmod.
`busybox rmmod` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `applet not found` not PATH,
rmmod itself was not built.

Change the build and installer of guest tools and
`/usr/bin` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `/usr/sbin` Place the command as both.
Each command is `/usr/libexec/keystone/busybox` . . .

| RECRUIT | command |
| --- | --- |
| Modules loading/unloading list | insmod、rmmod、lsmod |
| Load, debug, and information including dependencies | modprobe、depmod、modinfo |
| Address, Link, Route, Neighborhood Information | ip |
| Contact Us | ping、ping6 |
| Other Network Check | ifconfig、route、netstat、hostname |

`ip` Includes the BusyBox implementation of address/link/route/rule/neigh/tunnel.
not to provide all features of the iproute2 version.
The search destination of the module matches the existing image `/usr/lib/modules` Set to

<a id="既存イメージへの追加"></a>

## Add to existing image

In the host repository root:

```bash
git pull
bash scripts/build-keystone-guest-tools.sh
```

Cross compiler for the src-v and existing build dependencies commands are required.
The generated `.build-keystone/guest-tools/busybox`。

On QEMU Guest On Operation:

```bash
mount-hostshare
bash /mnt/host/scripts/install-keystone-guest-tools.sh
hash -r

mkdir -p /proc /sys
mountpoint -q /proc || mount -t proc proc /proc
mountpoint -q /sys || mount -t sysfs sysfs /sys

command -v insmod rmmod lsmod modprobe depmod modinfo ip
lsmod
ip addr
ip route
```

This install is written to guest rootfs, so it can be read and write
The disk image remains after the next launch. No firmware or kernel rebuild.

Unmounted `mount-hostshare` If not, the existing mount command:

```bash
mkdir -p /mnt/host
mount -t 9p -o trans=virtio,version=9p2000.L hostshare /mnt/host
bash /mnt/host/scripts/install-keystone-guest-tools.sh
```

<a id="lsmodで-procmodules-が見つからない場合"></a>

## lsmod `/proc/modules` If you are not found

```text
lsmod: can't open '/proc/modules': No such file or directory
```

Default `init=/bin/bash` Since it does not pass the initialization by normal init,
pro. The sysfs and pro. The commands are not mounted.
`lsmod` Read `/proc/modules` does not appear until the procfs are mounted.
QEMU Guest:

```bash
mkdir -p /proc /sys
mountpoint -q /proc || mount -t proc proc /proc
mountpoint -q /sys || mount -t sysfs sysfs /sys
lsmod
ip addr
```

`mountpoint` If not, use the bundled BusyBox.

```bash
BB=/usr/libexec/keystone/busybox
$BB mkdir -p /proc /sys
$BB mountpoint -q /proc || $BB mount -t proc proc /proc
$BB mountpoint -q /sys || $BB mount -t sysfs sysfs /sys
```

The mount state is not inherited after the guest restart.
`init=/bin/bash` check before using the command.
`/proc/modules` is a virtual file provided by the kernel, so it is not created manually.

<a id="新規イメージ"></a>

## New image

`bash scripts/build-install-keystone.sh` Build and Place Guest Tools
To call, these commands are included in the new Keystone image.
The mechanism to protect existing images is as usual, and use separate prefix when regenerating.
If you only add to an existing image, use the installer above.

<a id="ドライバ更新時の例"></a>

## Examples of Driver Update

The new built driver is shared and there is no running enclave:

```bash
lsmod
rmmod keystone_driver
insmod /mnt/host/.build-keystone/driver/keystone-driver.ko
```

rmmod is not required if unloaded.
Update the latest version when you replace the driver for next startup.

```bash
cp /mnt/host/.build-keystone/driver/keystone-driver.ko \
  /usr/lib/modules/$(uname -r)/extra/keystone-driver.ko
depmod -a
modinfo keystone_driver
# 未ロードのときに使用
modprobe keystone_driver
```

insmod directly loads the specified file. modprobe is made with depmod
To use modules.dep, execute the depmod file after arriving a new file.
The kernel and module must be matched as usual.
CMA reservations for 256 MiB EPM are different changes and guests need to restart to reflect.

<a id="確認した範囲2026-11-08"></a>

## Verified range (2026-11-08)

- Static RSC-V BusyBox cross-build success.
- Check the validation of 13 cts after building configuration inspection.
- QEMU user mode `--list` check all 13 commands.
- QEMU user mode `ip addr` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `rmmod --help` . . .
  `ip addr` The test host network is displayed in the
  QEMU System is not a network of guests.
- 5 successful stage tests. All commands are placed, the boundary of arguments is transferred,
  Check the safe replacement of existing systemctl symbolic links.
- Unrunning and loading of the actual system guest is not executed here.
