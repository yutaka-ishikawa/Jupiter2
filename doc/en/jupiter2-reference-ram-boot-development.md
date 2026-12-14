**English** | [日本語](../ja/jupiter2-reference-ram-boot-development.md)

<a id="jupiter2-esosを含む参照実装によるram起動の開発"></a>

# Jupiter2: Development of RAM startup by reference implementation including ESOS

<a id="1-目的と現在の判定"></a>

## 1. Objectives and Current Judgment

RAM startup that can enumerate UFS with the seller OpenSBI first, and then replace OpenSBI only to Keystone version.[ganboing/K3-Docs](https://github.com/ganboing/K3-Docs/blob/master/hacking/README.md)This is a third party K3 development record, not the procedure that Mirk-V has guaranteed in Jupiter2.

In the early investigation, the development version OpenSBI, the integration FIT using the Seller OpenSBI, and the seller FSBL+ original u-boot.itb reported a failure to obtain UFS descriptor.`Error in status:00000004` is equivalent to UIC_ERROR of reference driver.`err = -110` is timeout. Keystone-specific failure, PMP setting, and UFS media failure can not be determined. After that, add fixed reference FSBL/U-Boot to ELF starter and RPI DT consistency correction, and successfully launch UFS enumeration and Linux. Operations are[RAM Startup Guide](jupiter2-ram-boot-guide.md). Each change alone has not been separating validation.[KSB-063](keystone-bug-report.md#ksb-063-ram起動後のu-bootでufs通信が失敗). .

<a id="2-参照ドキュメントの解析"></a>

## 2. Analysis of reference documents

The reference procedure is not only to combine ESOS, but also to create FSBL and S-mode U-Boot from the modified version U-Boot and start FIT including OpenSBI and ESOS with its FSBL.

| RECRUIT | Contents confirmed by reference implementation | RECRUIT |
| --- | --- | --- |
| saury | ganboing/u-boot-k3、k3-ganboing | `4c294a06c14e46e9c9cc934373c3e63919703017` Fixed to |
| OpenSBI | ITS images/opensbi, each configuration loadables to opensbi,uboot | Determine the match of embedded BIN by generating the same arrangement rules |
| ESOS | Add image and loadables in combine-esos.sh | Add all loadables of explicit conf_dual to keep the order and name |
| FSBL | LZO deployment, rcpu0-fw/rcpu1-fw remoteproc loading start | FSBL created from the same source is always distributed |
| RCPU Shared Data | Load rcpu-data-null and write EEPROM product_name | Maintains the hug and original image names |
| USB startup | BOOT_DEVICE_BOARD omits additional env reads and stops automatic fastboot call | Don't confuse with the original sales source version of the cospere wait |
| Save Unlimited Information | 'TRAINING_SAVE_RESTORE' | Check the void on the final .config |
| Start environment | bootcmd default to start EFI from UFS | In the test empty bootcmd and stop at UART prompt |

Reference Commit:[OpenSBI Included7032dfe](https://github.com/ganboing/u-boot-k3/commit/7032dfed946333159f6bd570187b3ee8efbe68d2)、[BOARD env read suppression 52086a9](https://github.com/ganboing/u-boot-k3/commit/52086a93c90e2719e0ecd00d3d6e4754463eccf4)、[2cc4bc3](https://github.com/ganboing/u-boot-k3/commit/2cc4bc3f4989dacac1d75cdf10c787d01c67227e)、[EFI Environment 329f4fb](https://github.com/ganboing/u-boot-k3/commit/329f4fbeb38761e7c1f0730ceb1c69ce5ea8081a).There is no evidence that the EFI environment change returns this UIC_ERROR.

ESOS is included in existing packager. FSBL is another confirmation that the FSBL has loaded ELF to remoteproc and actually started. See combine-esos.sh to find configurations in the same description match,`ESOS Dual Core Configuration` conf_dual of description does not match k3-pico-itx. It does not use it as it is because the copied images may end with the target being started.

The actual examples of reference articles are COM260 series, and the current user's FSBL/U-Boot(2026-04-30) are different versions. Pico DT, SPL setting, JTAG setting, ESOS and OpenSBI RPI ABI review before the actual machine is launched. Using the fixed source Pico DT, but this does not guarantee compatibility with Jupiter2.`arch/riscv/dts/k3_spl.dts`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`spacemit,enable-debug-jtag` check the table. Do not rewrite the value to match the capacity display of the other board.

<a id="3-実装する開発手順"></a>

## 3. Development Procedures to Implement

1. GET A fixed commit to a new working directory. The existing original/ and the new feature are not changed.
2. Copy the seller OpenSBI BIN to the location referenced by the fixed source ITS. First, verify it with the original version.
3. ELF entry is reflected in each fw_boot_entry of SPL DT by deploying and inspecting both core ELFs. Select one valid RPMI server for Pico ESL DT and reflect the shared queue, slot, and doorbell contracts to OpenSBI/U-Boot DT for Pico. The same applies to the test configuration (bootcmd empty, bootdelay=-1, static information storage and FSBL update disabled, and the persistent env stopping the read-boot-delay.).
4. Build FSBL and U-Boot in the same working tree. This process does not use O= separating build because the bender config.mk directly references srctree.
5. Check the contents of the final .config, FSBL size and AIHD header, conf_11, and embedded OpenSBI. Both the compile SPL DT and ELF are matched, and the DTB is also included in FSBL. The final U-Boot FIT selection DT RPI transport checks that the ESOS matches the ESOS side, and adds the ESOS explicitly to generate FIT.
6. After passing the host inspection,[Test Procedure](jupiter2-reference-ram-boot-tests.md)check UFS enumeration. Don't start Linux or Keystone before success.
7. Once the original version is successful, rebuild the same source, ESOS, and setting only OpenSBI to Keystone and compare the input manifest.

Scripts build and pack on PC. They do not execute fastboot, write NOR, or change the actual machine settings. They are for non-secure-boot evaluation using the development key in the public source, and are not for products that trust the key.

<a id="4-開発pcの準備と実行"></a>

## 4. Preparation and execution of development PC

Run on the root of the public repository of Linux development PC. Host dependencies of Ubuntu/De

```bash
sudo apt-get update
sudo apt-get install git build-essential python3 python3-dev python3-setuptools \
  bison flex swig libssl-dev libgnutls28-dev libncurses-dev \
  device-tree-compiler u-boot-tools lzop openssl bc
```

SpacemiT introduces the K3-based RISC-V GCC toolchain and adds the bin to PATH.`CROSS_COMPILE` is the actual prefix installed. The following is an example of a toolchain named riscv64-unknown-n-gnu. The cross-compiler is not included only by installing a host-dependent package.

```bash
export CROSS_COMPILE=riscv64-unknown-linux-gnu-
"${CROSS_COMPILE}gcc" --version
"${CROSS_COMPILE}ld" --version

# 今回のSPLで報告されたUSB転送上限。NOR区画容量ではない。
SPL_DOWNLOAD_BYTES=0x20000000
# 下記は1MiB以内と確認できた場合の指定。BINサイズから推測しない。
# 確認方法は既存RAM起動手順の第7.2節。
VENDOR_SBI_RESERVE_BYTES=0x00100000

python3 scripts/build-jupiter2-reference-ram-boot.py \
  --opensbi-bin hardware/jupiter2/vendor/fw_dynamic.bin \
  --esos-itb hardware/jupiter2/vendor/esos.itb \
  --esos-configuration conf_dual \
  --variant vendor \
  --opensbi-reserve-bytes "$VENDOR_SBI_RESERVE_BYTES" \
  --max-download-bytes "$SPL_DOWNLOAD_BYTES" \
  --cross-compile "$CROSS_COMPILE" \
  --output work/jupiter2-ram-boot/reference-vendor
```

Get and build fixed sources in this run and succeed `reference-vendor/release/images/FSBL.bin`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`ram-boot-vendor.itb` Make `source/` to source and build output,`records/` to enable build log, setting, differential, input,`release/records/` Include a FIT configuration and payload inspection record. Leave a log and work tree when failing. Specify a new directory each time.

To review only the source and changes first, use the same argument `--prepare-only` add another output. In this case, you don't create an image. The local git repository of the acquired fixed commit is `--source-repository /path/to/u-boot-k3` But you can specify it. The commit to checkout is not changed.

Keystone `--variant keystone` Contact Us `fw_dynamic.bin` Change to the confirmed SM version when running, new output. After passing the original version, execute.

<a id="5-検証の範囲"></a>

## 5. Validation Range

In the first actual machine trial, the FIT transfer board selection was passed, but RCPU core 1 start confirmation
failed and log before OpenSBI was displayed. The diagnostic patch was embedded into the builder,
Added a candidate to stop by returning the failure clearly. It is not corrected due to root cause.
Result and rebuild/transfer example[Section 8 of the Test Procedure](jupiter2-reference-ram-boot-tests.md#8-参照fsblでの停止と診断版の再試験ksb-065)See.

ELF provided by the radar, refer to the entry=0x100804000 of core 1 with 0x100800000
I confirmed that it was unmatched (KSB-067). The builder changed to reflect the starter from the ELF.
Save the inspected SPL DTB to records/spl.dtb with ELF, LOAD, and the original DT value to records/rcpu-elf.json.
Host validation and real-world retest of candidates[Section 10](jupiter2-reference-ram-boot-tests.md#10-実elfで確定した起動先不一致と修正後の試験ksb-067)See.

In actual aircraft, I passed to both core startup response. It was a real FIT that examined the subsequent OpenSBI output,
The ESOS core 0 queue=0x100e00000 and the AP side DT RPMI queue=0x100e00000 were incorrect (KSB-0).
To align the reference source and the source ESOS version and configuration, read the latter from the actual input and reflect it to the Pico DT.
Sharing contracts and ESOS DT samplings/rpmi-contract.jsonSave the tested AP DT to record/opensbi-uboot.dtb.
OpenSBI launch after modification is confirmed by real-machine retest. Analysis and confirmation commands are[Section 12](jupiter2-reference-ram-boot-tests.md#12-実fitで確認したrpmi共有領域の不一致ksb-069)See.

The host-generated and debug collation does not guarantee the success of FSBL’s initialization, ESOS execution, RPMI’s ABI, and UFS communications. The actual device is determined and logging and returning when failure is not included in the separate paper.

<a id="6-linux起動成功後の整理"></a>

## 6. Linux startup success

2026-11-21 reported success of Linux startup from the user. The actual output of uname is not collected.
Add scripts/run-jupiter2-ram-boot.py to recreate the procedure and bundle it with build output Groonga/tools/.
fsbl/fit is a command generation for UART, and is divided into tests only.
The USB execution of the new auxiliary script is still unconfirmed. Use the same stage/co-e as the conventional manual success path.

The host test was transferred to scripts/tests/jupiter2-ram-boot/ and the purpose and object were not included at the beginning of each file.
After moving[README in the test directory](../../scripts/tests/jupiter2-ram-boot/README.md)Use the summary execution.
Operation and the composition of the product[RAM Startup Guide](jupiter2-ram-boot-guide.md)See.
