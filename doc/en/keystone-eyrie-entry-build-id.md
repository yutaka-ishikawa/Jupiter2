**English** | [日本語](../ja/keystone-eyrie-entry-build-id.md)

<a id="keystone-eyrieの入口でgnu-build-idを実行して停止した問題"></a>

# Keystone Eyrie's Entrance to GNU build-id and Stopped Problems

<a id="結論"></a>

## RECRUIT

Keystone for K3 `run-keystone-hello` One reason why the ending was that the CPU was running as an instruction, the GNU build-id information was placed on the fixed startup address of Eyrie.

This problem is not the SM transplantation process of OpenSBI, but the keystone runtime startup code and link placement problem. The link side did not guarantee that the link side puts the startup code in its position while the startup side uses a fixed address.

Fixed commit[`345f9d2bd`](https://github.com/yutaka-ishikawa/public/commit/345f9d2bd). After updating to the modified example package, in the user environment `run-keystone-hello`...

<a id="元のkeystoneの問題だったのか"></a>

## What was the original Keystone problem?

Verified Upstream Keystone Commit `b8c2385355b2afb5b94a4e5dc503936f1502b972` Also, the same as before this revision `runtime/runtime.ld.S` Use the location and the fixed address `runtime/loader-binary/loader.S`...`runtime/sys/entry.S`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`_start`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`.text._start` not normal `.text`. . .

Therefore, dependence on the link placement of the original Keystone can be arranged as a problem that has been surfaced in this build environment. However, it does not mean that it will occur even in the upper-class build environment. The result will change depending on the GNU build-id generation setting and the linker placement rules.

The GDB memory content has been confirmed that the build-id information existed in the entrance of this product. On the other hand, it does not identify the version and configuration difference of the toolchain that caused it. Please note that this comparison will only determine the future version of the upstream and other releases.

<a id="症状"></a>

## SYMPTOM

Guest `run-keystone-hello` When running, the driver was loaded and stopped after the package was verified and expanded. In SM trace, each stage of TESATE was successfully completed and it was recorded until the RUN switched to enclave.

```text
[SM-TRACE] ... CREATE hash end rc=0
[SM-TRACE] ... sbi.return a=2001 b=0x0
[SM-TRACE] ... RUN switch begin
[SM-TRACE] ... RUN switch end
[SM-TRACE] ... sbi.switch-return a=2003 b=...
```

Linux reported RCU ll, but this warning was not the cause.

<a id="起動処理の構造"></a>

## Structure of startup process

Start is generally in the following order.

```text
Linux上のexample
  → Keystoneドライバ
  → SMによるenclaveの作成・実行
  → enclave内のloader
  → Eyrieランタイム
  → helloアプリケーション
```

The loader that runs from SM first and Eyrie that starts up before that is another stage. This error occurred when loader starts Eyrie with a virtual address.

`keystone/runtime/loader-binary/loader.S` read Eyrie ELF `load_runtime` After, do the following processing:

```asm
li t0, RUNTIME_VA_START
csrw stvec, t0
```

This environment `RUNTIME_VA_START`:`0xffffffffc0000000` loader is installed on the page table `satp` switch to the Eyrie startup code of this fixed address through subsequent exception transition.

This startup route is not a method to read the entry point of the ELF header and to tag it. It depends on the promise on the placement of "there is a startup code on the fixed address".

<a id="gdbで確認した証拠"></a>

## Proof Verified in GDB

When the server stops, the register of the Thread 7 (CPU#6) was the following state.

```text
pc      0x102025432
mepc    0xffffffffc0000000
mcause  0x2
mtval   0x4
satp    0x800000000010d206
mtvec   0x102000cb0
```

The meaning of each value is as follows:

| } else { | s |
| --- | --- |
| `mepc = 0xffffffffc0000000` | The address of the order that caused an exception. Matches the fixed entrance of Eyrie. |
| `mcause = 2` | Unauthorized order exceptions. |
| `mtval = 4` | The instruction bit obtained as an improper instruction. |
| `pc = 0x102025432` | The firmware side was executed at the time of stopping. ELF is required to identify the exact function. |

The following contents were read when I read the memory of the entrance.

```gdb
(gdb) x/8wx 0xffffffffc0000000
0xffffffffc0000000: 0x00000004 0x00000014 0x00000003 0x00554e47
```

This matches the header of GNU build-id note.

| ENGLISH | s |
| --- | --- |
| `0x00000004` | Name length: 4 bytes. |
| `0x00000014` | build-id body length: 20 bytes. |
| `0x00000003` | GNU build-id |
| `0x00554e47` | Little Endian `GNU\0`。 |

build-id is a information to identify the binary, not the code to execute. CPU interprets the beginning of the entrance as an instruction, and invalid compression instruction `0x0004` caused an error. The contents of the memory and `mcause`...`mtval` Identify what was running at the entrance.

GDB `x/10i $pc` If the firmware error fails, the firmware instruction cannot be determined to be unfair.

<a id="なぜリンク時に防げなかったのか"></a>

## Why did not I prevent the link?

The following description was found in the link script before the modification.

```ld
. = 0xffffffffc0000000;
PROVIDE(rt_base = .);
.text : {
  *(.text._start)
  *(.text.encl_trap_handler)
  *(.text)
}
```

There were two problems here.

1. `.text._start` but the actual `_start` Normal `.text` It was put on. The mechanism to fix the start code to the top in the dedicated section was not working.
2. `.note.gnu.build-id` The placement and extinguisher of this unspecified section is not specified. In this product, the build-id information is placed on the fixed startup address.

The address counter is set to a fixed value, and it is not possible to guarantee the final placement including the unspecified section. There was no link association to verify the location of the startup code.

<a id="rcu警告とタイマーの関係"></a>

## RCU Warning and Timer Relationship

The following sequence is organized by the observation.

```text
Eyrieの入口にGNU build-id情報がある
  → CPUが情報を命令として実行する
  → 不正命令例外が発生する
  → 正常な起動処理・Linuxへの復帰が進まない
  → 時間が経過し、別のCPU上のLinuxがRCU stallを検出する
```

RCU warning is the result of Linux detecting CPU progression stop. Even if you change the timer to alert or stop warning, there is no problem with the entrance.

However, until the detailed path of how the processing was repeated inside OpenSBI after an improper instruction exception, and why it was not returned correctly, this register and memory recording are not confirmed only. This is necessary to distinguish from the placement problem of the entrance that was confirmed.

<a id="修正内容"></a>

## Changes

<a id="起動コードを専用セクションへ移動"></a>

### Register the startup code in the dedicated section

`keystone/runtime/sys/entry.S`, ,`_start` Configure the executable section and publish it as a global symbol.

```asm
.section .text._start,"ax",@progbits
.global _start
_start:
```

Normal after startup code `.text` I was separated from trap processing.

<a id="起動アドレスをリンク時に保証"></a>

### Guaranteed when linking the startup address

`keystone/runtime/runtime.ld.S` Add the following specification:

```ld
ENTRY(_start)
```

```ld
.text : {
  KEEP(*(.text._start))
  /* 以下、既存のコードセクション */
}
```

```ld
/DISCARD/ : { *(.note.gnu.build-id) }
ASSERT(_start == rt_base, "Eyrie entry must equal RUNTIME_VA_START")
```

The following are the purposes:

| RECRUIT | RECRUIT |
| --- | --- |
| RECRUIT `.text._start` | Separate the startup code from other code and place it at the beginning. |
| `KEEP` | Keep the startup code even if the section is deleted. |
| `ENTRY(_start)` | The entrance on the ELF header is also expressed. |
| 'build-id note' | Prevents unnecessary additional information entering the entrance when running. |
| `ASSERT` | `_start` fails link if not matched with the fixed entrance. |

`ENTRY(_start)` Only, the loader problem using the fixed address is not solved. It is important to ensure the actual code placement and to inspect it when generating.

<a id="検証結果と限界"></a>

## Validation results and limitations

Check the following:

- We rebuild the SDK runtime package of hello and hello-native.
- explicitly enable build-id generation, and normal `.text` test, including `_start` is placed in the fixed entrance.
- ELF of both examples `_start`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`0xffffffffc0000000` matched to confirm that there is no GNU build-id note.
- Loader loads `PT_LOAD` I confirmed that the inlet byte of the area is not the build-id header.
- Existing raw loader inlet test, SM return processing test, timer policy test successfully.
- A successful consistency check for both examples packages.
- After updating, in the user environment `run-keystone-hello`. . . . . . . .

The placement test of the entrance is not an alternative to testing that runs the entire enclave within the guest. This execution confirmation is based on the user's operating report.

The test is in the following file:

- [`../scripts/tests/test-keystone-runtime-entry.py`](../../scripts/tests/test-keystone-runtime-entry.py)
- [`../scripts/tests/test-keystone-loader-entry.py`](../../scripts/tests/test-keystone-loader-entry.py)

CI also adds placement test of runtime entrance.

<a id="既存環境の更新手順"></a>

## Updates to existing environments

Quit the QEMU that is stopped, and then run it in the host repository.

```bash
git pull
bash scripts/build-install-keystone.sh --only sdk
bash scripts/run-k3.sh
```

Update both packages via shared directory on the booted guest side.

```bash
mount-hostshare
cp /mnt/host/.build-keystone/examples/hello/hello.ke \
   /usr/share/keystone/examples/hello.ke
cp /mnt/host/.build-keystone/examples/hello-native/hello-native.ke \
   /usr/share/keystone/examples/hello-native.ke
chmod +x /usr/share/keystone/examples/*.ke
run-keystone-hello
```

This fix is included in the example package. No need to rebuild OpenSBI, kernel, rootfs.`--build-dir` s `--hostfs` If you change the path to the original copy, it will be adjusted to the actual configuration.

If the makeself extension directory is left in the previous force stop, for example `run-keystone-hello --target /tmp/hello-entry-fixed` Specify unusable destinations like this.

<a id="以前に修正した問題との区別"></a>

## Distinguished with previously fixed issues

In this survey, I have also fixed another problem before this fix.

| COMMITTEE | RECRUIT |
| --- | --- |
| `75f5c0377` | SM trap return/return ABI/K3 timer policy, etc. |
| `f1c0678e5` | Stack initialization via GOT is not established with raw loader. |
| `345f9d2bd` | Eyrie entrance and GNU build-id placement problem in the body. |

The apparent can be a “stop after Run” symptoms, but the failure phase and cause are different. Please note that all the stops so far were caused by build-id only or there was no problem with the transplanted OpenSBI.
