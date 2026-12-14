**English** | [日本語](../ja/keystone-sbi-3001-three-backends.md)

<a id="sbi-3001の3方式設計とqemu統合試験"></a>

# QEMU Integrated Test with 3-Mold Design for SBI 3001

Design date:2026-11-08. Design for implementing the user-specified three-way method.
Added implementation for initial design. The final operation method and unvalid range are
[RECORD](keystone-sbi-3001-implementation.md) See
Priority to the conventional DRBG core.

<a id="1-採用する3方式"></a>

## 1. 3 ways to adopt

| backend | Supply and Generation Method | RECRUIT |
| --- | --- | --- |
| `zkr` | seed CSRRW | Zkr is preferred on the available models. |
| `jupiter2` | OP-TEE K3 WTM RNG Drivers, SM to MMIO | For Jupiter 2. The OP-TEE does not require the start of the whole. |
| `counter` | Mix the value and call sequence of OpenSBI timer and make a suspicious random number | For initial implementation and operation confirmation for other models. Not a cryptographic random number. |

The SBI 3001 call from the app Eyrie is common in all ways.
3, make it possible to return the success value as the initial implementation by specifying the user.
Logs and records `quality=development` supposes the hardware source of 12.
3, do not enable attestation/sealing etc. automatically for reasons.

<a id="2-共通の処理構造とabi"></a>

## 2. Common processing structure and ABI

```text
enclaveアプリ / getrandom / AT_RANDOM
  → Eyrie checked API
  → Keystone拡張 0x08424b45 / FID 3001
  → OpenSBI dispatcher
  → SMの共通rng_read64()
       ├─ zkr backend
       ├─ jupiter2 backend
       └─ counter backend / 他機種で差し替えるplatform hook
```

When succeeding `a0=0`、`a1=64 bit値`.When the error occurs, return the status to a0 and set a1 to 0.
0 and all bits do not interpret data values as errors.
Unsupported, wait for supply, and breakdown, and explicitly convert internal errors to positive status of existing Keystone.
No data width is changed by embedding random source and implementation method into a part of a1.

handler enclave context inspection is maintained and usually 3001 direct call from Linux is rejected.
Eyrie asm declas a0/a1 as the same ecall output, and then use a1 after checking a0.
The length, sags, part acquisition, and copy failure of getrandom, and AT_RANDOM failure are also processed.

<a id="sm内部インターフェイス案"></a>

### SM Internal Interface

```c
struct keystone_rng_ops {
    const char *name;
    const char *quality;
    int (*init)(void);
    int (*read64)(uint64_t *value);
};

int keystone_rng_init(void);
int keystone_rng_read64(uint64_t *value);
int platform_rng_read_counter(uint64_t *value);
const struct keystone_rng_ops *platform_rng_get_ops(void);
```

These APIs in M-mode do not add new SBI numbers.
`read64()` The internal status and SBI ABI status are converted in the common layer.
We will replace the platform with other models to the original TRNG/Managementfirmware.

<a id="3-選択方法"></a>

## 3. RECRUIT

Build Settings `KEYSTONE_RNG_BACKEND=auto|zkr|jupiter2|counter` .
`auto` is not a backend of the individual that is not a selection policy.

- `auto`: Prioritize the available Zkr. If not, select WTM RNG in Jupiter 2.
  Select the counter for the model that can not be used both and show that it is for development.
- If the next candidate is not installed or non-compliant with auto.
  timeout is treated as an error and does not hide it with a change to account.
- Specifying explicit: Initializes only the specified method. If it is not available, it will not switch to another method.
- No access to MMIO address of Jupiter 2 without model information.
- Select when starting, and don't change backend for reasons for temporary error running enclave.

Example:

```text
[SM/RNG] requested=counter selected=counter quality=development
[SM/RNG] source=opensbi-timer
```

Specify the required method and the actual selected method for the startup log.
QEMU test does not use only auto, but specify the 3 method explicitly and inspect it.

## 4. ① Zkr backend

OpenSBI `sbi_hart_has_extension(..., SBI_HART_EXT_ZKR)` CSR helper
s `csr_swap(CSR_SEED, 0)` Read the CSRRW and receive only ES16 members.
Groonga64 collects 16 bits of required number. WAIT/BIST has a maximum limit, DEAD has a failure status.
hart without Zkr does not access CSR.

