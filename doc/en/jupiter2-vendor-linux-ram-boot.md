**English** | [日本語](../ja/jupiter2-vendor-linux-ram-boot.md)

<a id="milk-v-jupiter2で販売元linuxを一時起動する"></a>

# Milk-V Jupiter2

Launch U-Boot with the RAM startup image included with Keystone and OP-TEE, and use the source Linux, initrd, and DTB on UFS.
U-Boot RAM `saveenv` No need to be

<a id="起動の前提条件"></a>

## Startup Prerequisites

- Created with the same build on the development PC `FSBL.bin` Keystone OP-TEE
  `ram-boot-keystone.itb` Prepare. In the U-Boot of the integrated FIT `scsi`、`unzip`、`booti` It is assumed that it can be used.
- UFS boot partition (in this example, U-Boot) `scsi 0:2`) の
  **Before Change `env_k3.txt` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `env_k3.txt.org` Saved as**It is assumed that it is.
  This partition on Linux `/boot` If you are mounting to `/boot/env_k3.txt.org` . .
  If you don't have to save it yet, you can buy it. `env_k3.txt` Please copy it before changing.
  If you have already changed, you can place it from the backup before the change you have saved.
- Make sure that the configuration is the Kernel, initrd, and DTB for the actual model are left in the same boot partition.
  In this example `/vmlinuz-6.18.3-generic`、`/initrd.img-6.18.3-generic`、
  `/spacemit/6.18.3-generic/k3-pico-itx.dtb` ..
- Make sure the root file system of the Linux source and the module set corresponding to the kernel remains.
  NEXT `root=PARTUUID` use the value of the route partition.

<a id="usbからfsblと統合fitをramへ転送する"></a>

## Transfer FIT integrated from USB to FSBL to RAM

The following USB transfer and U-Boot start are confirmed by actual machine.
[RAM Startup Guide](jupiter2-ram-boot-guide.md)according to the UART and USB connected
Press the FDL button to turn on the power.

The same build on the development PC `FSBL.bin` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `ram-boot-keystone.itb` Defining a directory with
First, check the ROM fastboot device and transfer the FSBL to execute it.

```bash
IMAGES=.
FSBL="$IMAGES/FSBL.bin"
UBOOT="$IMAGES/ram-boot-keystone.itb"
sudo fastboot devices
sudo fastboot stage "$FSBL"
sudo fastboot continue
```

Check the completion of initialization of the program with UART and wait until the USB is re-recognized as a SPL fastboot device.
The following serial number is the actual machine. `fastboot devices` Attach to the display.
`max-download-size` After confirming that the FIT fits `stage` Go to

```bash
sudo fastboot devices
sudo fastboot -s HW4MPK3321280144 getvar max-download-size
sudo fastboot -s HW4MPK3321280144 getvar version
sudo fastboot -s HW4MPK3321280144 stage "$UBOOT"
sudo fastboot -s HW4MPK3321280144 continue
```

Stop U-Boot auto start with UART,`=>` Enter the prompt.

<a id="販売元の設定を取り込む"></a>

## Import the original settings

U-Boot `=>` type. `load` After the success, proceed to the next line.

```text
scsi scan
ls scsi 0:2 /
setenv kernel_addr_r 0x140000000
load scsi 0:2 ${kernel_addr_r} /env_k3.txt.org
env import -t ${kernel_addr_r} ${filesize}
printenv knl_name ramdisk_name dtb_dir ramdisk_addr
ls scsi 0:2 /${dtb_dir}/
```

The setting used by the actual machine is `knl_name=vmlinuz-6.18.3-generic`、
`ramdisk_name=initrd.img-6.18.3-generic`、`dtb_dir=spacemit/6.18.3-generic`、
`ramdisk_addr=0x130000000` DTB
`k3-pico-itx.dtb` Check `bootcmd` is not required by manual startup.

<a id="カーネルをramで展開して起動する"></a>

## Launch kernel by RAM

The following address is the value of this RAM startup configuration. If you use it in another configuration,
RECRUIT `0x148000000` The range from 128 MiB is available to use RAM, and the booking area and weight are not included.

```text
setenv fdtfile k3-pico-itx.dtb
setenv fdt_addr_r 0x138000000
load scsi 0:2 ${kernel_addr_r} /${knl_name}
unzip ${kernel_addr_r} 0x148000000 0x08000000
md.b 0x148000030 10
```

`unzip` to dump `52 49 53 43 56`（`RISCV`)
Next, read initrd and DTB.`initrd_size` saves the initrd to the left.

```text
load scsi 0:2 ${ramdisk_addr} /${ramdisk_name}
setenv initrd_size ${filesize}
load scsi 0:2 ${fdt_addr_r} /${dtb_dir}/${fdtfile}
fdt addr ${fdt_addr_r}
fdt header
```

`fdt header` } else { `magic: 0xd00dfeed` When the display is displayed, it will start.
: : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : `root=PARTUUID` This is the actual machine, so if you use another route partition, replace it.

```text
setenv bootargs console=ttyS0,115200 earlycon=sbi root=PARTUUID=73708e51-d3a9-4b6f-ab55-894cd1d8b4a0 rootwait rw loglevel=8
booti 0x148000000 ${ramdisk_addr}:${initrd_size} ${fdt_addr_r}
```

`Starting kernel ...` I will go to Linux if I get it.
Linux `uname -r` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `6.18.3-generic` . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
The collected log shows the kernel deployment and recognition of DTB headers.
