**English** | [日本語](../ja/keystone-verification-methods.md)

<a id="qemu上のopensbikeystone-smの検証方法"></a>

# How to verify OpenSBI and Keystone SM on QEMU

`verifications` QEMU System Guest and ecall to Real OpenSBI Keystone SM
Only the integrated test. Extraction of previous C functions, simulated PMP/CSR/IPI/SBI,
The simulated test program and the past result file on the host have been deleted.

[Current build and execution steps and results](../../verifications/README.md)See

```bash
# ホスト：SDKを現在のソースから作る
bash scripts/build-install-keystone.sh --only sdk
make -C verifications guest
# 起動するImageと一致する完全なカーネル出力を使う
make -C verifications kernel-modules KERNEL_OUT="$PWD/.build-k3/linux"
```

```bash
# QEMUゲストのrootシェル
mount-hostshare
cd /mnt/host/verifications
bash run-all.sh
```

`run-all.sh` Error when running on a developer host.
Do not execute integrated tests just by starting the program in cross-build or QEMU user mode.
`make` The default behavior is the build of the guest binary, not the test execution.

<a id="実際の確認経路"></a>

## Real confirmation route

Normal system is Linux oriented → Keystone driver → ecall → OpenSBI → SM → Eyrie/enclave →
OCALL STOP→Resume→enclave→EXIT→DESTROY
2 In the MiB and 256 MiB free memory setting, check the data 8 round-trip and unjust return rejection.
The return value of DESTROY is also explicitly checked.

The abnormal system is actually ecalled from the validation dedicated kernel module, and layout of ATE fraud,
Check the DESTROY/RUN/RESUME’s invalid ID and undefined 2004 response.

PMP exam reads RAM direct map of physical EPM from guest Linux S-mode during OCALL.
Make sure that only EPM is rejected by positive contrast of reading UTM and normal RAM.
`--data-only` This direct reference test is only eliminated and actual SBI/SM execution is not omitted.

<a id="結果の扱い"></a>

## Handling results

Report the build success, module object generation, and real guest PASS.
Not confirmed the guest execution of the new test. The user confirmed with the traditional 2 MiB version edgecall
8Reciprocal PASS does not extend to new full test or 256 MiB version.

All hart, timer interrupt, conflict, and all abnormalities are not included in this test.
Checking the actual PMP, IPI, and memory placement are done separately by actual machine.
