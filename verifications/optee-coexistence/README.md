# OP-TEE・Keystone同居ゲスト試験

同じLinuxプロセスから検証用TAを呼び、Keystoneの既存
[`hello-native`](../../samples/hello-native/) を16回create/run/destroyする。
各回のOCALL中にもTAを呼び、TA応答を検証してからEnclaveを再開する。
すべての検査が成功した場合、16回のEnclave実行と33回のTA呼出しを表示する。

## ビルド

検証用TAを組み込んだOP-TEE Coreは、リポジトリのルートで次のようにビルドする。
ビルド環境にはRV64クロスコンパイラとPythonの `pyelftools` が必要。

```sh
make optee-coexist JOBS=20 CROSS_COMPILE=riscv64-linux-gnu-
```

出力は `.build-k3/optee-coexist/out/core/tee.elf` と、
`.build-k3/optee-coexist/client/usr/` のRV64用 `libteec.a` およびヘッダー。
`.build-k3/optee-coexist/optee_os` が存在する場合は、指定コミットを確認して再利用する。

現行Jupiter2のKeystone SDKとRV64向けOP-TEE TA dev kitを用意する。
`OPTEE_CLIENT_OUT` はRV64向けの `include/tee_client_api.h` と
`lib/libteec.so` を含むディレクトリ。

```sh
make -C verifications/optee-coexistence \
    CROSS_COMPILE=riscv64-linux-gnu- \
    SDK_DIR=/path/to/sdk-install \
    OPTEE_CLIENT_OUT=/path/to/optee-client/usr \
    TA_DEV_KIT_DIR=/path/to/optee-build/export-ta_rv64
```

`build/optee-coexistence` と
`build/ta/c25c295d-8af1-44f7-9f0e-657c39bc22ad.ta` を生成する。
TAはゲストのOP-TEEが信頼する評価用署名鍵でビルドする。

## K3 QEMUゲストでの実行

KeystoneとOP-TEEを起動した同居構成のゲストにテストバイナリを配置する。
`libteec` と `tee-supplicant` を配置してサービスを起動し、署名済みTAを
supplicantのTA検索先（例 `/lib/optee_armtz`）へ配置する。Keystoneの
`hello-native`、`eyrie-rt`、`loader.bin` は同じビルドの成果物を使う。
両ドライバーへアクセスできるユーザーでゲスト内から実行する。

```sh
./optee-coexistence ./hello-native ./eyrie-rt ./loader.bin
```

合格時の出力は `PASS: 16 enclave runs, 33 TA calls including OCALL`。
複数hart試験では、逐次試験の合格後、オンラインhartを選んで
`taskset -c` で別々のhartに割り当てた複数のプロセスを同時に実行し、
各プロセスの終了コードと出力を確認する。

