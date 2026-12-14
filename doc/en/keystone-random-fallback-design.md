**English** | [日本語](../ja/keystone-random-fallback-design.md)

<a id="sbi-3001zkr非対応機の乱数供給案"></a>

# SBI 3001: Zkr Non-Responsible Machine Random Number Supply

Created: 2026-11-08. It is not the design, and it means that the following providers and DRBG have been implemented.

<a id="後続の採用設計"></a>

## After-sales service

User-specified [3Mold design](keystone-sbi-3001-three-backends.md) . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
3: Use counter to explicitly implement the development generator.
DRBG/boot seed is a future candidate, not the implementation requirements.
"Erase without source" in this book refers to the policy of cicitologic random numbers, if no 3 is selected
3The function test is not prohibited.

<a id="先行提案"></a>

## Preliminary Proposal

SBI 3001 ABI is common for all models and only the source of random numbers is switched by platform provider.
Prioritize when Zkr is available, and use TRNG or reliable firmware services for non-responsive machines.
DRBG routes are available for models with reliable startup seed, even if there is no supply available continuously.

Separate the source and the generator.

```text
Zkr / MMIO TRNG / 信頼できるfirmware乱数サービス / SM専用boot seed
  → 機種別entropy provider
  → SM内の共通DRBG（暗号学的な疑似乱数生成器）
  → SBI 3001：a0=status、a1=乱数値
  → Eyrie → getrandom / AT_RANDOM
```

This common DRBG configuration is the final form recommendation.
The QEMU transplant plan, “4 times ES16 and 64 bit values” is the
QEMU's existing crypto backend can be left as the minimum route, but
In the phase of common with the actual machine, organize the entropy/generator separation above.
The conditions required for raw entropy output is subject to the source specification.

<a id="供給元の優先順位"></a>

## Supplier Priority

