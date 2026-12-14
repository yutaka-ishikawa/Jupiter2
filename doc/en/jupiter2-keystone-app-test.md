**English** | [日本語](../ja/jupiter2-keystone-app-test.md)

<a id="jupiter2実機でkeystoneアプリを試験する"></a>

# Test Keystone App with Jupiter2 Real Machine

Launch Linux with Keystone firmware and execute after arriving the driver and sample.
[Installation on real machines](jupiter2-hardware-install.md) · [USB RAM](jupiter2-ram-boot-guide.md)

<a id="6-ドライバーとhello二種を試験する実機linux"></a>
<a id="ドライバーとhello二種を試験する"></a>

## Test two types of driver and hello

Run the following blocks in order on the actual Linux terminal.
kernel release is 6.18.3. The file name of Image is ending -keystone.
Check that the source/build record of the start SM and the driver/S/apps used are supported.
It is not handled if the same building is the same as the refuge name.

First, check the kernel, online CPU, and the installed file.

```bash
uname -r
cat /sys/devices/system/cpu/online
ls -l /lib/modules/6.18.3/extra/keystone-driver.ko
ls -l /opt/keystone/6.18.3/hello.ke
ls -l /opt/keystone/6.18.3/hello-native.ke
```

kernel release is 6.18.3, and Groonga CPU is 0-15.
If there is no file, please do not go ahead.
Next, load the driver.

```bash
sudo modprobe keystone_driver
lsmod | grep keystone
ls -l /dev/keystone_enclave
```

modprobe has succeeded and /dev/keystone_enclave is present as a character device,
execute the first hello.

```bash
sudo /opt/keystone/6.18.3/hello.ke
echo "hello終了コード=$?"
sudo dmesg | tail -n 100
```

**After confirming that the app has successfully finished and there is no error on SM and Linux, the exit code is 0**、
Run the other. If it fails, stop it.

```bash
sudo /opt/keystone/6.18.3/hello-native.ke
echo "hello-native終了コード=$?"
sudo dmesg | tail -n 100
```

echo runs immediately after the target app. When you insert another command, the exit code of the command is used.
If the uterus fails, stop the subsequent test and save UART log and dmesg.
admission denied: If it is out, the reason for the particular is recorded.

```bash
sudo dmesg > ~/keystone-dmesg.txt
```

End code 0 for both apps, expected app results, SM side mate/RUN/DESTROY and Linux side
The basic test condition is that there is no error.
Isolation violation, multiple simultaneous execution, signature, and attestation.
The current PMP budget is the minimum configuration for 1+NAPOT UTM for OS and 1 for NAPOT EPM.
TOR, backing, and two simultaneous retention require additional entry.
Avoid missing capacity by ignoring PMP protection and unallocated failure.

The tools/run-hello.sh in bundle distributed checks the match between the hash, kernel release and driver
This is an auxiliary tool to execute two types in order. In the above manual test, the two types are directly activated.
