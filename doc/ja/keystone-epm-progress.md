# K3 QEMU の EPM プール試験結果

追加検証は [32 GiB Pico-ITX 向けの実装と試験](jupiter2-epm.md) を参照。以下は 2 GiB 構成の記録。

**案 A を実装し、KSB-105 を QEMU で解消した。** Linux が全 16 CPU を認識し、
同一ゲスト上の独立した TLS サーバーとクライアントがそれぞれ Keystone Enclave を
生成して双方向通信できた。Jupiter2 実機での検証は残る。

## 変更内容

- 19a695d6 で、OpenSBI の HSM 再起動時に PMP が保持されたかを一度だけ判定し、
  その結果を root PMP 検査と A1 の事前検査に渡す。再起動フラグは読み出すと消える。
  保持時は SM のプール実装が有効かつ初期化済みで、PMP 13 が基点 0x150000000、
  order 28、NAPOT、RWX 全拒否、ロックなしと一致する場合に限り、Keystone の管理枠に数える。
  実 CSR は変更しない。優先順位の高い 0〜12 との重複も S モード移行前に検査する。
- 初回と全リセット時には従来の空き検査を通し、SM が保護を設定して再読出しする。
  一部だけ保持されて 13 の保護が欠けた場合は起動を拒否する。SM の pmp_init では
  13 を解除しない。CREATE の引数は S モードの仮想アドレスから一度取得し、
  記述子内の物理アドレスを検査する（KSB-106）。