この試験の範囲はTA呼出し、OCALLで中断したEnclaveの復帰、資源の解放。
PMPの隔離や遷移時の故障試験は
[同居設計の受入試験](../../doc/ja/keystone-optee-coexistence-design.md#7-受入試験)で扱う。

## K3 QEMUでの16枠PMP試験

リポジトリのルートでファームウェアをビルドし、インストール済みの同居試験用の入力を更新する。
`make optee-coexist-test` は `dtc` と `fdtoverlay` を使い、通常の `boot.dtb` に加えて
`boot-pmp16.dtb` を生成する。後者はLinuxの割当対象外にした3ページを保護する規則を加え、
通常枠を13個使う。同居時は枠15を共用し、枠13と14をEPMとUTMに使う。

```sh
WORK=.build-k3/optee-coexist
python3 verifications/crypto/run-qemu.py --sstc on \
    --optee-coexistence "$WORK/out/core/tee.elf" "$WORK/boot-pmp16.dtb" "$WORK/coexist.cpio" \
    --optee-pmp16
```

`--optee-pmp16` の既定は `mixed`。QEMUのhart 0–7は16枠、hart 8–15は32枠で、粒度は全hartで4 KiB。
`--optee-pmp16 uniform16` では4 KiB粒度の16枠を全hartに設定する。
同居ケースでは、全16 hartの起動時CSR、Linux・OP-TEE・Enclaveの実行時CSR、Enclaveの16枠使用、
上位枠の無効、Enclave実行16回とTA呼び出し33回、正常電源断を確認する。
UARTは `verifications/crypto/results/optee-coexistence.log`、状態ごとの最大枠数は同じ場所の
`manifest.json` に保存する。[QEMUの試験結果](../../doc/evidence/jupiter2-coexistence-16-pmp/qemu-pmp16.txt)

### GEUのアドレス切替

`make optee-coexist-test` は `boot-pmp16-geu.dtb` も生成する。LinuxではGEUを含む
`0xf0700000` の16 KiBを拒否し、OP-TEEでは同じ枠を `0xf0702000` の4 KiBのRWに切り替える。
組み合わせはOpenSBIのK3用コードで定義する。DTBで宣言した各ドメインの領域を起動時に照合する。

```sh
WORK=.build-k3/optee-coexist
python3 verifications/crypto/run-qemu.py --sstc on \
    --optee-coexistence "$WORK/out/core/tee.elf" "$WORK/boot-pmp16-geu.dtb" "$WORK/coexist.cpio" \
    --optee-pmp16 mixed --optee-pmp16-geu
```

一律16枠の場合は `--optee-pmp16 uniform16` を指定する。通常の16枠試験の合格条件に加え、
全16 hartの初期値と、Linux起動後に同じhartでOP-TEEへ切り替えてLinuxへ復帰したときの
アドレス・サイズ・権限を、UARTの `retarget CSR` 行から確認する。
`manifest.json` の `geu_pmp` に枠番号と往復を確認したhartを記録する。
[配置の方針](../../doc/ja/jupiter2-coexistence-16-pmp-plan.md#状態別pmpアドレスの定義先)

### 枠14のDCIUとUTMの切替

`make optee-coexist-test` で生成した `boot-pmp16-utm.dtb` は、GEU枠の切替に加えて、
Linuxでは枠14で `0xd8440000` から64 KiBのDCIU窓を拒否する。OP-TEEでは枠14を無効にし、
Enclaveの実行中はそのEnclaveのUTMをRWにする。

```sh
WORK=.build-k3/optee-coexist
python3 verifications/crypto/run-qemu.py --sstc on \
    --optee-coexistence "$WORK/out/core/tee.elf" "$WORK/boot-pmp16-utm.dtb" "$WORK/coexist.cpio" \
    --optee-pmp16 mixed --optee-pmp16-geu --optee-pmp16-utm
```

`--optee-pmp16 uniform16` は全hartを16枠にする。試験では全16 hartの起動時CSRと、OP-TEE・
EnclaveからLinuxに戻った際の枠14を読み戻す。`manifest.json` の `utm_pmp` に往復を確認したhartを
記録する。検査範囲はCPU側のPMPで、実機DCIUのI/Oは後続工程で確認する。
[試験結果](../../doc/evidence/jupiter2-coexistence-16-pmp/qemu-pmp16.txt)

## K3 QEMUでのS-mode引き渡し試験

Linuxの代わりに小さなRV64ペイロードを使い、OpenSBIとKeystone SMの
初期化後に `untrusted-domain` のS-modeへ制御が渡ることを確認する。

```sh
riscv64-linux-gnu-gcc -nostdlib -static -no-pie -Wl,-Ttext=0x102200000 \
    -o entry.elf verifications/optee-coexistence/smode-handoff.S
riscv64-linux-gnu-objcopy -O binary -j .text entry.elf entry.bin
qemu-system-riscv64 -M jupiter2 \
    -cpu rva23s64,k3-pmacfg=true,pmp=true,num-pmp-regions=16,pmp-granularity=16 \
    -smp 16 -m 2G -display none -monitor none -serial stdio \
    -dtb boot.dtb -bios fw_dynamic.bin -kernel entry.bin \
    -device loader,file=tee.elf
```

`boot.dtb` は同居用DTB生成ツールの出力で、Linux側ドメインの開始アドレスを
固定しない構成を使う。UARTで `Boot HART Domain : untrusted-domain`、
`SM initialized`、`K3: S-mode handoff reached` を確認する。
ペイロードは出力後に待機する。QEMUを終了してログを保存する。
試験範囲はファームウェアからの初回引き渡しまで。

## K3 QEMUでのLinux引き渡し試験

カーネルからユーザー空間までの到達を確認するには、上記QEMUコマンドの
`-kernel entry.bin` を `-kernel Image` に変更し、
`-initrd initramfs.cpio -append 'console=ttyS0,115200 earlycon=sbi rdinit=/init'`
を加える。initramfsは以下のように作成できる。`gen_init_cpio` は
Linuxビルドディレクトリの `usr/gen_init_cpio` を使う。

```sh
riscv64-linux-gnu-gcc -static -O2 -Wall -Wextra -o linux-boot-init \
    verifications/optee-coexistence/linux-boot-init.c
cat > initramfs.list <<EOF_LIST
dir /dev 0755 0 0
nod /dev/console 0600 0 0 c 5 1
dir /proc 0555 0 0
dir /sys 0555 0 0
file /init ./linux-boot-init 0755 0 0
EOF_LIST
gen_init_cpio initramfs.list > initramfs.cpio
```

UARTの `K3 Linux userspace reached` とオンラインCPU数を記録する。
LinuxとKeystone SMの起動確認を対象とする。Enclaveの実行やOP-TEEへの
通信は同居ゲスト試験で確認する。

## K3 QEMUでのOP-TEE単独16 hart試験

通常K3 OpenSBIでOP-TEE Coreを先に起動し、Linuxへ引き渡す試験構成を使う。
OP-TEEは `CFG_TEE_CORE_NB_CORE=16 CFG_NUM_THREADS=16` とし、検証用TAを
`EARLY_TA_PATHS` で組み込む。DTBでは全16 hartを有効にし、MPXYのチャネル
`0x1000`〜`0x100f` を設定する。`opensbi,config` の `heap-size` は
`<0x40000>` とする。eFuseモデルとドメインMMIOの条件は
[移植計画](../../doc/ja/jupiter2-optee-ftpm-porting-plan.md)を参照。

`optee-16-hart-init.c` をRV64向け `libteec.a` に静的リンクし、
上記のinitramfs手順で `/init` に配置する。カーネルは
`CONFIG_TEE=y`、`CONFIG_OPTEE=y`、`CONFIG_RISCV_SBI_MPXY_MBOX=y` を使う。
起動引数には `earlycon=sbi keep_bootcon printk.devkmsg=on rdinit=/init`
を指定する。QEMUは `-accel tcg,thread=multi` で実行する。
テストはCPUごとに子プロセスを生成し、パイプで一斉に解放する。
各子はCPUへ固定し、異なる入力でTA応答を検査する。
UARTの `PASS: parallel OP-TEE TA calls on all 16 CPUs` は全子プロセスが
成功したときに出力される。OP-TEEのログと混在して個別の行が分割される場合がある。

## Keystoneの統合試験に同居試験を追加

リポジトリのルートで実行する。既定の
`.build-k3/optee-coexist/client/usr/` にRV64向け `libteec.a` やヘッダーが
なければ、`make optee-coexist` が固定コミットの `optee_client` を取得してビルドする。
初回取得にはGitHubへのアクセスが必要。
別の場所にある場合は `make optee-coexist-test OPTEE_CLIENT_OUT=実際のパス` を使う。
`dtc` とRV64クロスコンパイラが必要。
[設定変数の一覧](../../doc/ja/make-build-install.md#設定変数)

```sh
make build JOBS=20
make install
make optee-coexist JOBS=20
make optee-coexist-test

WORK=.build-k3/optee-coexist
python3 verifications/crypto/run-qemu.py --all --sstc on \
    --optee-coexistence "$WORK/out/core/tee.elf" "$WORK/boot.dtb" "$WORK/coexist.cpio"
```

準備スクリプトは [同居用DTS](boot.dts) から `boot.dtb` をコンパイルし、
起動するLinuxと同じビルドのKeystoneドライバ、検証バイナリ、Enclave一式、
`/init` を `coexist.cpio` にまとめる。Coreのビルドスクリプトは検証用TAを
Coreに組み込む。試験は16 hart、2 GiB、WTM有効の別QEMUゲストで実行する。

合格にはLinuxが16 CPUを起動し、`PASS: 16 enclave runs, 33 TA calls including OCALL`
を出力して正常に電源断することが必要。結果は
`verifications/crypto/results/manifest.json` と `optee-coexistence.log` に保存する。
この試験はOP-TEEのTA呼出しとKeystoneの同居を対象とする。
fTPM、IMA、全16 CPUでのTA並行呼出しにはそれぞれの試験を使う。
