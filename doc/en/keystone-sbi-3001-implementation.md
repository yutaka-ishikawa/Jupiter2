**English** | [日本語](../ja/keystone-sbi-3001-implementation.md)

<a id="sbi-3001実装とqemu検証環境"></a>

# SBI 3001 implementation and QEMU verification environment

<a id="abiと経路"></a>

## ABI and Routes

Keystone Extension `0x08424b45`、FID `3001`.a0 is the positive Keystone status, and a1 is the 64-bit value.
Success is status=0, and value 0 is also successful.
Only 100014 (PROHIBITED) calls from the Linux host are allowed from Eyrie.
Use the return processing for existing Keystone without converting positive status to the common OpenSBI dispatcher.
3002(attestation) and 3003(sealing) are still unmounted.

'eapp getrandom' => 'eapp getrandom' => 'eapp getrandom' => 'eapp getrandom' => 'ecall' => 'OpenSBI adapter' => 'eapp getrandom' => 'eapp getrandom' => 'eapp getrandom' => 'eapp getrandom' => 'eapp getrandom' => '
sbi_sm_random → keystone_rng_read64 → backend`.

`keystone/sm/src/rng/rng.c` Include read64, and error processing.
`KEYSTONE_RNG_BACKEND=auto|zkr|jupiter2|counter` Specify the build time.
auto selects the Zkr→WTM DT node→counter order.
If initialization and reading fails, the error will be returned and the error will not be removed.
The error that was discovered by initialization is kept in operation. It is serialized by spinlock.
Initialization failure, the PMP function of enclave will not be disabled.

<a id="3方式"></a>

## 3 method

### Zkr

Reuse OpenSBI’s hart extension detection.seed CSR 0x015 `csr_swap` CSRRW
ES16 is collected 4 times and 64 bits. It is not used to read by CSRRS.
WAIT/BIST waits for up to 10000 trials, overtime 100101, DEAD 100102.
Returns 100100 without CSR. Use QEMU existing Zkr implementation.

### Jupiter2 WTM

SpacemiT official OP-TEE K3 implementation `k3_prng.c` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `k3_ccu.c` RECRUIT
The same CPU MMIO access method was implemented on the SM side. The method to call the OP-TEE itself or
Not a mailbox RPC with a secure processor.

Reference Commit: `spacemit-com/optee_os` K3 Series
`2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59`。
[Survey Record](jupiter2-security-engine-rng.md) Please refer to the following.

- WTM Map `0xf0703000/0x1000`, RNG is offset `0x800`。
- PMUMAIN `0xd4050000+0x1024` Enable bit5.
- PMUAP `0xd4282000+0x868` to vendor `0x1cff003f` set and readback.
- PRNG setting, enable, wait for ready, FIFO clear, acquire 32 bits DATA twice.
- Waiting is about 100ms with 10000 times or available timer. Overtime is 100101.

Valid `compatible="spacemit,k3-wtm-rng"` and requires a DT node with a known reg range.
QEMU `--rng jupiter2` add this node and MMIO/clock model.
This unique node is not included in the existing DT of the actual machine. To apply the actual machine, add DT
The clock and RNG ownership adjustment with Linux/OP-TEE is required.

QEMU model is a partial model of the register used for CPU access.
QEMU `qemu_guest_getrandom`.DMA or TE200 whole, PRNG inner seed/reseed will not be modeled.
`not-ready` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `zero` You can select the error and valid 0 value.
The reliability and encryption quality of the actual machine’s secure processor cannot be susceptible from the QEMU result.

<a id="counter他機種向け開発用"></a>

### Counter (for development for other models)

`platform_rng_read_counter` , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , `platform_rng_get_ops` is the weak port interface.
The standard implementation mixes the value, hart ID, and ssperence in the startup with the existing SHA3.
If you don't have Zicntr or timer_value provider, you can set it to 100100.
It is not an implementation that runs rdcycle/rdtime unconditionally.

This is not a cryptographic entropy source. This page does not add entropy.
Start log `quality=development` display. The future model will show the value of the opts or counter
Please replace and keep the status in the case of failure.

<a id="eyrieの累積変更"></a>

## Eyrie's cumulative change

- `sbi_random_checked` get both a0 and a1. Set the output to 0 when failed.
- RECRUIT `sbi_random()` Causes enclave to be halted and ransomized.
- `rt_util_getrandom` ... . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
  Direct writing to unaligned uintptr_t pointer has been discoated.
- getrandom checks the stags, length, address overflow, user/writable PTE.
- 100100→ENOS : 3(s), 100101→EAGAIN(-11), and other RNG abnormalities→EIO(-5).
  If you have already obtained the byte, the number of bytes will be returned. Copy failure is EFAULT(-14).
- `AT_RANDOM` Causes error to the previous 16-byte count check, and stops starting.
- page The key of swap and the account page initialization will be finished if the number of requested bytes is not obtained.

The indefinite wait for the difference between blocking/nonblocking of getrandom is not implemented.
Both return EAGAIN after a limited wait. The encryption is dependent on the quality of the selected backend.

<a id="ビルド起動実行"></a>

## Build, Start, Run

[VERIFICATION](../../verifications/random/README.md) The list of commands and 7 cases is shown.
`--rng` Select the firmware by method and set the CPU Zkr and WTM model at the same time.
`--bios` If you specify the file, it will be priority, so please be careful of the combination.
`--rng auto` use the standard firmware path. If you use auto, you can use the standard firmware
`bash scripts/build-install-k3.sh --only firmware --prefix "$PWD/install/keystone"`
Please build from this source. The standard firmware is not replaced by the method.`--rng` The existing startup that omitted is as usual.

<a id="今回の検証結果と限界"></a>

## This validation result and limit

- QEMU riscv64 system emulator, qemu-img: build success.
- Zkr/Jupiter2/counter: Compile link success with three SMs.
- SDK, Eyrie for ENV_SETUP, Eyrie for validation, and libc eapp for validation:
  Cross-build success. Also, the validation module with 3001 host check added
  Kernel objects are already compiled (not supported by Module. .ko link).
- Initialize the QEMU CPU and start OpenSBI/SM.

| Startup Settings | SM sintered | status |
| --- | --- | --- |
| Zkr | zkr | 0 |
| WTM | jupiter2 | 0 |
| counter | counter | 0 |
| Force Zkr | zkr | 100100 |
| Forced without WTM | jupiter2 | 100100 |
| WTM not-ready | jupiter2 | 100101 |
| WTM zero | jupiter2 | 0 |

The line corresponding to the actual startup log with the firmware/QEMU SHA256 in each case
[JSON](../../verifications/random/initialization-results.json) Saved.

This is a SM initialization confirmation using actual CSR/MMIO/timer.
not the result of issue. Linux Image/rootfs and supported drivers are not in this working environment, so
`run-qemu-matrix.py` Guest `run-guest.sh` Unconfirmed integration execution.
The success of the build and initialization are not treated as guest PASS.
Zkr WAIT/DEAD failure injection, WTM clock readback failure, account provider absence
The failure has not been reproduced in this QEMU matrix.
I have not confirmed the execution of the actual machine Jupiter2, random number quality, ownership and DMA isolation.
