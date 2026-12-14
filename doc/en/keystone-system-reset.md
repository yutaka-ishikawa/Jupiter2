**English** | [日本語](../ja/keystone-system-reset.md)

<a id="keystone構成のshutdownでhart停止エラーが出る問題"></a>

# Keystone configuration shutdown causes a hart stop error

<a id="症状と原因"></a>

## Symptoms and Causes

Guest `shutdown -h now` After remounting rootfs to read-only, QEMU did not finish. This could occur if you did not run Keystone app.

```text
reboot: Power down
sbi_hsm_exit: ERR: The hart is in invalid state [0]
ERR: Failed stop hart [7]
```

GET HERE `Power down` is a display that Linux goes to power disconnection, and QEMU is not finished. The hart number changes when running.

The following combination was the cause:

1. K3 Keystone configurations typically stop HSM hart to keep response targets for PMP updates `SBI_EDENIED` deny. Not related to the application's execution history.
2. The normal OpenSBI system exit route calls the platform to process the HALT IPI and self-hart stop request. Even if the stop request is rejected, the last fallback `sbi_exit()` Contact Us
3. `sbi_hsm_exit()`:`STOP_PENDING → STOPPED` expect. However, the state is rejected because the stop is rejected `STARTED`(value 0) and error.
4. QEMU jupiter2 `syscon-poweroff`／`syscon-reboot` The device tree and SiFive test device were provided, but the syscon reset driver was not enabled in OpenSBI defconfig for Keystone. Therefore, the device to exit and restart QEMU was not registered.

Keystone’s policy, which is fundamentally kept all hart online, and the normal OpenSBI exit route did not match.

<a id="修正"></a>

## RECRUIT

`opensbi/platform/generic/configs/k3_keystone_audit_defconfig`: : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : : } } } } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { } else { }

```text
CONFIG_FDT_REGMAP=y
CONFIG_FDT_REGMAP_SYSCON=y
CONFIG_FDT_RESET_SYSCON=y
```

`opensbi/lib/sbi/sbi_system.c` The Keystone configuration of the domain does not go to HSM STOP or HALT IPI at the end of the system `system_reset_allowed` Check the selected platform to call the device directly to disconnect and restart. Normally, the HSM hart stopping is not changed.

This is not a change in the CPU’s individual stop function. It is a route that passes the processing to the device that finishes and resets all machines. Even if the PMP update is on the way, the response target is not lost during the end process because it does not stop other hart until the power failure request is stopped.

If the power disconnection device does not exist, the call is back or the domain does not allow reset, you can show an error `sbi_hart_hang()`. . . .`STARTED` GET IN `sbi_exit()` The first thing to do is not return to the caller. This fallback is not a problem that the device itself cannot power off.

Non-Keystone configuration traditional ending order is maintained.

<a id="既存ビルドでドライバが追加されない問題も修正"></a>

## Fixed an issue that the driver is not added in existing builds

defconfig is updated, but it is generated.`fdt_reset_drivers.carray.c` syscon is not added to the driver list.

`opensbi/Makefile` 3 types of `%.carray.c` To the generation rule `$(KCONFIG_AUTOHEADER)` Added dependencies. Since the driver list is also played when updating the configuration header, you can disable the configuration change without removing the existing build directory.

<a id="更新方法"></a>

## RECRUIT

Quit the previous QEMU process and then run it on the host repository root.

```bash
git pull
bash scripts/build-install-k3.sh --only firmware --prefix "$PWD/install/keystone"
bash scripts/run-k3.sh
```

If you use another installer, the same as build and start `--prefix` Specify the firmware. This time, you do not need to rebuild SDK, example, kernel, rootfs.

Check with the guest who started.

```bash
shutdown -h now
```

Please check the QEMU exit and return to the host shell.`shutdown -r now`. . .

<a id="現在の検証方法"></a>

## Current validation

The simulated test of the old reset function was removed. The current operation confirmation is in the actual guest above.
Use shutdown/reboot procedure to distinguish from the firmware build success.
In the past build, the link of SM/OpenSBI and the syscon poweroff/reboot driver are included.
I confirmed that the actual guest was successful.
