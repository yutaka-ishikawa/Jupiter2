[English](../en/jupiter2-build-install-test.md) | **日本語**

# Jupiter2実機用イメージのビルド・導入・試験

USBで一時起動する場合はRAM起動用のFSBLと統合FITを作ります。

Keystoneのみの構成で生成されるファイルは次の2つです。

- `$OUT_RAM_BOOT/release/images/FSBL.bin`
- `$OUT_RAM_BOOT/release/images/ram-boot-keystone.itb`

出力先は用途ごとにシェル変数を設定します。この手順書の例では以下のディレクトリを使います。

| 変数 | 生成物 | 出力先の例 |
| --- | --- | --- |
| `OUT_RAM_BOOT` | RAM起動用FSBL・統合FIT・対応するLinux用DTB | `work/jupiter2-ram-boot/keystone-optee-<日時>/` |
| `OUT_RAM_BUNDLE` | USB RAM転送用bundle | `$OUT_RAM_BOOT/ram-boot-bundle/` |
| `OUT_NOR_BUNDLE` | Linux Image・モジュール・アプリも含む通常bundle | `work/jupiter2-release-<日時>/` |
| `OUT_NOR_FIRMWARE` | OpenSBIのFITのみを含むNOR用bundle | `work/jupiter2-firmware-<日時>/` |

実機のOpenSBI用NOR区画へ導入する場合は、容量を採取して配布用bundleを作ります。
RAM起動用は次の3構成から選びます。

| 構成 | OpenSBI | FITのOP-TEE Core | FIT名 |
| --- | --- | --- | --- |
| Keystoneのみ | Keystone SM入り | なし | `ram-boot-keystone.itb` |
| OP-TEEのみ | K3標準設定、Keystone SMなし | `tee.bin` | `ram-boot-vendor.itb` |
| KeystoneとOP-TEEを同梱 | Keystone SM入り | `tee.bin` | `ram-boot-keystone.itb` |

OP-TEE入りの2構成では、ビルダーでCoreとOpenSBI用DTBをFITに格納し、
Linux側はIMAとfTPMを含む構成で起動します。
Pico-ITX向けの同梱構成では実機用FITとLinux用DTBの生成をホストで確認しました。
実機でのUSB RAM起動と周辺機器の動作確認が残っています。
NOR導入用bundleはこの手順ではKeystoneのみを対象とします。

## 開発PCの準備

Ubuntu系の開発PCで `Jupiter2` をチェックアウトし、リポジトリのルートで実行します。

```bash
sudo bash scripts/install-build-deps.sh
sudo apt-get install python3-dev python3-setuptools swig libgnutls28-dev \
  libncurses-dev u-boot-tools lzop openssl fastboot
export CROSS_COMPILE=riscv64-linux-gnu-
"${CROSS_COMPILE}gcc" --version
```

OP-TEE入りの構成をビルドする場合は、開発PCにELF処理とTA署名に使うPythonパッケージを導入し、
Pythonから読み込めることを確認します。

```bash
sudo apt-get install python3-pyelftools python3-cryptography
python3 -c 'from elftools.elf.elffile import ELFFile'
python3 -c 'import cryptography'
```

K3用クロスツールチェーンをPATHに置き、接頭辞は導入したものに合わせます。
NOR用・USB RAM起動用の包装スクリプトにはPython 3.11以上が必要です。
採取した実機情報と `hardware/jupiter2/` の記録を照合します。
[実機入力の管理](../../hardware/jupiter2/README.md)

<a id="linux-kernel-build"></a>
## Linuxカーネルのビルド

RAM起動とNOR導入で使うLinuxを開発PCのリポジトリルートでビルドします。
OP-TEEのみの構成でLinuxをビルドする場合は、次を実行します。

```bash
make linux JOBS=20
```

Keystoneを使う構成でLinuxを更新する場合は、新しいカーネルに対応する
Keystoneドライバも同時にビルドします。`make keystone` がLinuxのビルドを実行します。

```bash
make keystone JOBS=20
```

標準のK3カーネルは `k3_bianbu_defconfig` に `hardware/jupiter2/linux.config` を重ねて作ります。
既定設定でLinux IMAを有効にし、テンプレートを `ima-ng`、ハッシュをSHA-256、
測定先をPCR 10に設定します。ビルドした `Image` は既定で
`.build-k3/linux/arch/riscv/boot/Image`、生成したカーネル設定は `.build-k3/linux/.config` にあります。
[既定のK3 Linux追加設定](../../hardware/jupiter2/linux.config)

ビルド後は成果物と設定を確認します。

```bash
test -s .build-k3/linux/arch/riscv/boot/Image
grep -E '^CONFIG_(INTEGRITY|IMA|IMA_DEFAULT_TEMPLATE|IMA_DEFAULT_HASH|IMA_MEASURE_PCR_IDX)=' \
  .build-k3/linux/.config
```