| RECRUIT | RECRUIT | Application | Additional work |
| --- | --- | --- | --- |
| 1 | Zkr / seed CSR | Not only detection but also real-time data can be obtained. | CSRRW, OPST, and limited standby. |
| 2 | MMIO TRNG / Security Engine | Available from M-mode, there are specifications for quality, initialization, and error handling. | Connect to a small SM/OpenSBI provider to ensure the existing implementation of the bender. |
| 3 | Reliable management firmware random number service | The existing OpenSBI/RPMI/administrator side can be specified in random numbers. | Use existing transport. Check the existence of the service and the handling of shared buffer. |
| 4 | Reliable bootloader SM-only seed | There is a sufficient entropy, which is not released to Linux. | Initialize DRBG when SM initialization. Erase original seed. |
| } else { | No supplier listed above | Initialization of cryptographic random numbers is not possible. | Unsupported/Unsupported |

The order of 2 and 3 is to replace the route already running on the model with priority.
If you have any service available to your existing firmware, you don’t need to have a new MMIO driver.
The new entropy source is only used to combine OpenSBI's timer/IPI/hash.

<a id="a-trng--security-engineを使う案"></a>

## A. Using TRNG/Security Engine

Jupiter 2 confirmed the K3 exclusive WTM RNG driver of the Vendor OP-TEE.
[Specific implementation and application](jupiter2-security-engine-rng.md)First candidate.
Find the TRNG/RNG implementation, MMIO address, clock/reset, and ready/error processing of the bender.
If you have an existing driver on Linux, you can use register processing.
M-mode does not directly call the Linux getrandom function or Linux device driver.

Check whether the hardware is conditioned or raw entropy, and pass DRBG to initialization and reseed.
If you are a device that shares with Linux, you will be responsible for the simultaneous access, reset, and initialization.
Separately manage the source failure and whether the already initialized DRBG can be generated in the provisions.

<a id="b-既存管理firmwareサービスを使う案"></a>

## B. Using existing systems for firmware services

If you have an existing random number service called from M-mode, reuse the ABI and transport.
The name of RPMI etc. does not judge that there is a random number service.
We have not confirmed the random number service available to Jupiter 2 at this time.

Get TRNG and cryptographic aberration managed by the service and enter DRBG in SM.
Who can change and reference the success/fee wait/failure of response, request size, timeout, and shared buffer
Check. Don't put SM secret state on Linux shared buffer.

<a id="c-起動時seeddrbgを使う案"></a>

## C. Using seed+DRBG when starting

This model can measure entropy with sufficient reliable pre-stage firmware without continuous TRNG access.
The source of seed can be used in the previous stage, such as TRNG, TPM, and Secure.

1. Receive a fresh seed for SM before entering Linux.
2. Initialize existing DRBG implementation by incorporating into the SM protection area.
3. Erase the seed body and copy that remains in the delivery buffer or DT.
4. Output from DRBG to 3001.
5. Reseed when the number of times and the amount of the specified amount is reached. If the source is not reseed, the error will be made.

Since seed and nonce are recycled by each startup, the output can be repeated.
Fixed seed, time and hart ID only, not all models common seed.
Determine the conditions to reuse the same DRBG state as it is when restore checkpoint and snapshot.

Fixed some K3 DTS in this repository `rng-seed` Include
We do not use this for SM seed.
The actual bootloader is different from the existence of fresh seed.
seed and SM-only seed are separated.

<a id="drbgの実装方針"></a>

## DRBG implementation policy

- Select the implementation of existing HMAC_DRBG/SHA-256 etc. without making a new encryption method.
  For example, Mbed TLS is a candidate, but it is determined by checking the static memory configuration, dependencies, and licenses in M-mode.
- Since the generic DRBG API is not found in the current repository OpenSBI/SM,
  This route has additional work such as importing and connecting existing libraries.
- Note that there is an existing SHA3/SMF and DRBG is already implemented.
- The required entropy amount, nonce, personalization, and reseed intervals are subject to the specifications of the implementation.
  I don't decide that there is 256 bit entropy just by getting 32 bytes.
- First, use the hart with the SM-in-smart shared state and short lock.
  I have to wait for entropy and DRBG status update, and I don't wait for it.
- If the presence or absence of Zkr differs in X100/A100 etc., the company does not execute seed CSR with non-compliant hart.
  Select the corresponding hart/share TRNG to reseed, and make the generated DRBG available from all target hart.

<a id="linuxの乱数を利用する案の位置づけ"></a>

## Positioning the plan to use Linux random numbers

Getrandom and virtio-rng from Linux are available in the system that trusts Linux.
However, if you need a random number that is isota from Linux in Keystone, only the value given by Linux is
No guarantee that you will be a random number from Linux.

so it doesn’t mean that it’s a normal profile auto fallback.
If you are using a dedicated development profile that trusts the OS, you can use the route of seed and OCALL
The log and test results are also recorded as OS.
Do not directly call Linux functions from 3001 processing of M-mode.

<a id="供給元の選択と故障時の動作"></a>

## Selection of source and operation during failure

Check the candidate’s ability and state at startup and disable the selected provider.
Make sure that you have initial seed without completing the selection with the "Zkr command"

Zkr DEAD is not used to switch to timer or fixed value.
If another set reliable source is normal, switch the reseed destination and fails with the reseed limit.
Before DRBG initialization, 3001 is not successful. It also distinguishes the temporary wait and permanent failure when reseed.

Eyrie must check the status of a0 and then sag to getrandom/AT_RANDOM.
The SBI 3001 ABI and the app call will not change even if the source changes.

<a id="段階的な実装案"></a>

## Step-by-step implementation

1. QEMU's Zkr path and Eyrie's checked API are completed first.
2. We investigate TRNG/Managementfirmware service for actual machine and connect with existing functions.
3. Adds the common DRBG and boot seed, and corresponds to the same API for models without Zkr.
4. Zkr is available, Zkr is not available + separate source, and all source is not supplied.

If you want to verify the alternative route by specifying Zkr in QEMU, you can use the RNG device or
Use the actual boot seed pass route. Do not return to the simulated SBI/CSR test.

Jupiter 2 confirmed the existence of A WTM RNG driver.
'B' is not available, but C's fresh seed is still unconfirmed.
We do not handle unconfirmed TRNG/RPMI services for reasons that Zkr is not found.
