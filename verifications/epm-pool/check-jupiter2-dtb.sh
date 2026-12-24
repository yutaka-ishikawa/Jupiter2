#!/bin/bash
# Host-side check against the captured board and the actual OP-TEE image.
set -euo pipefail
cd "$(dirname "$0")/../.."
: "${TEE_ELF:?set TEE_ELF to the matching Pico-ITX OP-TEE ELF}"
: "${TEE_BIN:?set TEE_BIN to the matching Pico-ITX OP-TEE BIN}"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
capture=hardware/jupiter2/captures/20261108-075700/running.dtb
python3 scripts/prepare-jupiter2-optee-opensbi-dtb.py \
    hardware/jupiter2/vendor/u-boot-k3-pico-itx.dtb "$tmp/fw.dtb" \
    --uboot-entry 0x102000000 --optee-elf "$TEE_ELF" --optee-bin "$TEE_BIN" \
    --pico-itx-pmp16 --epm-pool
linux_dtb() {
    python3 scripts/prepare-jupiter2-optee-linux-dtb.py "$tmp/fw.dtb" "$1" "$2"
}
linux_dtb "$capture" "$tmp/linux.dtb"
node=/reserved-memory/epm@160000000
for dt in "$tmp/fw.dtb" "$tmp/linux.dtb"; do
    [[ $(fdtget -tx "$dt" "$node" reg) == "1 60000000 0 10000000" ]]
    fdtget "$dt" "$node" no-map
done
cma=/reserved-memory/linux,cma
[[ $(fdtget -tx "$tmp/linux.dtb" "$cma" alloc-ranges) == "1 40000000 0 20000000" ]]
for test in cma reserved bank; do
    cp "$capture" "$tmp/conflict.dtb"
    case $test in
        cma) fdtput -tx "$tmp/conflict.dtb" "$cma" alloc-ranges 1 50000000 0 20000000 ;;
        reserved) fdtput -tx "$tmp/conflict.dtb" /reserved-memory/framebuffer@3,fe000000 reg 1 60000000 0 2000000 ;;
        bank) fdtput -tx "$tmp/conflict.dtb" /memory@102000000 reg 1 2000000 0 40000000 ;;
    esac
    if linux_dtb "$tmp/conflict.dtb" "$tmp/bad.dtb" 2>"$tmp/error"; then
        echo "Expected rejection of $test" >&2
        exit 1
    fi
    grep -E 'overlaps|32 GiB' "$tmp/error"
done
echo 'PASS Jupiter2 EPM DTB reservations'
