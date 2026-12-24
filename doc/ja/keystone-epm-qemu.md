# Keystone EPM の K3 QEMU 再現試験

[設計書 §5.0](keystone-epm-pool.md) の現行版を対象とする。
[試験手順](../../verifications/epm-pool/README.md) の基準は Jupiter2 c9381ae。
**現行版の制約を 2 通り再現した。** R2 は A の生存中に B の生成が失敗する。
R3・R4 は他の Enclave がなくても TLS 用の 1 個目が失敗する。
両者とも EPM の物理メモリ確保後に SM が拒否した。

## 現行版の結果一覧

Jupiter2 f6e6de4a の試験用 init と run.py を使用。混在は 16/32 枠、均一は全 hart 16 枠。
全 8 起動で [IMA 検証](../../scripts/tests/jupiter2-ftpm-ima-verify.py) の early モードを実行し、
16 CPU 起動、fTPM 準備、プローブの SHA-256、PCR 10 の拡張と電源断を照合した。
「一致」は現行版の再現条件との一致で、プール実装後の合格ではない。

| UART | 期待値 | 実測 | 判定 |
|---|---|---|---|
| [混在 R1](../evidence/keystone-epm-qemu/mixed-R1.txt) | 逐次成功 | A、B とも 0x123800000、各 4 MiB | 一致 |
| [均一 R1](../evidence/keystone-epm-qemu/uniform16-R1.txt) | 逐次成功 | A、B とも 0x105400000、各 4 MiB | 一致 |
| [混在 R2](../evidence/keystone-epm-qemu/mixed-R2.txt) | 同時保持時のみ B 拒否 | A 0x105000000、B 0x123400000、B 再試行 0x105000000 成功 | 一致 |
| [均一 R2](../evidence/keystone-epm-qemu/uniform16-R2.txt) | 同時保持時のみ B 拒否 | A 0x123800000、B 0x123400000、B 再試行 0x123800000 成功 | 一致 |
| [混在 R3](../evidence/keystone-epm-qemu/mixed-R3.txt) | TLS 単体拒否 | SM 100023 → SBI 100003、TLS init=3 | 一致 |
| [均一 R3](../evidence/keystone-epm-qemu/uniform16-R3.txt) | TLS 単体拒否 | SM 100023 → SBI 100003、TLS init=3 | 一致 |
| [混在 R4](../evidence/keystone-epm-qemu/mixed-R4.txt) | サーバ生成拒否 | ptapi_create failed (3)、クライアント未起動 | 一致 |
| [均一 R4](../evidence/keystone-epm-qemu/uniform16-R4.txt) | サーバ生成拒否 | ptapi_create failed (3)、クライアント未起動 | 一致 |

R1 は A と B を順番に破棄するため同じアドレスを再利用できる。
R2 では A の FINALIZED 後、B が別の 4 MiB を確保した段階で SM 100023、SBI 100003。
A の実行と破棄後には B の生成、実行、破棄が成功した。成功した各実行で OCALL 8 往復を確認した。
UTM ガード有効時に get_free_reg_idx は枠 14 を除外する。A が枠 13 を占有する間、
B の NAPOT 用に使える枠はない。これは同時保持の試験であり、別 hart の同時実行や
メモリ分離の検証は含まない。

## 準備段階で確認したこと

- 一時チェックアウトを RAM ディスクに移し、通常ディスクの空きを 0 から 352 MiB に回復した。
- QEMU 11.1.3 の riscv64-softmmu を TCG とシステム libfdt でビルドした。
  sparse checkout には qemu に加え keystone/sdk/include/shared/k3_rng_regs.h が必要。
  実行ファイルの SHA-256 は 64fbf2f9a11367154afa2b3cdf7f79132a642b299e4ee0718a3f8f761077a27e。
- SM 診断を有効にした OpenSBI の fw_dynamic.bin は 270,520 bytes。
  EPM と UTM の割り当てエラーを区別する。
- Linux は scripts/tests/jupiter2-ftpm-ima.config と同ディレクトリの IMA パッチを使用する。
  元の設定では NET が無効のため、TLS 用に NET と INET を有効にしてビルドを開始した。
  ホストで flex が呼ぶ m4 も必要。

```text
$ qemu-system-riscv64 -machine help | grep jupiter2
jupiter2             Milk-V Jupiter 2 K3-derived partial machine (NOT SoC-compatible)
```

## 入力と判定条件

| 試験 | 入力 | 確認する事項 |
|---|---|---|
| R1 | 小型 EApp、追加 2 MiB | A と B の単独実行、4 MiB 整列と破棄 |
| R2 | R1 と同じ | A の FINALIZE 後に B を生成し、A の実行と B の単独再試行を確認 |
| R3 | TLS EApp、追加 48 MiB | DMA/CMA の確保量、SM の拒否位置と内部エラー |
| R4 | 再起動後、1,024 bytes × 100 往復 | サーバ生成、Listening、クライアントの到達段階 |

今回の TLS 入力は EApp 3,555,336、Eyrie 127,320、loader 41,008 bytes。
SDK の整数除算に従い各ファイルのページ数を切り捨て、管理用 16 ページと
追加 12,288 ページを加えると 13,213 ページ（54,120,448 bytes）となる。
これは要求量の計算値。以前の実機で観測した 54,185,984 bytes とは 16 ページ異なる。

