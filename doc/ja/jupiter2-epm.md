# Jupiter2 32 GiB 版の Keystone EPM プール

対象は Milk-V Jupiter2 の Pico-ITX、16 hart、Keystone と OP-TEE の同梱構成。
実装は f309e14b。実機のメモリ配置で QEMU 試験を実施した。実機起動は未確認。
最初は USB RAM 起動で確認し、既存のブート用ファイルとモジュールを残す。

## メモリ配置

基準は hardware/jupiter2/captures/20261108-075700 の running.dtb と dmesg.txt。
Linux の RAM は 0x102000000 から 0x8ffffffff までの 32,736 MiB。
32 GiB の先頭 32 MiB は Linux RAM に含めない。

| 用途 | 物理アドレス（両端を含む） | 容量 |
|---|---|---|
| Linux CMA | 0x140000000〜0x15fffffff | 512 MiB |
| EPM、no-map、PMP 13 | 0x160000000〜0x16fffffff | 256 MiB |
| OP-TEE Core | 0x171000000〜0x171ffffff | 16 MiB |
| OP-TEE 共有領域 | 0x172000000〜0x172ffffff | 16 MiB |

従来の QEMU 2 GiB 用の EPM 基点 0x150000000 は実機の CMA と重なる。
CMA は reg のない動的予約で、alloc-ranges と size から位置を確認する。
実機用の 64 個の 4 MiB ブロックは CMA の直後に置いた。ロード用メモリと UTM は
プール外とし、SM が EPM にコピーする。Linux が表示する EPM allocated はロード用で、
実際のプール割り当ては SM の eid、first、blocks に示す。

## ビルドと実機への適用

1. [実機用ビルド手順](jupiter2-build-install-test.md)の 1.2 節で対象の OP-TEE Core を作成する。
   Measured Boot の選択、fTPM TA、署名鍵、既存のストレージを維持する。
2. 同じシェルで 1.4 節を実行する。以下は同節のビルドと追加の確認コマンド。SBI、OUT_RAM_BOOT、
   VARIANT は同節のとおり設定する。カーネル、SDK、Eyrie の前提条件も同じ。

```bash
make --no-print-directory jupiter2-epm JOBS=20
SBI="$PWD/.build-k3/firmware/build-opensbi-k3-keystone/platform/generic/firmware/fw_dynamic"
OUT_RAM_BOOT="$PWD/work/jupiter2-ram-boot/keystone-optee-$(date +%Y%m%d-%H%M%S)"
VARIANT=keystone
grep KEYSTONE_JUPITER2_EPM_POOL .build-k3/firmware/sm-build-options.json
"${CROSS_COMPILE}nm" --defined-only "$SBI.elf" | grep ' jupiter2_pool_boot$'
TEE_ELF="$TEE_ELF" TEE_BIN="$TEE_BIN" bash verifications/epm-pool/check-jupiter2-dtb.sh
```

このターゲットは KEYSTONE_JUPITER2_EPM_POOL=1、KEYSTONE_QEMU_EPM_POOL=0 を
opensbi と keystone にまとめて渡す。通常の make opensbi、make keystone は従来設定。
以後に単独で再ビルドする場合も同じ指定が必要。通常設定で出力を上書きしないこと。

3. 1.5 節の手順で --opensbi-elf、--optee-elf、--pico-itx-pmp16 を使う。
   参照 FIT ビルダーは ELF の jupiter2_pool_boot を検出し、ファームウェア DTB に
   EPM を予約する。続けて同節の Linux DTB も生成する。以下の両方で
   `1 60000000 0 10000000` と no-map を確認する。

```bash
for d in "$OUT_RAM_BOOT/records/opensbi-uboot.dtb" "$LINUX_OPTEE_DTB"; do
    fdtget -tx "$d" /reserved-memory/epm@160000000 reg
    fdtget -p "$d" /reserved-memory/epm@160000000
done
fdtget -tx "$LINUX_OPTEE_DTB" /reserved-memory/linux,cma alloc-ranges
```

4. USB 転送する FSBL.bin と ram-boot-keystone.itb は同じリリースから選ぶ。
   UFS に新しい k3-pico-itx-keystone-optee.dtb を別名で置き、booti の第 3 引数に
   その読み込み先を指定する。Linux 側は .build-keystone/driver/keystone-driver.ko を
   ビルドしたカーネルに合わせて配布する。Linux 配布 bundle を更新する場合は
   [実機導入手順](jupiter2-hardware-install.md)に従い、initrd に旧ドライバが入っている場合も更新する。
   USB 転送の 2 ファイルだけでは切り替わらない。fTPM の構成が同じなら
   jupiter2-ftpm.tar の再導入は不要。起動イメージ更新で測定値は変わり得る。