`CONFIG_INTEGRITY=y`、`CONFIG_IMA=y`、`CONFIG_IMA_DEFAULT_TEMPLATE="ima-ng"`、
`CONFIG_IMA_DEFAULT_HASH="sha256"`、`CONFIG_IMA_MEASURE_PCR_IDX=10` を確認します。
OP-TEE入りの実機構成では、[1.2節の共通準備](#12-op-tee入り構成の共通準備)で
Linux IMAとfTPMの設定まで揃えます。

### ビルドしたLinuxを実機へ配置する

実機では、同じビルドのImageとモジュールを配置し、対応するinitrdを作ります。
Keystone入りの構成（OP-TEE同梱を含む）では、第2章で作る通常bundleからLinux側の
ファイルを配置します。OP-TEEのみの構成では、対応するImage、モジュール、initrd、
Linux用DTBを揃えます。

Linuxのビルド後も、実機への配置に必要な成果物を以下の手順で用意します。
OP-TEE入りの構成では、OP-TEE Core、fTPM TA、`tee-supplicant` をビルドします。
また、選択した構成に応じてOpenSBIをビルドし、起動用のFSBLと統合FIT、
OP-TEE入り構成用のLinux DTBを生成して、使用するbundleを作成します。

<a id="hardware-ftpm-build"></a>
### 実機用fTPM TAとtee-supplicantのビルド

標準のK3 Linuxでは `CONFIG_TCG_FTPM_TEE=m` が有効です。Imageとモジュールをビルドすると
`.build-k3/linux/drivers/char/tpm/tpm_ftpm_tee.ko` が得られます。実機のスタックには
このカーネルモジュールに加え、OP-TEE上で動く署名済みのfTPM TAと、Linux上でTAを読み込む
RV64版 `tee-supplicant` を用意します。

先に第1.2節で、実機FITに組み込むOP-TEE Coreと同じビルドの `export-ta_rv64` を用意して
ください。標準のビルド先は `.build-k3/optee-hardware/out-huk-dev` です。別の出力先を使った場合は
下の `OPTEE_OUT` をその絶対パスに合わせます。独自のTA署名鍵を使うCoreには、そのCoreが信頼する
鍵を環境変数 `TA_SIGN_KEY` に指定して署名します。
[実機用OP-TEE Coreのビルド](#12-op-tee入り構成の共通準備)

開発PCのJupiter2リポジトリのルートで実行します。ソースは指定コミットを取得します。
既存のチェックアウトはコミットを確認して再利用します。

```bash
(
    set -eu
    CROSS="${CROSS_COMPILE:-riscv64-linux-gnu-}"
    JOBS="${JOBS:-20}"
    FTPM_WORK="$PWD/.build-k3/optee-hardware/ftpm"
    FTPM_UUID=bc50d971-d4c9-42c4-82cb-343fb7f37896
    FTPM_SRC="$FTPM_WORK/ftpm-src"
    TA_OUT="$FTPM_WORK/ta"
    CORE_OUT=out-huk-dev
    TA_ARGS=()
    if [[ "${JUPITER2_MEASURED_BOOT:-1}" == 1 ]]; then
        FTPM_SRC="$FTPM_WORK/ftpm-src-measured"
        TA_OUT="$FTPM_WORK/ta-measured"
        CORE_OUT=out-huk-dev-measured
        TA_ARGS=(CFG_TA_MEASURED_BOOT=y CFG_TA_EVENT_LOG_SIZE=8192)
    fi
    OPTEE_OUT="${OPTEE_OUT:-$PWD/.build-k3/optee-hardware/$CORE_OUT}"

    test -s "$OPTEE_OUT/core/tee.bin"
    test -s "$OPTEE_OUT/export-ta_rv64/mk/ta_dev_kit.mk"
    if [[ "${JUPITER2_MEASURED_BOOT:-1}" == 1 ]]; then
        grep -qx 'CFG_K3_FSBL_EVENT_LOG=y' "$OPTEE_OUT/conf.mk"
    fi
    mkdir -p "$FTPM_WORK/transfer"

    checkout_source() {
        local directory="$1" repository="$2" revision="$3"
        if [[ ! -e "$directory" ]]; then
            git clone "$repository" "$directory"
            git -C "$directory" checkout --detach "$revision"
        fi
        if [[ "$(git -C "$directory" rev-parse HEAD)" != "$revision" ]]; then
            printf 'Expected %s in %s\n' "$revision" "$directory" >&2
            return 1
        fi
    }

    checkout_source "$FTPM_SRC" https://github.com/OP-TEE/optee_ftpm.git \
        6f99e783eb9bb57c314a881433d4ec970de87959
    checkout_source "$FTPM_WORK/ms-tpm" https://github.com/microsoft/ms-tpm-20-ref.git \
        98b60a44aba79b15fcce1c0d1e46cf5918400f6a
    checkout_source "$FTPM_WORK/client-src" https://github.com/OP-TEE/optee_client.git \
        9f4414f62dfc5692fd39f760515ce2d344d07b6d

    if [[ "${JUPITER2_MEASURED_BOOT:-1}" == 1 ]]; then
        bash scripts/apply-jupiter2-patch-stack.sh "$FTPM_SRC" \
            "$PWD/patches/ftpm/"jupiter2-measured-boot-{replay-status,startup-clear,linux-pcrs}.patch
    fi

    make -C "$FTPM_SRC" -j"$JOBS" O="$TA_OUT" \
        TA_DEV_KIT_DIR="$OPTEE_OUT/export-ta_rv64" CROSS_COMPILE="$CROSS" \
        CFG_MS_TPM_20_REF="$FTPM_WORK/ms-tpm" CPPFLAGS=-DRADIX_BITS=64 "${TA_ARGS[@]}"
    make -C "$FTPM_WORK/client-src/libteec" -j"$JOBS" OO="$FTPM_WORK/client" \
        CROSS_COMPILE="$CROSS" CC="${CROSS}gcc" AR="${CROSS}ar"
    make -C "$FTPM_WORK/client-src/tee-supplicant" -j"$JOBS" OO="$FTPM_WORK/client" \
        CROSS_COMPILE="$CROSS" CC="${CROSS}gcc" LDFLAGS=-static \
        CFG_TEE_SUPP_PLUGINS=n RPMB_EMU=0

    test -s "$TA_OUT/$FTPM_UUID.ta"
    "${CROSS}readelf" -h "$TA_OUT/$FTPM_UUID.elf"
    "${CROSS}readelf" -h "$FTPM_WORK/client/tee-supplicant/tee-supplicant"
    install -m 0644 "$TA_OUT/$FTPM_UUID.ta" "$FTPM_WORK/transfer/"
    install -m 0755 "$FTPM_WORK/client/tee-supplicant/tee-supplicant" "$FTPM_WORK/transfer/"
    tar -C "$FTPM_WORK/transfer" -cf "$FTPM_WORK/jupiter2-ftpm.tar" -- \
        "$FTPM_UUID.ta" tee-supplicant
)
```

`-DRADIX_BITS=64` はMicrosoft参照実装の多倍長整数のワード幅をRV64に合わせます。
Measured Bootを選択した場合は、TAのソースとビルド先を通常構成と分けます。
TAが読み込めるログの上限は8 KiBです。転送用tarの名前と出力先は通常構成と共通なので、
生成したtarを同じ構成のFITと組み合わせて使います。
署名済みTAと静的リンクした `tee-supplicant` を
`.build-k3/optee-hardware/ftpm/jupiter2-ftpm.tar` にまとめます。
開発PCから、このtarを実機ユーザーのホームディレクトリへコピーします。
`JUPITER2_SSH` は実機のユーザー名とホスト名またはIPアドレスに置き換えます。

```bash
JUPITER2_SSH=user@jupiter2
scp .build-k3/optee-hardware/ftpm/jupiter2-ftpm.tar "${JUPITER2_SSH}:"
```

コピー後、実機Linuxで `jupiter2-ftpm.tar` を展開し、TAと `tee-supplicant` を配置します。
[実機でのtarの展開と配置](milkv-jupiter2-stack-install.md#op-teeのlinux側ファイルを追加配置する)

このTAは実機用CoreのREEファイルシステムをセキュアストレージとして利用します。
実機でTAをロードするには、HUKを使える状態が必要です。LinuxのfTPMドライバを使う場合は、
`microsoft,ftpm` ノードを含むLinux用DTBで起動します。IMAのPCR 10を検査する場合は、
IMA初期化より前にfTPMを登録する起動経路を使用します。
[実機での外部TAとfTPMの検査](milkv-jupiter2-stack-install.md#外部taとftpm-taを確認する) ·
[IMAとfTPMのPCR 10の確認](milkv-jupiter2-stack-install.md#pico-itx-ima-ftpm)

<a id="ram-boot-images"></a>
## 1. RAM起動用のFSBLと統合FIT

### 1.1 Keystoneのみ

```bash
OUT_RAM_BOOT="$PWD/work/jupiter2-ram-boot/keystone-$(date +%Y%m%d-%H%M%S)"
JOBS=20 bash scripts/build-jupiter2-ram-boot.sh "$OUT_RAM_BOOT"
ls -lh "$OUT_RAM_BOOT/release/images/"
```

出力は同じビルドの `release/images/FSBL.bin` と
`release/images/ram-boot-keystone.itb` です。USB起動ではこの2つを対で使います。

### スクリプトが行う処理

1. `make firmware` でKeystone SM入りOpenSBIの `fw_dynamic.bin` と
   `fw_dynamic.elf` をビルドします。
2. [参照ビルダー](../../scripts/build-jupiter2-reference-ram-boot.py)を起動し、
   実機入力の `esos.itb` を使って固定リビジョンのFSBLとU-Bootをビルドします。
3. OpenSBIのELFをBINに再変換して、組み込むBINと一致することを確認します。
   ELFの `_fw_start` と `_fw_end` から静的領域を求め、生成したU-Boot FITの
   DTBから有効hart数とヒープ設定を読みます。OpenSBIのスタック、ヒープ、
   起動時の一時スタックを考慮し、実行時の範囲を覆う2の累乗に切り上げます。
4. 生成されたSPL用ビルド設定の `CONFIG_FASTBOOT_BUF_SIZE` を読みます。
   既定の固定ソースでは512 MiBです。対応する実機SPLのFastboot採取ログを渡すと、
   そこに記録された上限を使います。生成SPLの設定より大きい値は拒否します。
5. 統合FITを作り、ロード範囲の重複とFIT全体の転送サイズを検査します。
   算出内訳、使用した値、入力のハッシュは `records/build-manifest.json`、
   ビルドログは `records/build.log` に残ります。

### 採取したFastboot上限を使う例

[READMEの実機情報採取手順](../../README-ja.md#capture-save)で
保存した `spl-fastboot.log` を使います。

```bash
CAPTURE_ID=20261124-165032  # 実機で採取したIDに置き換える
CAPTURE_DIR="$PWD/hardware/jupiter2/captures/$CAPTURE_ID"
OUT_RAM_BOOT="$PWD/work/jupiter2-ram-boot/keystone-capture-$(date +%Y%m%d-%H%M%S)"
FASTBOOT_LOG="$CAPTURE_DIR/spl-fastboot.log" \
  JOBS=20 bash scripts/build-jupiter2-ram-boot.sh "$OUT_RAM_BOOT"
```

<a id="ram-boot-variables"></a>
### RAM起動用の設定変数

`OUT_RAM_BOOT` は上の実行例で設定するシェル変数です。ビルドスクリプトには
出力先の位置引数として渡します。`export` は不要です。ビルド後は同じシェルの
`OUT_RAM_BOOT` をRAM起動ガイドで引き継ぎ、`REL="$OUT_RAM_BOOT/release"` として使います。
以下の環境変数でビルド設定を上書きできます。

| 変数 | 既定値と用途 |
| --- | --- |
| `CROSS_COMPILE` | `riscv64-linux-gnu-`。K3ツールチェーンの接頭辞 |
| `JOBS` | `nproc`。ビルドの並列数 |
| `K3_BUILD_DIR` | `.build-k3`。OpenSBIのビルド出力先 |
| `ESOS_ITB` | `hardware/jupiter2/vendor/esos.itb`。対象実機に対応するESOS FIT |
| `ESOS_CONFIGURATION` | `hardware/jupiter2/vendor-fit.json` の `esos_configuration`（現在は `conf_dual`）。別のESOS構成を使う場合に上書き |
| `FASTBOOT_LOG` | 未指定時は生成SPLの設定を使う。指定時は対象SPLの `getvar` 採取ログ |

### 販売元OpenSBIで基準起動用のイメージを作る

販売元の `fw_dynamic.itb` から `hardware/jupiter2/vendor/fw_dynamic.bin` を抽出します。
[販売元OpenSBIの抽出手順](jupiter2-ram-boot-procedure.md)を参照してください。

```bash
sudo apt-get update
sudo apt-get install git build-essential python3 python3-dev python3-setuptools \
  bison flex swig libssl-dev libgnutls28-dev libncurses-dev \
  device-tree-compiler u-boot-tools lzop openssl bc fastboot
```

K3用RISC-V GCCを別途導入してPATHへ追加する。以下のprefixは今回の例で、導入した実名に合わせる。

```bash
export CROSS_COMPILE=riscv64-linux-gnu-
"${CROSS_COMPILE}gcc" --version

# 今回のSPLで実測したUSB転送上限。NORのopensbi区画容量ではない。
SPL_DOWNLOAD_BYTES=0x20000000
# 今回の販売元版で使用した実行時予約領域。別ビルドではBSS/heap/stack等も確認する。
VENDOR_SBI_RESERVE_BYTES=0x00100000
OUT_RAM_BOOT="$PWD/work/jupiter2-ram-boot/reference-vendor-$(date +%Y%m%d-%H%M%S)"

python3 scripts/build-jupiter2-reference-ram-boot.py \
  --opensbi-bin hardware/jupiter2/vendor/fw_dynamic.bin \
  --esos-itb hardware/jupiter2/vendor/esos.itb \
  --esos-configuration conf_dual \
  --variant vendor \
  --opensbi-reserve-bytes "$VENDOR_SBI_RESERVE_BYTES" \
  --max-download-bytes "$SPL_DOWNLOAD_BYTES" \
  --cross-compile "$CROSS_COMPILE" \
  --output "$OUT_RAM_BOOT"

```

生成先は `$OUT_RAM_BOOT/release/images/` で、ファイルは `FSBL.bin` と
`ram-boot-vendor.itb` です。

### 1.2 OP-TEE入り構成の共通準備

標準のKeystone＋OP-TEE構成ではMeasured Bootが既定で有効です。未設定の
`JUPITER2_MEASURED_BOOT` はCore、fTPM TA、FITの各手順で `1` として扱います。
OP-TEEのみの構成では、Coreのビルド前に `export JUPITER2_MEASURED_BOOT=0` を実行し、
TAとFITの生成まで同じ設定を引き継ぎます。設定の詳細は[READMEの3.10節](../../README-ja.md#measured-boot)を参照してください。

OP-TEEのみの場合は **1.2 → 1.3 → 1.5**、Keystone＋OP-TEEの場合は **1.2 → 1.4 → 1.5** の順にビルドします。
第1.6節は実機への配置と起動確認の段階で実施します。READMEの3.7節から進めている場合は、
ここでは第1.6節を省略し、標準構成では通常bundleを作成してから[READMEの第4章](../../README-ja.md#phase-deploy)へ進みます。

固定コミットのSpacemiT版OP-TEEをK3向けにクロスビルドします。下の例は
eFuse未書き込みのPico-ITX実機向けの評価用ビルドです。開発用HUKを許可し、
RPMBを無効にします。開発用HUKは公開値に基づくため、製品の鍵保護には使用できません。
Coreのログレベルを2に設定し、起動情報とエラーを残しながらUARTのシステムコールトレースを抑えます。
[実機でのfTPM動作結果](milkv-jupiter2-stack-install.md#pico-itx-ftpm-pass)

```bash
OPTEE_WORK="$PWD/.build-k3/optee-hardware"
OPTEE_SRC="$OPTEE_WORK/optee_os"
OPTEE_OUT="$OPTEE_WORK/out-huk-dev"
OPTEE_PATCHES=("$PWD/patches/optee/"{k3-map-efuse-clock-registers,k3-private-boot-dtb}.patch)
OPTEE_ARGS=()
if [[ "${JUPITER2_MEASURED_BOOT:-1}" == 1 ]]; then
    OPTEE_SRC="$OPTEE_WORK/optee_os-measured"
    OPTEE_OUT="$OPTEE_WORK/out-huk-dev-measured"
    OPTEE_PATCHES+=("$PWD/patches/optee/"{k3-tpm-event-log-address,k3-tpm-fixed-event-log,k3-tpm-event-log-no-writable-alias,k3-tpm-linux-boot-events}.patch)
    OPTEE_ARGS=(CFG_CORE_TPM_EVENT_LOG=y CFG_K3_FSBL_EVENT_LOG=y)
fi
OPTEE_REV=2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59
mkdir -p "$OPTEE_WORK"
if [ ! -e "$OPTEE_SRC" ]; then
    git clone https://github.com/spacemit-com/optee_os.git "$OPTEE_SRC"
    git -C "$OPTEE_SRC" checkout --detach "$OPTEE_REV"
fi
(
  set -e
  test "$(git -C "$OPTEE_SRC" rev-parse HEAD)" = "$OPTEE_REV"
  bash scripts/apply-jupiter2-patch-stack.sh "$OPTEE_SRC" "${OPTEE_PATCHES[@]}"
  make -C "$OPTEE_SRC" -j20 O="$OPTEE_OUT" ARCH=riscv PLATFORM=k3 \
    CROSS_COMPILE="$CROSS_COMPILE" CROSS_COMPILE_core="$CROSS_COMPILE" \
    CROSS_COMPILE_ta_rv64="$CROSS_COMPILE" \
    CFG_TEE_CORE_NB_CORE=16 CFG_NUM_THREADS=16 CFG_K3_PRIVATE_BOOT_DTB=y \
    CFG_TEE_CORE_LOG_LEVEL=2 \
    CFG_K3_EFUSE=y CFG_K3_HUK_ALLOW_UNFUSED=y CFG_K3_IOPMP=y CFG_K3_PRNG=y \
    CFG_MMP_RTC=y CFG_TE200_CRYPTO_DRIVER=y CFG_REE_FS=y CFG_REE_FS_TA=y CFG_RPMB_FS=n \
    "${OPTEE_ARGS[@]}"
)

TEE_BIN="$OPTEE_OUT/core/tee.bin"
TEE_ELF="$OPTEE_OUT/core/tee.elf"
test -s "$TEE_BIN"
"${CROSS_COMPILE}readelf" -h -l "$TEE_ELF"
```

#### Linux IMAとfTPMを同じ構成に含める

1.3節と1.4節のどちらを選ぶ場合も、OP-TEE Coreに加えてLinux IMAとfTPMを同じ起動構成に含めます。
Coreのビルド後、以下の順に続けます。

1. [標準のK3 Linux Imageとモジュールをビルド](#linux-kernel-build)します。
   生成した `.build-k3/linux/.config` に以下の設定が揃っていることを確認します。

   ```text
   CONFIG_TEE=y
   CONFIG_OPTEE=y
   CONFIG_RISCV_SBI_MPXY_MBOX=y
   CONFIG_TCG_TPM=y
   CONFIG_TCG_FTPM_TEE=m
   CONFIG_SECURITYFS=y
   CONFIG_BINFMT_SCRIPT=y
   CONFIG_INTEGRITY=y
   CONFIG_IMA=y
   CONFIG_IMA_DEFAULT_TEMPLATE="ima-ng"
   CONFIG_IMA_DEFAULT_HASH="sha256"
   CONFIG_IMA_MEASURE_PCR_IDX=10
   ```

2. FITに入れるCoreと同じビルドのRV64 dev kitで、[実機用の署名済みfTPM TAと
   `tee-supplicant` をビルド](#hardware-ftpm-build)します。
3. 1.3節または1.4節でOpenSBIを用意し、[1.5節](#optee-fit-build)で同梱FITと
   `microsoft,ftpm` 入りのLinux用DTBを作ります。
4. 実機で、同じLinuxビルドのImageとモジュールを配置し、[Bianbuの組み込み手順](jupiter2-ftpm-ima-bianbu.md)
   に従って、TAと `tee-supplicant` を収めたinitramfsを作ります。起動引数に
   `ima_ftpm=1 ima_hash=sha256` を追加して、IMA初期化前にfTPMを登録します。
   実機ではIMA測定ログとSHA-256バンクのPCR 10を照合します。


### 1.3 OP-TEEのみ

Keystone SMを含まないOpenSBIを `opensbi/` の `k3_defconfig` で作ります。
Linuxを更新する場合は共通のビルド手順で用意します。1.2節と同じシェルで `TEE_BIN` を引き継ぎます。
[Linuxカーネルのビルド](#linux-kernel-build)

```bash
SBI_OUT="$PWD/.build-k3/firmware/build-opensbi-k3-optee"
make -C opensbi -j20 O="$SBI_OUT" PLATFORM=generic \
  PLATFORM_DEFCONFIG=k3_defconfig CROSS_COMPILE="$CROSS_COMPILE"
SBI="$SBI_OUT/platform/generic/firmware/fw_dynamic"
OUT_RAM_BOOT="$PWD/work/jupiter2-ram-boot/optee-only-$(date +%Y%m%d-%H%M%S)"
VARIANT=vendor
```

ビルダーの `vendor` は出力名の種別です。この例では上でビルドしたOpenSBIを指定します。
続けて1.5節でFITを作ります。

### 1.4 KeystoneとOP-TEEを同梱する

**32 GiB Pico-ITX の複数 Enclave 向けビルド**は [EPM 実機手順](jupiter2-epm.md) を参照。
以下の従来構成の `make opensbi` の代わりに `make jupiter2-epm` を使い、
同じ出力の Linux DTB とドライバも更新する。

Keystone SM入りOpenSBIをビルドします。Linuxを更新する場合は共通のビルド手順で、
Linuxと対応するKeystoneドライバを用意します。
先に1.2節で同じビルドの `TEE_BIN` と `TEE_ELF` を作ります。
続く1.5節は `VARIANT=keystone` に対してPico-ITX用の16枠固定配置を指定します。
[Linuxカーネルのビルド](#linux-kernel-build)

```bash
if make opensbi JOBS=20; then
    SBI="$PWD/.build-k3/firmware/build-opensbi-k3-keystone/platform/generic/firmware/fw_dynamic"
    OUT_RAM_BOOT="$PWD/work/jupiter2-ram-boot/keystone-optee-$(date +%Y%m%d-%H%M%S)"
    VARIANT=keystone
else
    printf '%s\n' 'OpenSBIのビルドに失敗しました。第1.5節へ進む前にエラーを確認してください。' >&2
    false
fi
```

このブロックでは Keystone SM と OpenSBI 本体を既定の `-Oz` でビルドし、リンクに `--gc-sections --hash-style=gnu` を使用します。
SM のみ `-Os` に変更する場合は `make opensbi JOBS=20 KEYSTONE_SM_OPT_LEVEL=s` と指定します。
ルートのMakefileが `KEYSTONE_SM_OPT_LEVEL` をexportし、
`scripts/build_keystone_sm.sh` が値を `--opt-level` としてSMのコンパイルに渡します。
実際のSMフラグは `.build-k3/firmware/sm-build-options.json` で確認できます。

実機向けビルドでは、第1.5節が `RW offset 0x80000, runtime 0xfc000, heap 0x30000`
で停止した例があります。実行時サイズは1 MiB以内ですが、書き込み領域が
512 KiB境界から始まるため、自然整列したPMP領域が後半512 KiBとなり、
16枠構成が前提とする先頭からの1 MiB領域に一致しません。
サイズ優先の最適化でコードを縮め、リンカが書き込み開始位置を
`0x40000` に下げられるかを試します。PMP配置と192 KiBのヒープ設定は維持します。
[OpenSBIとKeystone SMの容量削減調査](jupiter2-firmware-size-reduction.md)

Clang/LLD 19.1.7で `-Os` と `-Oz` を別出力先でビルドし、
両方で `_fw_rw_start - _fw_start = 0x80000` を確認しました。
このツールチェーンではSMの最適化指定だけでは境界が下がりませんでした。
実機用FITを生成できた試行の最終フラグは、成功時のビルド記録で確認してください。
採用するELFの書き込み開始位置は次のコマンドで確認できます。

```bash
riscv64-linux-gnu-nm -n "$SBI.elf" | grep -E ' (_fw_start|_fw_rw_start)$'
```

第1.5節だけを再試行する場合は、失敗時のログを保持したまま新しい日時の
`OUT_RAM_BOOT` を指定します。

<a id="optee-fit-build"></a>
### 1.5 OP-TEE入りFITを作る（1.3・1.4共通）

選んだ構成で設定した `SBI`、`OUT_RAM_BOOT`、`VARIANT` と、1.2節の `TEE_BIN`・`TEE_ELF` を同じシェルで引き継ぎます。

OpenSBI側は参照U-BootのPico-ITX用DTBをベースに、ビルド中に
OP-TEEドメイン、Coreと共有メモリの予約、MPXY設定を生成します。
ベースDTBは `records/opensbi-uboot-base.dtb` に保存します。
Pico-ITXの16枠同梱構成では、OpenSBIのヒープを192 KiBに設定して初回の
ドメインコンテキスト確保に必要な管理枠を確保します。192 KiBの修正版はPico-ITX実機で
U-Boot本体のプロンプトに到達しました。続けて同じFITビルドのLinux用DTBでLinuxを一時起動します。
[停止原因と実機の確認結果](keystone-bug-report.md#ksb-098-board-pass) ·
[UFSとLinux起動ファイルの確認](jupiter2-ram-boot-guide.md#coexistence-linux-boot)

実機向けの設定済みDTBやオーバーレイを既に用意している場合は、
それぞれ `--opensbi-dtb` または `--opensbi-overlay` で指定できます。

```bash
(
    set -e
    ESOS_CONFIGURATION=$(python3 -c 'import json, sys; print(json.load(sys.stdin)["esos_configuration"])' \
      < hardware/jupiter2/vendor-fit.json)
    OPTEE_FIT_ARGS=(--optee-bin "$TEE_BIN")
    if [ "$VARIANT" = keystone ]; then
        OPTEE_FIT_ARGS+=(--optee-elf "$TEE_ELF" --pico-itx-pmp16)
    fi
    if [ "${JUPITER2_MEASURED_BOOT:-1}" = 1 ]; then
        test "$VARIANT" = keystone && grep -qx 'CFG_K3_FSBL_EVENT_LOG=y' "$OPTEE_OUT/conf.mk" || {
            printf '%s\n' 'Measured Boot requires the Keystone variant and a matching OP-TEE Core' >&2
            exit 1
        }
        OPTEE_FIT_ARGS+=(--spl-measurement-log)
    fi
    python3 scripts/build-jupiter2-reference-ram-boot.py \
      --opensbi-bin "$SBI.bin" --opensbi-elf "$SBI.elf" \
      --esos-itb hardware/jupiter2/vendor/esos.itb --esos-configuration "$ESOS_CONFIGURATION" \
      "${OPTEE_FIT_ARGS[@]}" --variant "$VARIANT" --cross-compile "$CROSS_COMPILE" \
      --jobs 20 --output "$OUT_RAM_BOOT"

    FIT="ram-boot-$VARIANT.itb"
    dumpimage -l "$OUT_RAM_BOOT/release/images/$FIT"
    fdtget -t s "$OUT_RAM_BOOT/release/images/$FIT" /configurations/conf_11 loadables
    (cd "$OUT_RAM_BOOT/release" && sha256sum -c records/FSBL.bin.sha256 "records/$FIT.sha256")
)
```

一覧に `optee` があり、Coreのロード・エントリアドレスが `0x171000000` で
`tee.elf` の配置と一致することを確認します。同梱構成とKeystoneのみのFITは
同じファイル名になるため、出力ディレクトリで区別してください。

指定したDTBはFITのFDTイメージに格納され、`$OUT_RAM_BOOT/records/opensbi-uboot.dtb` にも保存されます。
ビルダーはOP-TEEエントリアドレスとMPXYのドメイン参照を検証します。
実機のhart構成、メモリ予約、PMP、Linux用DTBの `/firmware/optee` と
MPXYチャネルの対応は別途確認します。
Linux用DTBのMPXY接続は、同じOpenSBI用DTBから生成します。
採取済みのLinux用DTBを入力にします。対象実機で別のDTBを使っている場合は、
`LINUX_DTB` に実際の起動用DTB（例 `k3-pico-itx-keystone.dtb`）を指定します。

```bash
LINUX_DTB="${LINUX_DTB:-$PWD/hardware/jupiter2/captures/20261108-075700/running.dtb}"
LINUX_OPTEE_DTB="$OUT_RAM_BOOT/release/images/k3-pico-itx-keystone-optee.dtb"
python3 scripts/prepare-jupiter2-optee-linux-dtb.py \
  "$OUT_RAM_BOOT/records/opensbi-uboot.dtb" "$LINUX_DTB" "$LINUX_OPTEE_DTB"
fdtget -t s "$LINUX_OPTEE_DTB" /firmware/optee compatible
fdtget -t x "$LINUX_OPTEE_DTB" /firmware/optee mboxes
```

生成処理は、Linux用DTBに `microsoft,ftpm` ノードも組み込みます。
生成したLinux用DTBはUFSへ別名で配置し、U-Bootの `booti` に渡します。
別のメモリ構成を使う場合は、対象実機用に検証したDTBまたはオーバーレイを指定します。

[実機移植計画](jupiter2-optee-ftpm-porting-plan.md) · [同居設計](keystone-optee-coexistence-design.md)

#### 16枠同梱構成のFIT生成検査

1.4節で指定した `VARIANT=keystone` を使うと、上のコマンドが
`--optee-elf "$TEE_ELF" --pico-itx-pmp16` を渡します。ビルダーが同じCoreのELFとBINを
照合し、ELFの `.k3_boot_dtb` から私有DTBのアドレスと容量を取り出します。OpenSBIのELFと
生成DTBから、実行時に確保するスタックとヒープを含めて既存の1 MiB保護範囲に収まるか検査します。
上のLinux用DTB生成で、同じビルドの `records/opensbi-uboot.dtb` を使います。

標準の入力で生成したOpenSBI用DTBの `heap-size` は16進数の `30000` です。

```bash
fdtget -t x "$OUT_RAM_BOOT/records/opensbi-uboot.dtb" /chosen/opensbi-config heap-size
```

FSBL・FIT・Linux用DTBの生成とハッシュ照合をホストで確認しました。実機のUSB RAM起動では、
クロック・リセット仲介と実機I/O・DMAの動作を確認します。
[16枠の実装計画](jupiter2-coexistence-16-pmp-plan.md#枠14の共用と私有dtbの確認) ·
[ホストビルドの記録](../evidence/jupiter2-coexistence-16-pmp/qemu-pmp16.txt)

### 1.6 実機への配置と起動確認

**配置前に開発PCで用意するもの**

- **Keystone入り（OP-TEE同梱を含む）**。ここでいったん[Linux配布bundleの作成](../../README-ja.md#38-usb-ram起動で使うlinux配布bundleを作る)へ進み、
  第1章で用意したLinuxとKeystoneドライバを含む通常bundle
  （`$OUT_NOR_BUNDLE/bundle.tar.gz` と `$OUT_NOR_BUNDLE/bundle.tar.gz.sha256`）を作ります。
  [実機スタック導入手順の第4節](milkv-jupiter2-stack-install.md#4-bundleの転送と事前検査)で
  実機へ転送・展開し、第6節でImageとモジュールを配置してから、この節のUSB RAM起動へ進みます。
- **USB RAM起動**。第1.1節または第1.5節で生成したFSBLと統合FITを使います。
  別の開発PCから転送する場合は、先に[第1.7節](#ram-boot-bundle)で
  `ram-boot-bundle.tar.gz` にまとめます。通常bundleをLinux側の配置にだけ使う場合は、
  SPI NORへの書き込みは不要です。
- **OP-TEEのみ**。同じビルドのImage、モジュール、対応するinitrdと、第1.5節のLinux用DTBを揃えます。

Linuxを更新する場合は、使用中の起動設定と元のファイルを退避した上で、
ビルドした `.build-k3/linux/arch/riscv/boot/Image`、対象のLinux DTB、同一ビルドの
モジュールを実機の起動パーティションとrootfsへ配置します。
Keystone入りの構成では、同じカーネルでビルドしたKeystoneドライバと
`hello`・`hello-native` も配置します。 [Linux・モジュールの配置手順](milkv-jupiter2-stack-install.md)

[RAM起動ガイド](jupiter2-ram-boot-guide.md)に従い、同じビルドの `FSBL.bin` と
選択したFITをUSBでRAMに転送し、UARTでLinuxまでの到達を確認します。
OP-TEE入り構成は、1.5節のLinux用DTBと、早期fTPM登録用のinitramfsを使います。
[initramfsの生成](jupiter2-ftpm-ima-bianbu.md#2-bianbuのinitramfsに早期起動処理を追加する)
手動起動時は実機の起動パーティション、Linux Image、initrd、DTB、rootfsのPARTUUIDを
指定し、各ファイルのロードが成功してから `booti` を実行します。

**OP-TEE入り構成の既定のLinux起動引数**には `ima_ftpm=1 ima_hash=sha256` を含めます。
手動起動では、rootfs指定やコンソール設定とともに次のオプションを `bootargs` に入れます。

```text
setenv bootargs ${bootargs} ima_ftpm=1 ima_hash=sha256
```

起動コマンド生成ツールは、`--dtb` のファイル名が
`k3-pico-itx-keystone-optee.dtb` の場合にこれらを既定で追加します。
別名のOP-TEE用DTBでは `--ima-ftpm` を指定します。
早期fTPM登録を外した復旧起動には `--no-ima-ftpm` を使います。

- **Keystoneのみ**。ドライバを読み込み、`hello` と `hello-native` を実行します。
- **OP-TEEのみ**。UARTでCore、LinuxでOP-TEEドライバの初期化を確認し、対応TAのセッションを開いてコマンドを呼び出します。
- **同梱**。同一Linux起動中に、Keystone EnclaveとOP-TEE TAの両方の処理を確認します。

[Keystoneアプリの実機試験](jupiter2-keystone-app-test.md) · [OP-TEEの検査項目](jupiter2-optee-ftpm-porting-plan.md)

#### Linux IMAとfTPMの連携を確認する

実機のBianbuにログインし、起動引数と、fTPMがIMA初期化前に登録されたことを確認します。
PCRの読み出しには `tpm2-tools` を使います。fTPMが別の番号で登録された場合は各コマンドの番号を合わせます。

```sh
cat /proc/cmdline
sudo dmesg | grep -Ei 'fTPM preparation|TPM-bypass|ftpm-tee'
readlink -f /sys/class/tpm/tpm0/device/driver
sudo head /sys/kernel/security/ima/ascii_runtime_measurements
sudo tpm2_pcrread -T device:/dev/tpmrm0 sha256:10
```

`ima_ftpm=1 ima_hash=sha256`、`fTPM preparation completed before IMA initialization`、
`ftpm-tee`、IMA測定ログの `boot_aggregate` を確認します。`TPM-bypass` が出た場合は
起動時にfTPMを使えていません。

次に、現在のIMAポリシーが測定するファイルを使って、測定前後のPCR 10を比較します。
たとえば試験起動で `ima_policy=tcb` を追加した場合は、通常のrootfsに新しい実行ファイルを用意します。

```sh
probe_dir=$(mktemp -d "$HOME/ima-ftpm.XXXXXX") &&
cp /bin/true "$probe_dir/probe" &&
sudo tpm2_pcrread -T device:/dev/tpmrm0 sha256:10 &&
"$probe_dir/probe" &&
sudo grep -F -- "$probe_dir/probe" /sys/kernel/security/ima/ascii_runtime_measurements &&
sudo tpm2_pcrread -T device:/dev/tpmrm0 sha256:10
```

試験ファイルの測定イベントがPCR 10に記録され、その前後でSHA-256バンクのPCR 10が
更新されたら合格です。通常のBianbu起動での連携は、この手順で実機確認します。
[Pico-ITXの試験用Imageでの結果](jupiter2-ftpm-ima-hardware-test.md#4-pico-itx実機の結果)

<a id="ram-boot-bundle"></a>
### 1.7 BootROMからRAM上で起動するFSBLと統合FITをbundleにする

第1章で作成した参照ビルダーの `$OUT_RAM_BOOT/release` を使います。
Keystoneのみ、OP-TEEのみ、同梱構成のどれでも、同じビルドの
`FSBL.bin` と統合FITを対で包装します。既存のreleaseからも作成できます。
開発PCのリポジトリルートで、ビルド時に設定した `OUT_RAM_BOOT` を引き継いで実行します。

```bash
OUT_RAM_BUNDLE="$OUT_RAM_BOOT/ram-boot-bundle"
python3 scripts/package-jupiter2-ram-boot.py \
  --release "$OUT_RAM_BOOT/release" --output "$OUT_RAM_BUNDLE" &&
  (cd "$OUT_RAM_BUNDLE" && sha256sum -c ram-boot-bundle.tar.gz.sha256)
```

`--output` には新しいディレクトリを指定します。スクリプトは
releaseのマニフェストからFITを選び、FSBLとFITのSHA-256を確認します。
アーカイブと同じ内容の `release/` も出力します。

```text
$OUT_RAM_BUNDLE/
├── ram-boot-bundle.tar.gz
├── ram-boot-bundle.tar.gz.sha256
└── release/
    ├── images/
    │   ├── FSBL.bin
    │   └── ram-boot-keystone.itb または ram-boot-vendor.itb
    ├── README-RAM-BOOT.md
    ├── records/
    └── tools/ram-boot.py
```

第1.5節で生成した `images/k3-pico-itx-keystone-optee.dtb` が入力releaseに
ある場合は、そのDTBとSHA-256も同梱します。BootROMへの転送には
`FSBL.bin` を、SPLへの転送には統合FITを使います。Linux用DTBはUFSの
bootfsへ配置し、Linux起動時に指定します。

別の開発PCからUSB転送する場合は、`ram-boot-bundle.tar.gz` と
`ram-boot-bundle.tar.gz.sha256` を空のディレクトリにコピーします。
そのディレクトリで、照合・展開・転送前の確認を行います。

```bash
(
    set -eu
    sha256sum -c ram-boot-bundle.tar.gz.sha256
    test ! -e release && test ! -L release || exit 1
    tar -xzf ram-boot-bundle.tar.gz
    cd release
    sha256sum -c records/host-tools.sha256
    python3 tools/ram-boot.py --phase fsbl --dry-run
)
```

実機への転送は、展開した `release/` の `README-RAM-BOOT.md` に従います。
生成直後の `$OUT_RAM_BUNDLE/release` も同じ手順で使えます。
Linux側の配置と、USB RAM起動後の起動確認は第1.6節に従います。
Keystone入りのLinux側のファイルは、第2章の通常bundleから配置します。
[実機への配置と起動確認](#16-実機への配置と起動確認) ·
[通常bundleの作成](#nor-bundle) ·
[USB RAM起動ガイド](jupiter2-ram-boot-guide.md)

<a id="nor-bundle"></a>
## 2. NOR導入用のbundle

`CAPACITY` は対象実機のSPI NOR上の `opensbi` 区画の容量（バイト）です。
開発PCのリポジトリルートで、以下のどちらか一方を実行します。

**採取したJSONから設定する場合**

[READMEの第2.3節](../../README-ja.md#capture-nor)に従って対象実機から `jupiter2-nor-capacity.json` を採取し、開発PCへコピーします。実際の採取ディレクトリ名を `CAPTURE_ID` に指定します。

```bash
CAPTURE_ID='対象実機から採取したディレクトリの名前'
CAPACITY=$(python3 -c 'import json, sys; print(json.load(sys.stdin)["capacity_bytes"])' \
  < "hardware/jupiter2/captures/$CAPTURE_ID/jupiter2-nor-capacity.json") &&
printf 'OpenSBI NOR区画容量: %s bytes\n' "$CAPACITY"
```

**今回の実測値を直接指定する場合**

対象実機の `mtd5` の `opensbi` 区画が、今回の実測と同じ `0x60000`（393216バイト、384 KiB）であることを確認済みなら、次のように設定できます。

```bash
CAPACITY=393216
printf 'OpenSBI NOR区画容量: %s bytes\n' "$CAPACITY"
```

設定後、同じ端末で下のbundle作成コマンドを実行します。
SPL Fastbootの `max-download-size` はUSB RAM転送の上限です。

共通のビルド手順でLinuxとKeystoneドライバを用意し、容量を指定してbundleを作ります。
作成済みのLinuxを使う場合は、共通手順の設定確認で対象のビルドを照合します。
同じ構成のOpenSBIがビルド済みの場合は `make opensbi JOBS=20` の行を省略できます。
[Linuxカーネルのビルド](#linux-kernel-build)

```bash
OUT_NOR_BUNDLE="$PWD/work/jupiter2-release-$(date +%Y%m%d-%H%M%S)"
(
    set -eu
    python3 scripts/check-jupiter2-install-capacity.py \
      --capacity-bytes "${CAPACITY:?先に実機のNOR区画容量を設定してください}"
    make opensbi JOBS=20
    python3 scripts/build-jupiter2-install-image.py --capacity-bytes "$CAPACITY" --output "$OUT_NOR_BUNDLE"
    cd "$OUT_NOR_BUNDLE"
    sha256sum -c bundle.tar.gz.sha256
)
```

生成物は、開発PCで上のコマンドの `OUT_NOR_BUNDLE` に指定したディレクトリの下にあります。
コマンド例では、リポジトリ直下の `work/jupiter2-release-<日時>/` です。

| パス | 内容 |
| --- | --- |
| `$OUT_NOR_BUNDLE/bundle/firmware/fw_dynamic.itb` | OpenSBIのFIT |
| `$OUT_NOR_BUNDLE/bundle.tar.gz` | Linux Image・モジュール・Keystoneアプリなどを含む通常bundle |
| `$OUT_NOR_BUNDLE/bundle.tar.gz.sha256` | 通常bundleのSHA-256照合ファイル |

包装時に最終ITB全体が対象NOR区画に収まるか、
Linux Imageとドライバが対応するかを検査します。
実機へ転送するのは `$OUT_NOR_BUNDLE/bundle.tar.gz` と `$OUT_NOR_BUNDLE/bundle.tar.gz.sha256` です。
展開後の事前検査、Linuxの配置とinitrd生成、起動確認は実機導入手順に従います。
[bundleの転送と事前検査](milkv-jupiter2-stack-install.md#4-bundleの転送と事前検査) ·
[実機へのImage・モジュール配置とinitrd生成](milkv-jupiter2-stack-install.md#6-新linuxとアプリを追加配置する)

<a id="nor-firmware-only"></a>
### OpenSBIのFITだけを包装する場合

レビュー済みのOpenSBIがビルド済みで、FITだけを配布する場合は、
対象実機から測定した同じ`CAPACITY`と、新しい出力先を指定します。

```bash
OUT_NOR_FIRMWARE="$PWD/work/jupiter2-firmware-$(date +%Y%m%d-%H%M%S)"
python3 scripts/build-jupiter2-install-image.py --firmware-only \
  --capacity-bytes "${CAPACITY:?先に実機のNOR区画容量を設定してください}" --output "$OUT_NOR_FIRMWARE" &&
  (cd "$OUT_NOR_FIRMWARE" && sha256sum -c bundle.tar.gz.sha256)
```

別途確認したBINを使う場合は、`--firmware-bin /absolute/path/fw_dynamic.bin`を追加します。
この配布物にはFIT、検証・操作用ツールと文書が含まれます。
[OpenSBIの更新・復旧手順](milkv-jupiter2-opensbi-replacement.md)

USB RAM起動で使うFSBLと統合FITを配布する場合は、第1.7節でbundleを作ります。
[BootROM用FSBLと統合FITの包装手順](#ram-boot-bundle)
