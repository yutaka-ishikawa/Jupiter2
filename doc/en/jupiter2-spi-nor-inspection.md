**English** | [日本語](../ja/jupiter2-spi-nor-inspection.md)

<a id="jupiter2-spi-norの消去済み領域調査手順"></a>

# Jupiter2 SPI NOR Erased Area Survey Procedure

- Recorded date: November 11, 2026 (Japan time).
- RECRUIT[scripts/spi-nor-erased-ranges.py](../../scripts/spi-nor-erased-ranges.py)。
- Objective: All bytes are listed with 0xff erasure block from stored MTD dump.
- **No, write, delete or change partition to NOR.**
- AK Design:[jupiter2-ak-management.md](jupiter2-ak-management.md)。

<a id="1-実機から読取り専用で取得"></a>

## 1. Getting from real machine only for reading

Use dd and dd and dd and dd.
The MTD number changes by partition change, so check the name and size each time.

```bash
mkdir -p work/nor-inspection
cat /proc/mtd | tee work/nor-inspection/proc-mtd.txt
cat /sys/class/mtd/mtd6/name
cat /sys/class/mtd/mtd6/size
cat /sys/class/mtd/mtd6/erasesize
```

mtd6 is uboot, size is 6225920 (0x5f0000), erasesize is 4096.
If not match, use the following mtd6 specification as it is, and match it to the actual partition.
GET WITH NOR WILL BE RESTRICTED BY UPLOAD TOOLS.

```bash
sudo dd if=/dev/mtd6 of=work/nor-inspection/uboot-partition.bin bs=4096 status=progress
sha256sum work/nor-inspection/uboot-partition.bin
stat -c '%s bytes' work/nor-inspection/uboot-partition.bin
```

Check the dd end status and size. Do not fill read error with 0xff etc.
In order to overwrite the existing file to the output destination, the results of the previous collection will be removed to another directory.
dump can get the firmware/environment information, so it is locally managed and not registered on GitHub.
If you suspect unmatched, re-acquire in stationary state and compare the hash.

<a id="2-解析"></a>

## 2. RECRUIT

```bash
python3 scripts/spi-nor-erased-ranges.py \
    work/nor-inspection/uboot-partition.bin \
    --base-offset 0x210000 --erase-size 0x1000 --expected-size 0x5f0000
```

The size of the erase, the size of the erase, and the size of the erase are the default values for Jupiter2.
scripts open regular files only for read, specify size mismatch, non-alignment conditions, and fraudulent arguments.
Do not pass MTD device directly, and dump it first. Change all parameters when using it for other partition.

When saving the trail in JSON:

```bash
python3 scripts/spi-nor-erased-ranges.py \
    work/nor-inspection/uboot-partition.bin --json \
    > work/nor-inspection/uboot-erased-ranges.json
```

JSON defines size, SHA-256, analysis parameters, and erased continuous range and end range.
The end code is normal 0, I/O error 1, and the size of the wrong arguments.
Enter the local dump that is not changed during analysis.

<a id="3-出力の読み方"></a>

## 3. How to read output

- The range does not start and does not end.
- "Paper" is offset from dump head.
- "NOR whole" is a value added base offset to the in-vector offset.
- If the entire block is 0xff, it will be counted as deleted.
- Even if there is a 0xff area on the way, there is a possibility of padding etc. in the boot container.
- 0xff at the end does not confirm partition reuse until the search for the reservation and update application.
- The last non-0xff byte is not limited to the image's regular size/signed range.

<a id="4-今回ユーザーから提供された実測結果"></a>

## 4. Real-time results provided by the user

The SHA-256 and chip type numbers of dump are not included in this information.
This record is not the result of operation and re-sampling of the actual machine based on the user's con-sampling output.
This script is organized with arguments, hash, and input inspections for block scanning.
Do not claim that the original dump itself of the actual machine was reanalyzed with this script.

```text
dev:    size   erasesize  name
mtd0: 00800000 00001000 "d420c000.spi"
mtd1: 00020000 00001000 "bootinfo"
mtd2: 00080000 00001000 "fsbl"
mtd3: 00010000 00001000 "env"
mtd4: 00100000 00001000 "esos"
mtd5: 00060000 00001000 "opensbi"
mtd6: 005f0000 00001000 "uboot"

全バイト0xffの4 KiBブロック連続範囲:
区画内 [0x24e000, 0x5f0000)  NOR全体 [0x45e000, 0x800000)  3720 KiB

末尾の消去済み領域:
区画内 [0x24e000, 0x5f0000)  NOR全体 [0x45e000, 0x800000)  3720 KiB
```

mtd0 is the master of NOR whole, mtd1 to mtd6 is the child partition of the same medium.
Do not add master and child partition to the overall capacity.
8 MiB is covered in the current section and there is no unallocated area.

| RECRUIT | Result |
| --- | --- |
| MTD NOR Capacity | 0x800000 = 8 MiB |
| ROOM | 0x1000 = 4 KiB |
| uboot compartment | NOR [0x210000, 0x800000)、0x5f0000 bytes |
| Consecutive Erased End | NOR [0x45e000, 0x800000)、0x3a2000 = 3720 KiB |
| 末尾64 KiB candidate | NOR [0x7f0000, 0x800000]. This erased range is |

read and analyze. Write-enable/lock status, erase/program success,
No conflict with durability and update processing is unconfirmed.

<a id="5-ak領域を確定するまでの確認"></a>

## 5. Check the AK area until it is confirmed

1. Find the regular size, signature, backup image and fixed offset references of U-Boot image/FIT.
2. Check the primary/redundant placement of U-Boot environment variables.
3. Check the erase/write range of the update/recovery tool.
   uboot partition for all and all chip erasures.
4. bootloader, Linux cmdline/DT, flash layout manifest update,
   Make NOR [0x7f0000, 0x800000) an independent AK reservation area.
5. uboot image is revoked by build/update if it exceeds the new limit 0x5e0000 bytes.
6. Prepare migration procedure to prevent the use of new and old layout mixed or old recovery image.
7. Only after partition is confirmed, write, readback, and power off test with dedicated compartment.

offset is a candidate, and this step does not execute flash_erase, flashcp, and dd to write NOR.

<a id="6-scriptの確認範囲"></a>

## 6. Checking range of scripts

Saved artificial data, this boundary, all 0xff, no erased area,
Check the deleted range, size unmatched and unauthorised arguments in the middle.
This is a confirmation of offline analysis script, not the operation test of SBI/PMP/HUK/REAL NOR.