5. 起動後に確認する。ドライバは予約が欠ける場合にロードを拒否する。
   旧ドライバと新 SM は CREATE の SBI 番号が異なるため混用できない。

```sh
nproc
sudo dmesg | grep -Ei 'epm@160000000|created CMA|Jupiter2 EPM|SBI call failed'
ls -l /dev/keystone_enclave
grep -E 'CmaTotal|CmaFree' /proc/meminfo
# RISC-V の TLS tar の展開先 tls_sample で実行
sudo sh ./check.sh .
```

16 CPU、CMA 512 MiB、EPM 256 MiB、CREATE SBI 2007、TLS 両端の正常終了を確認する。
戻す場合は旧 FIT と対の FSBL、Linux DTB、対応ドライバを一緒に戻す。

## 検証範囲

[ゲストの準備](../../verifications/epm-pool/README.md)を済ませ、実機用 SM を含む
fw_dynamic.bin と、ゲストのカーネルに合わせて同じ設定でビルドしたドライバを指定する。

```bash
export SBI="$PWD/.build-k3/firmware/build-opensbi-k3-keystone/platform/generic/firmware/fw_dynamic.bin"
export DRIVER="$PWD/.build-keystone/driver/keystone-driver.ko"
for c in R1 R2 R3 R4; do
    bash verifications/epm-pool/qemu.sh jupiter2-32g "$c" || exit 1
done
```

QEMU は RAM、CMA、フレームバッファ、EPM、16 hart、混在 PMP 16/32 を合わせた。
メモリは reserve=off で必要に応じて物理ページを割り当てる。Linux は全領域を認識する。
QEMU は 0x102000000 に OpenSBI を配置し、DTB を 0x8ffe00000 に置く。
実機は OpenSBI が 0x100000000 から始まる。SM は OpenSBI から実際の DTB を取得する。
QEMU の割り込み、周辺機器、OP-TEE 用 PMP 配置、ブート経路は実機と異なる。
QEMU は実機の Pico-ITX 専用 PMP 分岐、FSBL、U-Boot、IOPMP、DMA 分離を検証しない。

Clang/LLD 18.1.3 の fw_dynamic.bin は 270,552 bytes、RW offset は 0x40000、
16 hart と 192 KiB heap を含む見積もりは 774,144 bytes。1 MiB の領域に収まった。
実機用 DTB 生成では採取済み Linux DTB と参照 U-Boot DTB を使用。
CMA 競合、固定予約競合、異なる RAM サイズを拒否する試験に合格。
販売元 FSBL・U-Boot と検証用 OP-TEE による FIT 組立とハッシュ照合も実施した。
実機用 Measured Boot の最終配布物は未生成。実機で使う Core と対応する Linux カーネルで再ビルドすること。

## 32 GiB QEMU の結果

各行は独立した起動。全件で Linux 16 CPU、初回 16 と再起動 15 の PMP 保護、
CMA、EPM、IMA と fTPM PCR 10 の一致を確認した。リンク先は UART 抜粋と入力 SHA-256。

| 試験 | 結果 | 観測内容 |
|---|---|---|
| R1 | [合格](../evidence/keystone-epm-qemu/jupiter2-32g-R1.txt) | 4 MiB を順次確保・解放 |
| R2 | [合格](../evidence/keystone-epm-qemu/jupiter2-32g-R2.txt) | A と B がブロック 0 と 1 を同時に保持し、破棄後に 0 を再利用 |
| R3 | [合格](../evidence/keystone-epm-qemu/jupiter2-32g-R3.txt) | TLS 用の 64 MiB を確保・解放 |
| R4 | [合格](../evidence/keystone-epm-qemu/jupiter2-32g-R4.txt) | TLS 1.3、1,024 バイト × 100 往復を 2 セット |

R4 のロード用メモリは CMA 内の 0x140400000 と 0x143800000。
保護された EPM はブロック 0〜15 と 16〜31（各 64 MiB）。
高位 RAM 全域への割り当てや異なる DRAM 容量は未検証。
