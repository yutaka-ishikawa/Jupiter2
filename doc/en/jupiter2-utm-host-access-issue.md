**English** | [日本語](../ja/jupiter2-utm-host-access-issue.md)

<a id="jupiter2ocall復帰後のutm読み取りでhelloが停止する問題ksb-073"></a>

# Jupiter2: A problem that hello stops when UTM reads after OCALL return (KSB-Series 3)

Updated: November 21, 2026. Corresponsible[Bulletin](keystone-bug-report.md#ksb-073-全16-cpu起動後hello二種のhost-runnerがload-access-faultで停止)。

<a id="1-実機で確認した症状"></a>

## 1. Symptoms confirmed by actual machine

Linux starts 16 CPUs in dmesg provided by users after PMP mixed.
On the other hand, hello.ke and hello-native.ke both stopped with SIGSEGV on the host side.
The exit code of hello-native is 139. Both exceptions are cause=5 (load access fault).
There is a record that assigned EPM 4 MiB to physical 0x11c000000, but do not decisive the failure VA as EPM VA.
The following ELF collation found that the failure was read by OCL header on UTM.

<a id="2-配布packageと障害命令の照合"></a>

## 2. Determination of distribution package and fault instruction

The user provided two packages that were installed on the board.
I checked the payload length and the MD5 of the header without self-expanding shell, read gzip/tar, and statically analyzed static ELF.
The RSC-V sampling and Enclave provided are not running on the development host.

| Input | bytes | SHA-256 |
| --- | ---: | --- |
| hello.ke | 503855 | bfb080bbcb7494fffe58af8ae3f5d8671075fb4c3592d186aab02641f5cd752f |
| hello-native.ke | 212331 | 4f63436b50febe468f10f0f789d81f53612c0e8c9dc3b9b6b46cf548f7628879 |
| hello-runner | 303648 | 9a5b566a219cde8654990a3dbb72626b66e39af4594a69369b014df8ae21f8cd |
| hello-native-runner | 303424 | 715cb1b1a3ed143d0e55b641b9e3e7185214d83ceee8a1a5be70f45e62233210 |

| RECRUIT | ELF Internal Disability Position | } else { | RECRUIT | RA ELF |
| --- | ---: | --- | --- | ---: |
| hello-runner | 0x529c | dispatch(void*)+8 | ld a4,0(a0)（0x6118） | 0x6092 |
| hello-native-runner | 0x5244 | dispatch(void*)+8 | ld a4,0(a0)（0x6118） | 0x603c |

Both RAs match the OCALL callback call value in Keystone::Enclave::run().
`Enclave::run()` is EdgeCallHost `oFuncDispatch(getSharedBuffer())` . . .
`samples/common/runner.hpp` The dispatch() reads the call_id that first treats the buffer as a edge_call.
The actual machine exception a0 and badaddr are matched and this first reading is failed.
''' is a proof that '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '
It does not mean the success of the complete race or isolation of Enclave.

<a id="3-ソース上の原因"></a>

## 3. Source Causes

In the KSB-062 fix for K3, UTM was assigned to another entry with the PMP rule for the OS.
This UTM entry is placed before the OS's wide area permission entry.

, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`keystone/sm/src/enclave.c` revoke_region() set PMP_NO_PERM to all region except B
UTM is also treated, so the UTM is still valid after the host is returned.
Even if you return the wide area permission of the OS later, the UTM prohibition rules that match the PMP will be precedented and the host will not read the shared buffer.

| RECRUIT | Enclave running | Return to host before modification | Host return after modification |
| --- | --- | --- | --- |
| EPM | Enclave Permission | Access prohibited | Access is prohibited |
| UTM | Enclave Permission | Access by independent rules is prohibited | OFF independent rules and reach the OS permission rules |
| OS | Access prohibited | Return to permission | Return to permission |

This unmatched process is in combination of the K3 transplantation and the existing restoration process.
Keystone general failure is not attributed to the problem.
PMP CSR dump and failure VA PTE are not collected on actual aircraft, but the failure position and the source rules identified by the same ELF are matched.
The corrected version does not handle the machine until the actual end of the machine is confirmed.

<a id="4-修正内容"></a>

## 4. Changes

Fix Commit:[76fd41362565](https://github.com/yutaka-ishikawa/public/commit/76fd41362565e0f53f7216a42fa95ac41df1271e)。

K3 configuration REGION_UTM is used to revoke_region() to existing k3_pmp_apply_verified(),
Unset the UTM entry in the local area.
This also takes an additional range inspection for real CSR readback and 32 implementations.
If the readback fails, stop the host without returning to the same as the conventional caller.

This common helper is used for both regular host return and rollback when the Enclave fails to switch.
EPM NO_PERM, OS Switch, root domain protection lock, UTM assignment ownership are not changed.
This is not a change to remove the entire PMP, which returns the shared access of UTM.
UTM processing of general purpose configuration and existing B-ring processing are not changed.

Only SM is supported. There is no need to make two types of Linux, driver, SDK, and hello.

<a id="5-ビルドと実機での再試験"></a>

## 5. Build and retest on real machines

Run the public repository of the development PC to the latest and then run it in the same build condition.
CR COMPILE has prefix used for previous reference FSBL/U-Boot build.

```bash
make firmware JOBS=20

python3 scripts/build-jupiter2-reference-ram-boot.py \
  --opensbi-bin .build-k3/firmware/build-opensbi-k3-keystone/platform/generic/firmware/fw_dynamic.bin \
  --esos-itb hardware/jupiter2/vendor/esos.itb \
  --esos-configuration conf_dual \
  --variant keystone \
  --opensbi-reserve-bytes 0x00100000 \
  --max-download-bytes 0x20000000 \
  --cross-compile "$CROSS_COMPILE" \
  --output work/jupiter2-ram-boot/reference-keystone-utm-host-fix
```

Specify the uncreated directory.
FSBL and FIT are used in pairs of generated ref/images.[RAM Startup Guide](jupiter2-ram-boot-guide.md)Start by the procedure.
No. No.
Linux[Keystone App Testing Procedure](jupiter2-keystone-app-test.md#6-ドライバーとhello二種を試験する実機linux)Follow us
Check that online is 0-15 and execute it.

```bash
sudo /opt/keystone/6.18.3/hello.ke
echo "hello終了コード=$?"
sudo dmesg | tail -n 100
```

hello is successfully finished and if there is no error in exit code 0, go to next.

```bash
sudo /opt/keystone/6.18.3/hello-native.ke
echo "hello-native終了コード=$?"
sudo dmesg | tail -n 100
```

Check the expected output and exit code 0 for both apps, the host read success to UTM, and the absence of SM/Linux exceptions.
If the uterus fails, it will not be repeated and will save UART and dmesg at that time.
The modified version of firmware hash is recorded and the old version of package hash is not confusing with this.

<a id="6-実qemuでのsample回帰試験結果"></a>

## 6. Sample recursive test results in QEMU

<a id="入力をそろえた比較"></a>

### Comparison with input

Build a real Keystone driver corresponding to Linux 6.18.3-ksb073-qemu for testing,
I run the same pod, SDK, Eyrie, and eapp that I extracted from the package provided by the user.
Not a test that extracted the Mock of SBI/PMP/CSR or the main function.
I checked the launch of the previous small S-mode guest and confirmed the actual sample OCALL, RESUME, ending, and DESTROY.

Use the same QEMU, kernel, driver, initramfs, and sample in both trials.
SM compared to the modified K3 UTM recovery process.
crypto provider is unavailable, Sstc is on, 16 CPUs online.
CPU is a logical CPU number of Linux, and it does not mean that the CPU implementation of the actual X100/A100 is reproduced.

| SM | PMP Configuration | RECRUIT | Result |
| --- | --- | --- | --- |
| Before | All Hart 16 pieces, 16 bytes | hello, CPU3 fixed | : '0x529c', 'cause=5', '139', ''', '', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ', ''', ''', ', '''''', ''''''''''''''''''''''''''''''''''''''''''''''''''''', '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''', ''''''''''''''''''''''''''''''''''''''''''''', ''''''''''''''''''''''''''''''''''''''''' |
| Before | 16 pieces/32 pieces/4 pieces of grain size KiB | hello, CPU3 fixed | Reprogram the same position, exception, and end 139. Stop the rest |
| After modification | All Hart 16 pieces, 16 bytes | hello/native 1 time each with CPU radar | 4 times all output, exit 0, DESTROY |
| After modification | 16 pieces/32 pieces/4 pieces of grain size KiB | hello/native 1 time each with CPU radar | 4 times all output, exit 0, DESTROY |

**All 8 times after the modification were successfully completed. The reproduction of the expected failure before the modification was completed in two configurations.**
The path=true of the reference case of the result.json is the meaning of "reprove the end 139 correctly".
does not mean the normal end of sample.

Example of output after modification:

```text
KSB073-SAMPLES: RUN hello cpu=3
hello, world!
PASS SAMPLE hello: enclave exit=0 DESTROY
KSB073-SAMPLES: EXIT hello cpu=3 0
KSB073-SAMPLES: RUN hello-native cpu=3
Hello World
PASS SAMPLE hello-native: enclave exit=0 DESTROY
KSB073-SAMPLES: EXIT hello-native cpu=3 0
...
KSB073-SAMPLES: PASS ALL
```

<a id="なぜ以前のqemu試験では発覚しなかったか"></a>

### Why did not you come up with previous QEMU tests?

[samples/results.md](../../samples/results.md)There is a record of PASS of sample group on November 9th.
Meanwhile, the KSB-062, which changed UTM to independent PMP entry, is changed on November 21st.
The recursive test of sample containing OCALL was not rerunable after the change.
The first Hart startup test that I executed this time does not pass the UTM return route, so it is not possible to detect this defect.

QEMU also reproduced the same EPC relative position, cause, and end code as the actual machine in the previous code.
Thus, this problem is not a failure that can not be reproduced in QEMU principle,
A bug that was missed due to lack of recursive confirmation for UTM assignment changes.
Please do not handle sample PASS in the past version as PASS for the outcomes after the change.

<a id="証跡と再実行"></a>

### Re-running and trails

- [executing manifest and input binary hash](../evidence/jupiter2-ksb073/results.json)
- [source, driver, package hash and test range](../evidence/jupiter2-ksb073/build-inputs.json)
- [Fixed and Autonomous Configuration UART](../evidence/jupiter2-ksb073/fixed-uniform16.log)
- [Fixed and Mixed UART](../evidence/jupiter2-ksb073/fixed-mixed.log)
- [Before and after modification, a uniform structure UART](../evidence/jupiter2-ksb073/reference-uniform16.log)
- [Before and Mixed UART](../evidence/jupiter2-ksb073/reference-mixed.log)

The dedicated script was placed in scripts/tests/jupiter2-ram-boot and the purpose and place of execution were listed at the beginning.
'' '' '' '' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' ' '''' ' ' '''''''''' ' ' ' ''''' ''''''''''''''''' '''''''''''''''''''''''''''''''''''''''''''''''
The kernel configuration for the test is Groonga-sample-kernel.config. It is not the kernel setting introduced to the actual machine.
initramfs is a BusyBox, a RSC-V shared library required for real-time execution,
対応kernelでビルドしたkeystone-driver.ko, put two package contents.
Place '-sample-init.sh' as its /init.

```bash
# 開発PC。用意した同一kernel/initramfsと比較対象firmwareを指定する。
python3 scripts/tests/jupiter2-ram-boot/run_linux_sample_regression.py \
  --qemu install/keystone/bin/qemu-system-riscv64 \
  --kernel work/ksb073-qemu-linux/kernel/arch/riscv/boot/Image \
  --initrd work/ksb073-qemu-linux/initramfs.cpio.gz \
  --firmware work/ksb073-fixed-sm/firmware/build-opensbi-k3-keystone/platform/generic/firmware/fw_dynamic.bin \
  --reference-firmware work/ksb073-old-sm/firmware/build-opensbi-k3-keystone/platform/generic/firmware/fw_dynamic.bin \
  --output work/ksb073-linux-sample-results
```

If you have not prepared the firmware before the modification, you can omit the --reference-firmware and test only the two configurations after the modification.
The output destination is specified as a directory that is not created. It holds UART log and manifest even when it fails.

After the comparison test has been modified raw bin SHA-256:
`ee9e120631da81a87b63862593470a44d4431bf808b1d9d942fbb9202d80e279`。
If the build conditions and tools are different, hash will change, so the user will record the results.

<a id="検証限界"></a>

### Validation limit

Check cross-compile, OpenSBI link, mtvec alignment of all 30 translation units of SM.
The sample which I checked in this real guest is hello and hello-native, and all 12 sample and
not PASS for whole verifications/run-all.sh.
The host has not changed the EPM protection, but the host has not tested the negative EPM read rejection.
Two types of retests are not available in the actual version.
QEMU has not reproduced the fullest of 13 actual machines, 3 free, 38 bits wide, and ESOS/RPMI/UFS.
Use the small configuration of Linux for testing and the De-executable library, distinguishing from the verification of the entire Bianbu machine.