共存ゲストで OP-TEE、fTPM、IMA と PMP の構成を確認してから試験する。
Linux の SBI 100003 だけで枠不足と結論しない。SM の割り当て結果と照合する。

## 共存ゲストの起動確認

Linux 6.18.3、Keystone ドライバ、OP-TEE、fTPM TA、tee-supplicant を構築した。
既存の fTPM 試験は IMA の確認後に電源断する。EPM 試験用ビルドでは
IMA 成功後にドライバをロードし、指定した 1 件を実行してから電源断する。
R3 はネットワーク不要、R4 は lo を有効にする。
混在構成で起動した OpenSBI から次の UART 出力を取得した。

```text
[K3-PMP] root plan regular=13 opensbi-mask=0x9fff keystone-mask=0x6000 free=2
```

## R3・R4 の実行障害と修正

試験コード 597577fc の初回 R3 では fTPM 準備が成功しても PCR 10 の値が変わらず、
IMA_GUEST_RESULT=1 で終了した。CONFIG_TMPFS=y の初期ファイルシステムは
ramfs 限定の IMA ポリシーと一致しなかった。rootfstype=ramfs を指定すると
/ima-probe の測定と PCR 更新に成功し、次に /dev/console の open が ENODEV で失敗した。
SBI earlycon への出力には IMA 用に開いた /dev/kmsg を引き継いだ。
[修正 f6e6de4a](https://github.com/yutaka-ishikawa/Jupiter2/commit/f6e6de4a) は
試験環境を修正した。SM の保護ポリシー、EPM の大きさ、TLS のコードは変更していない。
詳しくは [KSB-103](keystone-bug-report.md#ksb-103) と [KSB-104](keystone-bug-report.md#ksb-104) を参照。

### 16/32 枠混在での再試験

K3 QEMU 11.1.3、16 hart、RAM 2 GiB、CMA 512 MiB、Linux 6.18.3。
各試験で起動し直し、OP-TEE、fTPM、IMA の動作と全 hart の PMP を照合した。
hart 0〜7 は 16 枠、8〜15 は 32 枠で、共通 16 枠、UTM 兼用枠 14 を確認した。
リンク先は UART 抜粋とハッシュ。EPM_RESULT の 0 は現行版の期待した失敗経路を確認した意味である。

| 試験 | Linux の EPM 確保 | SM とホストの結果 |
|---|---|---|
| [R3](../evidence/keystone-epm-qemu/mixed-R3.txt) | DMA/CMA、0x124900000、54,120,448 bytes | CREATE EPM allocation rejected rc=100023 → SBI 100003 → TLS init=3 |
| [R4](../evidence/keystone-epm-qemu/mixed-R4.txt) | DMA/CMA、0x124900000、54,120,448 bytes | 同じ拒否 → ptapi_create failed (3)。Listening 前に終了。クライアント未起動 |

### 拒否の原因

54,120,448 bytes は 2 の冪ではなく、NAPOT 1 枠で表現できない。
[SM の pmp.c](../../keystone/sm/src/pmp.c) の tor_region_init は PMP_PRI_ANY で
get_conseq_free_reg_idx を呼ぶ。K3 の UTM ガードが有効な場合、この関数は
連続 2 枠を返さない。13 と 14 のうち 14 は DCIU 保護と UTM に使うためである。
この経路は SBI_ERR_SM_PMP_REGION_MAX_REACHED (100023) となり、
[enclave.c](../../keystone/sm/src/enclave.c) は EPM 登録段階で PMP_FAILURE (100003) を返す。
全 hart への PMP 更新や TLS ハンドシェイクに進む前の失敗である。
TLS の通信遅延と帯域は未測定。プール実装後は同じ入力で 64 MiB の割り当てと
サーバ・クライアントの同時実行を別途確認する。

### 全 hart 16 枠での比較

[uniform16 R3](../evidence/keystone-epm-qemu/uniform16-R3.txt) と
[uniform16 R4](../evidence/keystone-epm-qemu/uniform16-R4.txt) でも
16 hart すべてで implemented=16、common=16、UTM 枠 14 を確認した。
各回 IMA の PCR 更新に成功。両方とも DMA/CMA で 0x124900000 に
54,120,448 bytes を確保し、EPM 登録で SM 100023 → SBI 100003 となった。
R4 は ptapi_create failed (3) でクライアント未起動。混在構成に限った失敗ではない。

両構成の入力は同一。R3 と R4 は次の TLS 用 3 ファイルを共用した。

| ファイル | SHA-256 |
|---|---|
| tls_sample.eapp | 317cb9abea4a121100fa99145b4548f669c167a98564cc5953aaa7877d1dbf40 |
| eyrie-rt | 32a2a631e39e56b342c455ec61381e3b6de7dd05aeda29f2a272f5cc26c45adb |
| loader.bin | c73fdb87e0e1f67803c248085c154f6ad6bb9fae6a895638d07cfb12b101c1c3 |
| host（R4 のみ） | 87966c231d9709e5136a4192e94568434f835d90fa770417522289bbca1b2e70 |

試験用 OP-TEE は開発用の鍵を使う。実機の鍵や永続ストレージの検証は行っていない。
今回の判定には SM と Linux の UART を使用した。ゲスト内の strace は未採取。
