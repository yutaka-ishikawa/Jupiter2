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

プール版では --mode pool を使う。R2 は両方の FINALIZED 後に A、B の順に実行する。
ID と物理領域の分離、R3 の 64 MiB 整列・16 ブロック確保も割り当てログで確認する。

[K3 QEMU での再現試験の記録](../../doc/ja/keystone-epm-qemu.md)

## K3 QEMU での現行版の再現

この手順では毎回 initramfs を生成してコールドブートする。通常の fTPM 試験の
init は IMA の確認後に電源断するため、EPM 用の init と交換する。
EPM_GUEST を指定しない通常の fTPM 試験の動作は変わらない。

1. リポジトリのルートで K3 QEMU、SDK、Eyrie、SM と OpenSBI を準備する。
   SM の KEYSTONE_SM_TRACE と OpenSBI の K3_PMP_BOOT_TRACE はともに 1 にする。
   OP-TEE は make optee-coexist と make optee-coexist-test で構築し、
   .build-k3/optee-coexist に out/core/tee.elf と boot-pmp16-utm.dtb を用意する。
2. EPM_GUEST=1 make ftpm-ima で fTPM、supplicant、ネットワーク有効の Linux を用意する。
   カーネルと同じソース・出力ディレクトリで Keystone モジュールを構築する。
3. RV64 用 Debian 13 の実行環境を専用ディレクトリに展開する。
   PYROOT はそのルートで usr/bin/python3.13 と usr/lib が必要。
   このディレクトリの usr 以下をゲストへコピーするため、ホストの / を指定しない。
   パッケージは python3.13-minimal、libpython3.13-minimal、libpython3.13-stdlib、
   libc6、libgcc-s1、libstdc++6、zlib1g、libssl3t64、libexpat1、libbz2-1.0、
   liblzma5、libffi8、libmpdec4 を用いた。
4. R3 と R4 には TLS 用の Eyrie と loader を含む tar-keystone の展開先を指定する。
   R3 では鍵もホストも不要。R4 では host、cert.pem、key.pem も読み込む。
   パスには空白を含めず、試験専用の鍵を使う。

```sh
export LINUX_OUT="$PWD/.build-k3/ftpm-ima-linux"
export KEYSTONE_SDK_DIR="$PWD/keystone/sdk"
make -C "$LINUX_OUT" ARCH=riscv CROSS_COMPILE=riscv64-linux-gnu- \
    M="$PWD/keystone/linux-keystone-driver" modules
make -C verifications/epm-pool guest qemu-init
export PYROOT="$PWD/.build-k3/python-rv64"
export TLS_DIR="$PWD/.build-k3/tls_sample"
bash verifications/epm-pool/qemu.sh mixed R3
```

QEMU と SBI で実行ファイルと fw_dynamic.bin のパスを指定できる。
同じ手順で R4、R1、R2 を個別に指定し、uniform16 でも比較する。
既定の出力先は verifications/epm-pool/build/構成-試験ID/ の uart.log と SHA256SUMS。
再実行時は OUT で別の保存先を指定する。initramfs は一時ファイルで終了時に消去する。
UART の EPM_RESULT はゲストの終了値。上記の SM と Linux の照合は別途必要。

### 案 A の QEMU 試験

SM とドライバの両方を KEYSTONE_QEMU_EPM_POOL=1 でビルドする。
上記の環境変数とゲストを準備し、SBI にプール版 fw_dynamic.bin を指定する。
run.py の変更後は make -C verifications/epm-pool guest でゲストのコピーを更新する。

```sh
export EPM_MODE=pool
for mode in mixed uniform16
do
    for test in R1 R2 R3 R4
    do
        bash verifications/epm-pool/qemu.sh "$mode" "$test" || exit 1
    done
done
```

R4 の initramfs に作成時の UNIX 時刻を入れ、ゲスト内で TLS 開始前に
CLOCK_REALTIME を設定する。試験ホストの時計と localhost 用証明書の期限を
事前に確認すること。証明書検証は有効のままとする。この時刻は信頼できる
時刻源として実機に転用できない。

UART で全 16 CPU、再起動 15 hart、pool deny verified が初回 16 と再起動 15、
IMA PCR 10、SBI 2007 と各 eid の確保・解放を確認する。
R4 では 16 ブロックずつの独立した領域、TLS 100 往復を 2 セット、
サーバーとクライアントの正常終了を確認する。ログに残る既存の edgecall
ゲストの固定表示 SBI 2001 は実際の CREATE 番号の判定に使わない。

### 実機の RAM・CMA 配置を使用する QEMU

[32 GiB Pico-ITX 用のビルドと検証](../../doc/ja/jupiter2-epm.md)を参照。
jupiter2-32g は実機用 KEYSTONE_JUPITER2_EPM_POOL=1 の SM・ドライバを使用する。
mixed と uniform16 は従来の 2 GiB 用で EPM のアドレスも異なる。
