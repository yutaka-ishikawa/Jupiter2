**English** | [日本語](../ja/keystone-tor-pmp.md)

<a id="256-mib-epmのcreateがpmp_failureになる原因と修正"></a>

# 256 MiB EPM 's 's ''' ''' ''' is PMP_FAILURE'

<a id="実ゲストでの観測"></a>

## Real-time Guest Observation

After the enclave test of the 2 MiB setting for the user QEMU guest, the following observation was observed in the 256 MiB setting.

```text
EPM allocated: 268656640 bytes at 104f00000 (DMA/CMA)
pmp_set_global:PMP global set unavailable or incomplete
keystone_create_enclave: SBI call failed with error code 100003
```

CMA is successfully secure by Linux. 100003 is SM PMP_FAILURE.
SM exerate fails at the stage of PMP setting of EPM to all hart and does not reach enclave RUN.
CMA reservation and rootfs are not insufficient.

<a id="ソースから確認した原因"></a>

## Causes confirmed from the source

This size 268656640 is a value added to 256 MiB, not the idemic of the two.
Keystone `pmp_region_init()` , the size of the start address is 2 idemic, and the size is 2 idemic.
Select NAPOT if you are aligned, and TOR other than that.

- 4 MiB buddy area already successful is represented by NAPOT.
- This CMA area is as many as the required page, so it represents TOR with two PMP entries.

`k3_pmp_apply_verified()` is a function that reads and returns CSR after setting,
The old code had the following unconditional rejection:

```c
if (regions[region].addrmode == PMP_A_TOR) return -1;
```

OpenSBI `pmp_get()` that the TOR can not be checked and the entire section is not verified.
The API is not NAPOT, so you can check the pmpaddr alone and fixed order, so you can check the TOR section.
It is not possible to replace the size of NAPOT.

In the middle of all hart settings, the sender failed to update PMP.
Not a log showing IPI failure or lack of free memory.
Poison or hart can be left in the state of the Sync after failure,
Please do not rerun the same guest and start it with a new firmware.

<a id="修正"></a>

## RECRUIT

TOR also reads and verifies from actual pmpaddr/pmpcfg CSR.
It is not a change that omits verification and makes it successful.

1. There is no extra bit such as TOR, the permission is required, or lock in the upper entry mode.
2. The lower entry is OFF, and the permissions and locks are not included.
3. The lower side of the pmpaddr matches the start address/4 and the upper side of the pmpaddr.
4. The TOR of entry 0 is the lower limit of implicit 0.
5. After UNSET, the entry up and down is turned off.
6. Maintain the generation of all target hart and the failure/sfence after CSR update.

PMP granularity=16
Matches with WARL low bits. The validation of all addresses NAPOT is maintained.

`run-all.sh` 2 Run the MiB and 256 MiB versions twice and recreate them after DESTROY.
Check the resource reuse after UNSET in real enclave route as well as TOR's SET.
No simulation tests are added.

<a id="更新と再実行"></a>

## Updates and Re-runs

In the host repository root:

```bash
git pull
bash scripts/build-install-k3.sh --only firmware --prefix "$PWD/install/keystone"
```

This product is only SM, and it is not necessary to rebuild SDK, Linux driver, kernel, rootfs.
executable scripts are reflected in the update of the shared repository.
The firmware is not reflected in QEMU during operation.
Quit old QEMU and tap the modified version to start new.

```bash
bash scripts/run-k3.sh
```

If you already have a built and validation module for integrated testing:

```bash
mount-hostshare
cd /mnt/host/verifications
bash run-all.sh
echo "exit=$?"
```

PMP Direct Reference Test `bash run-all.sh --data-only` . .
Both pass TOR setting, all hartsync, real enclave execution, and DESTROY.
The whole procedure is [Integrated Test](../../verifications/README.md) See

<a id="確認した範囲"></a>

## Checked Range

Check the successful compilation link for SM/OpenSBI firmware.
This environment is not running Linux Image and K3 guests, so
256 MiB trials for the actual guest after the modification are not confirmed.
Identify the error cause above from the source and distinguish the success of the execution after the modification.
