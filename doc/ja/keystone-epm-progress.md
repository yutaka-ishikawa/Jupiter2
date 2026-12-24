# K3 QEMU での EPM プール試作と hart 再起動の問題

**未解決（KSB-105）。** 初期起動で全 16 hart の保護を確認したが、再起動後に Linux が使えたのは 1 CPU。最初の Enclave A を生成できず、B の生成には進んでいない。実機配備は保留する。

## 実装範囲

[従来版の試験](keystone-epm-qemu.md)（fb7a280f）を基準とする。以下は試作コードの内容であり、動作確認は次節の範囲に限る。

- QEMU の予約領域を 0x150000000〜0x15fffffff の 256 MiB（4 MiB × 64）とし、DT の reserved-memory に no-map を指定。SM の epm_pool.c でロック付きビットマップと世代番号を管理する。NAPOT に合わせて要求を 2 のべき乗個に切り上げ、境界の合う連続領域を先頭から探す。移動は行わず、確保時と解放時に消去する。
- ドライバはロード用メモリを確保し、プール用 SBI 2007 で SM に引き渡す。SM が専用領域にコピーして計測する。実行時に対象 hart の PMP 13 を対象 EPM に切り替え、14 を UTM に使用する。ホスト復帰時にプール全域の拒否設定に戻す。
- SM とドライバのビルドで KEYSTONE_QEMU_EPM_POOL=1 を指定。OpenSBI 本体の再起動処理は未変更。共通の mmap、停止・破棄処理にも変更があり、従来構成の回帰確認が必要。

## mixed R2 の実測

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

プール版の mixed R1・R3・R4 と均一 16 PMP 構成は未実行。

## KSB-105 の修正案

**案 A（推奨）**　Keystone が PMP 13 を管理し続ける。opensbi/lib/sbi/sbi_hart.c の sbi_hart_keystone_optee_restart_pmp と k3_root_pmp_layout_verify、sbi_init.c の A1 事前検査で初回・保持・リセットを区別する。保持時はプールモードに限り、13 の NAPOT、基点、サイズ、RWX 全拒否、ロックなし、優先順位と重複を照合する。初回は従来の空き検査を維持する。リセット時は保護を再設定し、SM 初期化後、S モード復帰前に再読出しする。不一致なら復帰させない。既存の管理主体を維持できるが、各検査で同一の判定が必要。

**案 B**　OpenSBI がプール保護を起動時の標準 PMP 配置に組み込み、初回・再起動・復帰で同じ設定を保証する。SM は実行中のみ切り替え、終了時に復元する。起動経路の規則を統一できる一方、メモリ配置の共有、SM への管理移譲、容量と全構成の再検証が必要。

両案とも空き検査の単純な省略や、代替保護のない状態での 13 の解除は行わない。

## 次の確認

- ドライバ keystone-sbi.c はスタック上の引数の仮想アドレスを渡すが、SM の sm-sbi.c は pool_host_ram で物理範囲を検査する。今回未到達の懸念。既存の copy_to_sm で記述子を一度だけ取得し、内部のロード領域と UTM を物理範囲検査する案を推奨する。別案は専用の物理バッファを渡す ABI の新設。
- 全 16 CPU の起動、保持・リセット両経路、不正設定の拒否、IMA、A と B の同時生成と実行、破棄後の再利用を確認する。混在・均一で R1〜R4 を再実行する。
- ロード用 mmap の寿命と解放、失敗時の回収、古い ID、並行実行、領域間分離、DMA 保護、従来モードと実機での検証が残る。