- 91f50634 で QEMU の R4 実行前に試験ホストの時刻を設定し、証明書を検証する。
  プール版のコンテキスト切替で RV64D の f0〜f31 と fcsr を交換する。DESTROY の
  更新予約が競合したときはドライバが処理開始前の拒否のみ期限付きで再試行する。
  [KSB-107〜109 の詳細](keystone-bug-report.md#ksb-107)を参照。

## 回帰試験

[実行方法](../../verifications/epm-pool/README.md)に従い、試験ごとにコールドブート。
mixed は PMP 16/32 混在、uniform16 は全 hart が PMP 16。各リンクは UART 抜粋と
入力イメージの SHA-256。判定にはゲスト終了値に加え、全 16 CPU、再起動した 15 hart、
初回と再起動の計 31 回の保護確認、IMA の SHA-256 と fTPM PCR 10 の一致、
SBI 2007 の呼び出し、計測完了、割り当てと解放を使用した。

| 試験 | mixed | uniform16 | 確認内容 |
|---|---|---|---|
| R1 | [合格](../evidence/keystone-epm-qemu/pool-A-mixed-R1.txt) | [合格](../evidence/keystone-epm-qemu/pool-A-uniform16-R1.txt) | 4 MiB の A、B を順次生成・実行・破棄 |
| R2 | [合格](../evidence/keystone-epm-qemu/pool-A-mixed-R2.txt) | [合格](../evidence/keystone-epm-qemu/pool-A-uniform16-R2.txt) | A を保持して B を生成、両方を実行・破棄し再生成 |
| R3 | [合格](../evidence/keystone-epm-qemu/pool-A-mixed-R3.txt) | [合格](../evidence/keystone-epm-qemu/pool-A-uniform16-R3.txt) | TLS 用の 16 ブロックを確保し、初期化・破棄 |
| R4 | [合格](../evidence/keystone-epm-qemu/pool-A-mixed-R4.txt) | [合格](../evidence/keystone-epm-qemu/pool-A-uniform16-R4.txt) | TLS 1.3 で 1,024 バイトを 100 往復し、再生成してもう一度実行 |

[対照試験](../evidence/keystone-epm-qemu/pool-A-legacy-R2.txt)では、変更後の
OpenSBI にプール無効の SM と従来のドライバを組み合わせ、mixed R2 を実行した。
A の存続中は B の EPM 割り当てが 100023、SBI が 100003 で失敗し、
A の破棄後に再生成できた。このモードの EPM_RESULT R2 0 は従来の制限を再現した意味である。
プール有効時は A の存続中の B の成功を要求する。

R4 はサーバー、クライアントとも要求量 54,132,736 バイトで、先頭ブロック 0 と 16 に
各 64 MiB を割り当てた。合計 128 MiB。2 回目も同じ領域を再利用できた。
トレース有効の QEMU で得た帯域値は実機性能の見積もりには使えない。
別々の Enclave が存続して通信したことを確認した。サイクル単位の並列実行は測定していない。

最終版の fw_dynamic.bin は 270,552 バイト。前回のプール試作と同じファイル長だが、
配置とアラインメントの影響があるため、コード増分ゼロとは判定できない。
実機の最終 ITB の容量とロード領域は別途確認する。

## 残る検証

- PMP 全リセットと部分破損、不正な権限・範囲を注入した拒否試験、サスペンド復帰。
- 満杯・断片化、失敗時の回収、古い ID、ステージング mmap の寿命、長時間の競合。
- FP の個別値、ベクトル状態、DMA/IOPMP、Enclave 間のアクセス遮断と消去の独立検証。
- Jupiter2 実機に合わせたメモリ配置と fTPM・IMA の継続運用。試作の固定アドレスは QEMU 専用。

---

## 修正前の記録（f36ce885）

### 当初の実装範囲

[従来版の試験](keystone-epm-qemu.md)（fb7a280f）を基準とする。以下は試作コードの内容であり、動作確認は次節の範囲に限る。

- QEMU の予約領域を 0x150000000〜0x15fffffff の 256 MiB（4 MiB × 64）とし、DT の reserved-memory に no-map を指定。SM の epm_pool.c でロック付きビットマップと世代番号を管理する。NAPOT に合わせて要求を 2 のべき乗個に切り上げ、境界の合う連続領域を先頭から探す。移動は行わず、確保時と解放時に消去する。
- ドライバはロード用メモリを確保し、プール用 SBI 2007 で SM に引き渡す。SM が専用領域にコピーして計測する。実行時に対象 hart の PMP 13 を対象 EPM に切り替え、14 を UTM に使用する。ホスト復帰時にプール全域の拒否設定に戻す。
- SM とドライバのビルドで KEYSTONE_QEMU_EPM_POOL=1 を指定。OpenSBI 本体の再起動処理は未変更。共通の mmap、停止・破棄処理にも変更があり、従来構成の回帰確認が必要。

### 修正前の mixed R2 の実測

QEMU 11.1.3、PMP 16/32 混在、16 hart、RAM 2 GiB、Linux 6.18.3、OP-TEE・fTPM・IMA、boot-pmp16-utm を使用。
Clang/LLD 18.1.3、-Oz、GNU hash、K3_PMP_BOOT_TRACE=1、KEYSTONE_SM_TRACE=1 で fw_dynamic.bin は 270,552 バイト（従来 270,520、差分 +32）。最終 ITB の容量判定は別途必要。

[試験環境](../../verifications/epm-pool/)を準備し、プール版のファームウェアとドライバを指定した状態で実行した。

```sh
make -C verifications/epm-pool qemu-init
EPM_MODE=pool bash verifications/epm-pool/qemu.sh mixed R2
```

[UART 抜粋と入力 SHA256](../evidence/keystone-epm-qemu/pool-mixed-R2.txt)

1. 初期設定で pool deny verified を 16 回確認。Linux も予約領域を認識した。
2. hart 1〜15 の再起動時に PMP が保持された。OpenSBI は slot=13 prot=0x18 を使用中と判定し、root PMP readback が失敗した。
3. Linux は 1 CPU で起動。IMA_GUEST_RESULT=0 はこの条件での結果に限る。
4. ドライバの 4 MiB 確保はロード用。SBI 2007 は hart=1 state=2 expected=0 で拒否され、100100、EPM_RESULT R2 1 で終了した。従来版の 100003 とは発生段階が異なる。

この段階では、残りの試験に進めなかった。
