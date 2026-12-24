# K3 EPM 再現試験 R1〜R4

[設計書 §5.0](../../doc/ja/keystone-epm-pool.md) に従い、現行版とプール版の両方で同じ入力を使用する。
比較元は f89c783。試験用 SM は KEYSTONE_SM_TRACE=1 で再ビルドし、
K3_PMP_BOOT_TRACE=1 の OpenSBI にリンクする。各版のコミット、差分、設定、
FW・カーネル・ドライバ・rootfs の SHA-256 と起動時からの UART を保存する。
混在構成と全 hart 16 枠構成を別々に起動する。OP-TEE、fTPM、IMA の動作も先に確認する。

## ビルド

Jupiter2 で SDK と hello-native を構築した後、リポジトリのルートで実行する。

```sh
make -C verifications/epm-pool KEYSTONE_BUILD_DIR="$PWD/.build-keystone"
```

build/ 以下をゲストの /opt/epm にコピーする。別途 RISC-V/poc2/tls_sample の
make tar-keystone で生成したアーカイブを /opt に展開する。
ゲストに Python 3、libstdc++、strace と Keystone ドライバが必要。
テスト鍵はログや公開用アーカイブに含めない。

## ゲストでの実行

root で他の Enclave がないことを確認し、各回 ID を指定して一件ずつ実行する。
R1 → R2 → R3 の順に記録を確認し、R4 の前に必ず再起動する。
ログは再起動前に永続ストレージに保存する。

```sh
cd /opt/epm
mode=baseline
id=R1
out="$mode-$id-$(cat /proc/sys/kernel/random/boot_id)"
mkdir "$out" || exit 1
dmesg > "$out/before"
rc=0
strace -ff -tt -e trace=ioctl -o "$out/ioctl" \
    python3 -u run.py --mode "$mode" "$id" --tls /opt/tls_sample \
    > "$out/guest" 2>&1 || rc=$?
dmesg > "$out/after"
echo "$rc" > "$out/status"
cat "$out/guest"
```

## 判定

終了値 0 はゲストの制御フローの一致のみを表す。必ず同じ起動の UART と
試験中のカーネルログ差分を照合する。共通 16 枠、マスク 0x6000、UTM 枠 14 を確認する。
ログ欠落、PMP 同期異常、タイムアウトは成功にしない。同期異常時は後続試験を止めて再起動する。

- R1 は A、B とも 4 MiB 整列の 4 MiB EPM。8 回の OCALL と破棄に成功する。
- R2 は A の FINALIZED 後に B を生成する。現行版では B の EPM 確保後に
  SM の CREATE EPM allocation rejected rc=100023 と Linux の SBI 100003 を照合する。
  A の実行・破棄後、B-retry が成功すること。UTM の拒否や pmp-global の失敗は別原因として記録する。
- R3 は TLS の追加 48 MiB、UTM 256 KiB で初期化と破棄のみを試す。
  現行版では DMA/CMA の実測量（参考 54,185,984 bytes）、非 NAPOT 条件、TOR の要求、
  SM の EPM/UTM 拒否箇所と内部エラー、Linux の SBI 100003 を確認する。
  rc=100023 は領域またはレジスタの上限。割り当て状況と照合して枠不足を確認する。
- R4 は現行版で R3 と同じ失敗と ptapi_create failed を確認し、クライアント未起動を記録する。
  pool では Listening 後に 1,024 bytes × 100 往復し、終了後に再試行する。

プール実装後は mode=pool に変更する。R2 は両方の FINALIZED 後に A、B の順に実行する。
ID と物理領域の分離、R3 の 64 MiB 整列・16 ブロック確保も割り当てログで確認する。

[ K3 QEMU での再現試験の記録](../../doc/ja/keystone-epm-qemu.md)