QEMU's existing seed model is `qemu_guest_getrandom()` Reuse as it is connected to.
QEMU `zkr=true` specify the DT/detecting result.
The processing of the actual conditioning and acquisition data is subject to Zkr specifications and supply quality.
QEMU host crypto backend does not assume the nature of the actual aircraft as it is.

The initial version of the case where Zkr is different in the mixed hart, explicitly not responded with non-compliant hart.
We design the substitute acquisition and reseed delivery via another hart separately, and we will not execute the non-compliant CSR by mistake.

## 5. ② Jupiter 2 WTM RNG backend

Reference implementation is the Vendor OP-TEE `core/arch/riscv/plat-k3/k3_prng.c` Clock control.
Verified sources and addresses [Survey Record](jupiter2-security-engine-rng.md) fix to.

In the initial implementation, only 8 bytes reading method on CPU, and DMA is not used.
Transplant clock check, reset/initialization, ready wait, FIFO, 32 bit data readout, omission, timeout.
OP-TEE mutex and MMIO wrapper are replaced with OpenSBI/SM.
The same engine is independently managed with existing OP-TEE, and the ownership policy is also defined.

The data from the secure processor refers to the WTM-based RNG that is first checked.
ESOS on RT24, OP-TEE trusted- , TE200 cilitator on AP are not treated as the same.
The WTM driver selects the hardware PRNG seed/reseed and quality specifications at the actual stage.

<a id="qemuで同じsmドライバを実行する"></a>

### Run the same SM driver in QEMU

Add WTM RNG MMIO device model to QEMU.
The model processes real MMIO access instead of substitute the SM RNG function with another function.

| TEXT | Modeling |
| --- | --- |
| RNG window | `0xf0703000` from 4 KiB. RNG registers in it `+0x800`。 |
| RNG control | FIFO clear, RNG_EN, PRNG_VALID, 32 bit data read and update. |
| clock/reset | The bit and readback of PMUMAIN/PMUAP referenced by the driver. It does not ready without clock. |
| Data Source | QEMU `qemu_guest_getrandom()` / crypto backend。 |
| Abnormal state | You can choose the limit ready delay, the state of the ready, the failure of supply, etc. explicitly. |
| RECRUIT | Only the necessary functions for RNG acquisition. TE200 encryption, DMA, and SoC are not implemented. |

PMUMAIN `0xd4050000` PMUAP `0xd4282000`。
The touch register and mask are determined from the reference driver.
QEMU `jupiter2` Add a property to switch device-free to the machine.
Only when installed, create a dedicated node to the firmware DT, and SM determines the existence from the node and status.
The newcompatible string is defined at the time of design and does not claim to be an existing standard binding.
The actual machine adds the same information to DT that passes to OpenSBI, or specify it with the confirmed platform descriptor.
Please see the model name and do not access the MMIO of the model when the model is disabled or unknown.
QEMU is a successful operation check for SM/MMIO/error processing, not proof of actual machine random number quality or electrical characteristics.

<a id="6-③-他機種向けinterfacecounter-backend"></a>

## 6. 3 Interface+counter backend for other models

Other models `platform_rng_get_ops()` Make the replacement and prepare the counter as the initial implementation.
If you only replace counter acquisition `platform_rng_read_counter()` ..

<a id="初期の生成方法"></a>

### How to generate sampling

1. OpenSBI `sbi_timer_value()` get timestamp equivalent value.
2. The number of calls to be managed by the hart ID and lock or pic.
3. Existing SHA3 `backend tag || counter || hart ID || sequence` Mix and add 64 bit.
4. Supports continuous demands in the same tick. The matching of the output accident is not a failure.

SHA3 is not a mix of values, but it is not a matter of transforming the predictable counter into a real entropy.
This method is an explicit development generator, not as a common DRBG/safe entropy source.
Reuse existing SHA3 and not design a dedicated cicitologic random number algorithm.

<a id="risc-vなら必ず読めることは仮定しない"></a>

### I don't assume that "RSC-V always read"

`time/cycle` not to read unconditionally by all RSC-V configuration and execution privileges.
OpenSBI can use rdtime, if Zicntr is not, callback on timer device.
No routes `sbi_timer_value()` check if the device is available by initialization because it can return 0.
In unusable models, we can implement platform sampling or make sure it is not supported.
No judgement to cause an error to the counter value 0 itself is used.

In the initial version of QEMU using existing timer/CLINT, check this route and use it.
Transfer this RNG backend to another machine and transplanting of PMP/HSM etc. of Keystone SM whole
It is not completed. This time, I will make the difference of the number of parts.

