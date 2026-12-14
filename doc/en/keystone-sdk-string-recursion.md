**English** | [日本語](../ja/keystone-sdk-string-recursion.md)

<a id="sbi-3001検証時のsdk-memset再帰化とスタック枯渇"></a>

# SBI 3001 Verification S: memset recursive and stack depletion

<a id="報告された停止"></a>

## Reported Stop

QEMU/Linux startup, 9p sharing, driver loading, in a random number matrix counter case
The package was successfully deployed and the EPM was secure. The following log was finished.

```text
EPM allocated: 4194304 bytes ... (buddy)
[runtime] page fault at 0x10438 on 0x3ffdfff0 (scause: 0xf)
FAIL RNG: SDK=0 exit=18446744073709551615 calls=0 failed=0
```

`scause=15` is a store page fault. S.A. = 0 indicates that the driver has successfully executed.
eapp is not successful. The exit value is 64-bit-1, and it corresponds to the end of the Eyrie exception.
callbacks = 0, so I stop before the first OCALL.

Eyrie Stack `0x3ffe0000` ～ `0x40000000` 128 KiB
Disability Address `0x3ffdfff0` is 16 bytes lower than the lower end, and is a suspicious condition that uses the stack.

<a id="実オブジェクトで確認した不具合"></a>

## Failure to check with real objects

`keystone/sdk/src/app/string.c` freestanding eapp memset
In the previous SDK eapp library compile settings, GCC optimization will make this implementation byte loop
I converted to a memset call. It will be recursive to the defined function itself.
We have confirmed the call of memset and strlen by disassembled the actual RSC-V object before the modification.

The memset of the validation eapp before the modification was, for example,:

```text
memset:
    addi sp,sp,-16
    sd   ra,8(sp)
    ...
    jal  memset
```

Verification eapp `storage` is 4098 bytes. The initialization loop is also optimized to convert to memset.
4098 is not a double of 8 so use the byte loop side of the SDK implementation and then enter self-recursion.
The store page fault is used by the store page fault by the save command that consumes the stack with each call and exceeds the bottom.
Since the first data acquisition and the common processing before OCALL, the same stop can be caused even if the random number backend is changed.

ELF is required to respond to the exact function of the reported PC itself, but
The report log stacks are overloaded, OCALL stops, and the self-recursions confirmed in the real SDK machine language are matched.

<a id="修正"></a>

## RECRUIT

Added the following to the eapp library of the SDK.

- `-ffreestanding -fno-builtin`: Avoid optimizations based on the usual host libc.
- GCC string.c `-fno-tree-loop-distribute-patterns`: byte loop
  Prohibition optimization to replace libc calls.
- `scripts/check-keystone-eapp-string.py`:S.c.o is a real archive when you build
  Inversely assemble and detect unintended call relocation to memset/memcpy/memmove/memcmp/strlen.

The configuration of the host SDK library is not changed.

<a id="確認と再試験"></a>

## Check and retest

A new machine word check failed in the actual object before the modification, and the strlen/memset call was found.
After the fix, the same check was successful and confirmed that there was no self-call in the memset linked to the validation eapp.
Rebuild of guest programs for SDK, Eyrie/examples and verifications is also successful.
This page is a binary generation confirmation when modifying. After that, the user will report all PASS of the existing verifications.
I received it. It is not treated as a result that covers all compiler versions and all abnormalities.
Current management status [KSB-001](keystone-bug-report.md) See

Runs directly under the host's repository.

```bash
git pull
make eyrie JOBS=4
make -C verifications/random guest
python3 verifications/random/run-qemu-matrix.py --case counter
```

Same as both make if you need to change the output destination of the SDK `KEYSTONE_BUILD_DIR=/absolute/path` ..
This fix is a problem with SDK linking to eapp, so it is possible to rebuild or rebuild OpenSBI/QEMU/Linux/driver.
No rootfs reinstallation is required. matrix uses regenerated random.ke on 9p.
When the counter case is successful `--case counter` remove all the methods.
