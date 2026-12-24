#!/bin/bash
# Run one EPM baseline case per cold boot. Keep initramfs and test keys private.
set -euo pipefail
umask 077
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../.." && pwd)
work=${K3_BUILD_DIR:-$root/.build-k3}
linux=${LINUX_OUT:-$work/ftpm-ima-linux}
ftpm=$work/ftpm-test
tee=$work/optee-coexist
qemu=${QEMU:-$root/install/keystone/bin/qemu-system-riscv64}
sbi=${SBI:-$root/install/keystone/firmware/k3/fw_dynamic.bin}
driver=${DRIVER:-$root/keystone/linux-keystone-driver/keystone-driver.ko}
guest=${GUEST:-$here/build}
uuid=bc50d971-d4c9-42c4-82cb-343fb7f37896
case ${1:-} in
    mixed) machine=jupiter2,wtm-rng=on,mixed-pmp=on ;;
    uniform16) machine=jupiter2,wtm-rng=on ;;
    *) echo 'Expected mixed or uniform16' >&2; exit 2 ;;
esac
case ${2:-} in R[1-4]) ;; *) echo 'Expected R1 through R4' >&2; exit 2 ;; esac
: "${PYROOT:?RV64 Debian 13 runtime directory required}"
out=${OUT:-$here/build/$1-$2}
mkdir -p "$out"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
stage=$tmp/stage
mkdir -p "$stage"/{dev,proc,sys/kernel/security,var/lib/tee,lib/optee_armtz,opt/epm,tmp}
cp -a "$PYROOT/usr" "$stage/"
ln -s ../usr/lib/ld-linux-riscv64-lp64d.so.1 "$stage/lib/"
ln -s ../usr/lib/riscv64-linux-gnu "$stage/lib/"
cp "$guest"/{init,runner,eapp,baseline,run.py,eyrie-rt,loader.bin} "$stage/opt/epm/"
mv "$stage/opt/epm/init" "$stage/init"
ln -s /init "$stage/ima-ftpm-prepare"
printf 'Jupiter2 fTPM IMA test probe\n' >"$stage/ima-probe"
cp "$ftpm/ta/$uuid.ta" "$stage/lib/optee_armtz/"
cp "$driver" "$stage/keystone-driver.ko"
cp "$ftpm/client/tee-supplicant/tee-supplicant" \
    "$linux/drivers/char/tpm/tpm_ftpm_tee.ko" "$stage/"
case $2 in
    R3|R4)
        : "${TLS_DIR:?Extract the Keystone TLS archive first}"
        mkdir "$stage/opt/tls_sample"
        cp "$TLS_DIR"/{tls_sample.eapp,eyrie-rt,loader.bin} "$stage/opt/tls_sample/"
        if [[ $2 == R4 ]]; then
            cp "$TLS_DIR"/{host,key.pem,cert.pem} "$stage/opt/tls_sample/"
            chmod 600 "$stage/opt/tls_sample/key.pem"
            # The K3 guest has no battery-backed RTC. Use the build host clock.
            date -u +%s >"$stage/epm-clock"
        fi ;;
esac
if [[ ${EPM_MODE:-baseline} == pool ]]; then
    touch "$stage/epm-pool"
fi
python3 - "$stage" >"$tmp/list" <<'PY'
import os
from pathlib import Path
import sys
os.chdir(sys.argv[1])
for p in sorted(Path('.').rglob('*')):
    if str(p).startswith(('usr/share/', 'usr/lib/riscv64-linux-gnu/gconv/',
                          'usr/lib/python3.13/test/')):
        continue
    if p.is_symlink():
        print('slink', '/'+str(p), os.readlink(p), '0777 0 0')
    elif p.is_dir():
        print('dir', '/'+str(p), '0755 0 0')
    elif p.is_file():
        mode = '0600' if p.name == 'key.pem' else '0755' if os.access(p, os.X_OK) else '0644'
        print('file', '/'+str(p), p.absolute(), mode, '0 0')
print('nod /dev/console 0600 0 0 c 5 1')
PY
"$linux/usr/gen_init_cpio" "$tmp/list" >"$tmp/init.cpio"
cp "$tee/boot-pmp16-utm.dtb" "$tmp/go.dtb"
if [[ ${EPM_MODE:-baseline} == pool ]]; then
    node=/reserved-memory/epm@150000000
    fdtput -c "$tmp/go.dtb" "$node"
    fdtput -t x "$tmp/go.dtb" "$node" reg 1 50000000 0 10000000
    fdtput "$tmp/go.dtb" "$node" no-map
fi
read -ra seed <<<"$(od -An -v -tx4 -N32 -w32 /dev/urandom)"
fdtput -t x "$tmp/go.dtb" /chosen rng-seed "${seed[@]}"
image=$linux/arch/riscv/boot/Image
sha256sum "$qemu" "$image" "$sbi" "$tee/out/core/tee.elf" "$driver" \
    "$tee/boot-pmp16-utm.dtb" "$tmp/go.dtb" "$tmp/init.cpio" "$stage/init" \
    "$stage/tee-supplicant" "$stage/lib/optee_armtz/$uuid.ta" >"$out/SHA256SUMS"
args="console=ttyS0,115200 earlycon=sbi keep_bootcon printk.devkmsg=on rdinit=/init rootfstype=ramfs"
args+=" cma=512M@4G-16G ima_hash=sha256 ima_test_ftpm=1 loglevel=8 -- $2"
timeout "${TIMEOUT:-400}" "$qemu" -accel tcg,thread=multi -M "$machine" \
    -cpu rva23s64,k3-pmacfg=true,pmp=true,num-pmp-regions=16,pmp-granularity=16,sstc=on \
    -smp 16 -m 2G -display none -monitor none -serial stdio \
    -dtb "$tmp/go.dtb" -bios "$sbi" -kernel "$image" -initrd "$tmp/init.cpio" \
    -append "$args" -device "loader,file=$tee/out/core/tee.elf" </dev/null 2>&1 |
    tee "$out/uart.log"
python3 "$root/scripts/tests/jupiter2-ftpm-ima-verify.py" early "$out/uart.log" "$stage/ima-probe"
grep -q "EPM_RESULT $2 0" "$out/uart.log"
grep -q "END $2 PENDING UART AND KERNEL REVIEW" "$out/uart.log"
echo 'Guest completed. Check UART for PMP configuration and failure cause.'