<a id="7-3方式のqemu試験構成"></a>

## 7. 3 QEMU test configuration

All-in-one `jupiter2` Use machine, real Linux driver, OpenSBI, SM, and Eyrie.
To return 3, you don’t need to transfer the entire SM to another machine.

| Test | firmware backend specification | QEMU CPU | WTM model | Required Route |
| --- | --- | --- | --- | --- |
| ① | zkr | zkr=true | Default | Real seed CSR → Real SM → 3001 |
| ② | jupiter2 | zkr=false | GET IN | MMIO → IMPRESSION → 3001 |
| ③ | counter | zkr=false | Default | Real timer → Real SM → 3001 |

Specify the backend and match the value of the OpenSBI log with the host startup script.
I can not recognize the result of PASS by fallback to another method.
Emulation of hardware by QEMU virtual device and previously deleted
C function extraction and simulated SBI/PMP/CSR tests on hosts are distinguished. The latter is not reintroduction.

<a id="共通の検査項目"></a>

### Common inspection items

- GET A0/status and a1/data correctly from enclave.
- 0, 1, 7, 8, 9, 15, 16, 17, 32, 4096 bytes and non-aligned buffers of getrandom.
- Handles the canary, copy failure, success byte count, and sags before and after.
- Receive data with OCALL and check the same content after RESUME.
- Check ENV_SETUP AT_RANDOM, enclave exit value, and DESTROY.
- Run multiple times, multiple enclave, and multiple hart.
- SBI_PROHIBITED is usually called 3001 directly from Linux.

Changes in values are recorded as functional diagnostics and are not proven to be random number quality.
3, but not specify 0.

<a id="エラーと選択の試験"></a>

### Error and Selection Test

- zkr=false: Unsupported by zkr.
- No WTM in jupiter2 specification: Not supported by pre-detecting. No MMIO is unconditionally read.
- WTM is not ready: back with timeout. SM is not infinity.
- WTM fails to supply: Propagate errors to Eyrie.
- No counter route: Returns initialization error.
- Auto: Check the model selection and startup log of 1→2→3.

Zkr’s WAIT/DEAD sampling that existing QEMU does not reproduce is not added to the CPU model for reproduction
Unverified and recorded. The 2 abnormal state is reproduced with the WTM device model that adds.

<a id="8-ビルド実行用スクリプト"></a>

## 8. Build/executable scripts

The following commands are implemented:

```bash
# 開発用ホスト：3方式のQEMU/firmwareと試験パッケージを準備
bash scripts/build-verification-rng.sh --backend all

# 開発用ホスト：方式ごとに別のQEMUゲストを起動して実行
python3 verifications/random/run-qemu-matrix.py
```

3D method does not open the same rootfs simultaneously.
qcow2 overlay is created on the common base, and the result is aggregated after the QEMU process has been finished.
The guest app is shared with virtio-9p.
QEMU/firmware hash, select backend, QEMU arguments, kernel release,
Save guest test log and exit code.

Output:`.build-keystone/rng/{zkr,jupiter2,counter}`。
The firmware output, manifest, and build cache are divided by backend.
QEMU and Vermware by Type `install/keystone` Add/update rootfs.

<a id="9-変更予定ファイルと実装順序"></a>

## 9. Changed file and implementation order

1. `keystone/sm/src/rng/`: Common API, Zkr, account, backend option.
2. `platform/spacemit_k3/`:WTM RNG and clock processing, can be used by model.
3. `sm-sbi.c` / `sm-sbi-opensbi.c`:Connect to existing 3001.
4. `runtime/call/` / `runtime/util/` / `sys/env.c` etc.: checked API and failure Propagation.
5. `qemu/hw/misc/` etc.: WTM model, clock/reset part, connection to Jupiter2.
6. `scripts/`:Report the backend specification to SM compiler, firmware link, and manifest.
7. `verifications/random/`: Real enclave test and 3 startup matrix.

Runs in sequence of Zkr, counter, and WTM, and runs the last three startups continuously.
The common DRBG and boot seed methods are removed from the required requirements of this 3 method and remain as future candidates.
3001/getrandom/AT_RANDOM/OCALL/DESTROY
The result is saved by backend.

<a id="実装状況"></a>

## RECRUIT

Added implementation based on the design of the production and QEMU verification environment.
The current specifications, procedures, and scope of implementation/unimplementation are
[RECORD](keystone-sbi-3001-implementation.md) See
