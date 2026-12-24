# Keystone EPM の K3 QEMU 再現試験

[設計書 §5.0](keystone-epm-pool.md) の現行版を対象とする。
[試験手順](../../verifications/epm-pool/README.md) の基準は Jupiter2 c9381ae。
この時点で R1〜R4 は未実行。2 個目の生成制限は未確認。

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
