# Jupiter2標準構成への起動時測定の統合計画

[測定対象・PCR割り当てとupstream U-Bootとの比較](jupiter2-linux-measured-boot.md)

標準のKeystone＋OP-TEE＋fTPM＋Linux IMA構成で、SPLの測定をSHA-256 PCR 0・1へ反映し、その後にIMAがboot_aggregateを採取してPCR 10へ反映する。PCR 2〜9は測定対象を割り当てた場合に検証する。

## 現状

実機ではfTPMの応答とIMAログから再計算したPCR 10の一致が確認済み。PCR 0〜9がゼロだった起動について、FSBL・FIT・OP-TEE Core・fTPM TAで測定オプションが揃っていたかをビルド記録で確認する。

既存実装には、SPLのSHA-256イベント生成、OpenSBI経由の保護領域への引き渡し、OP-TEEによる受領、fTPM TAによる再生がある。16 hart QEMUの過去の試験では、ローダーで注入したイベントからPCR 0・1を再生し、同じ起動でIMAのPCR 10も照合した。実機のSPLが生成したログの受け渡しは、別途実機で検証する。[既存実装](jupiter2-fsbl-measured-boot-development.md) · [試験記録](jupiter2-fsbl-measured-boot-verification.md#measured-bootとlinux-imaの同居試験)

## 実装手順

1. **ビルド設定を接続する。** READMEの3.7節からたどる実機ビルドで、SPLの `--spl-measurement-log`、対応するOpenSBIとOP-TEE用DTB、OP-TEE Coreの `CFG_CORE_TPM_EVENT_LOG=y` と `CFG_K3_FSBL_EVENT_LOG=y`、fTPM TAの `CFG_TA_MEASURED_BOOT=y` とログ上限を同一構成として選べるようにする。既存のOP-TEEおよびfTPMパッチを使い、Coreと同じRV64 dev kitで署名付きTAを作る。
2. **反映順を固定する。** SPLログの予約領域と実際のバイト数を照合し、既存の保護された経路でOP-TEEに渡す。fTPM TAが `Startup(CLEAR)` 後にログ全体を検査してから再生し、その完了後にIMAが初期化されることを確認する。二重反映は防ぎ、途中失敗時は同じ起動中に最初から再試行せず、失敗位置を記録する。
3. **成果物の対応を記録する。** FSBL、同梱FIT、Linux用DTB、TA、initrdの生成元とSHA-256を記録する。測定構成では、受領ログの長さと再生結果をUARTから確認できるようにする。
4. **測定対象を拡張する。** PCR 0・1とPCR 10の統合確認後、U-Bootが実際に起動に用いるLinux Image・initrd・Linux用DTBを記録する。PCR割当とDTBの測定時点を決め、起動引数を含める場合の表現も定義する。

## 合格条件

- **QEMUでの再試験**。実ゲストのOpenSBI・OP-TEE・fTPM・Linux IMAを同時に使用する。既知のイベントを注入し、PCR 0・1の読み出しと独立再計算、IMAログとPCR 10の照合を行う。不正ログの拒否、再オープンでPCRが変化しないこと、通常構成の起動も確認する。試験したコミット・成果物のハッシュ・UART・イベントログ・PCR値を保存する。
- **Jupiter2での確認**。同じビルドのFSBLとFITをUSB RAM起動し、SPLが生成したログの順序・長さ・ダイジェストと後段の受領結果を照合する。PCR 0・1とPCR 10を再計算し、実測値と比較する。Keystoneのhello二種とfTPMの応答も確認する。
- **測定範囲の追加後**。起動ファイルを一つ差し替え、対応イベントと割当先PCRが変わることを確認する。

開発用HUKを使う構成は機能評価用。ハードウェアを起点とする起動証明に進む際は、測定開始点の信頼性と、通常世界からログや反映処理を変更できない条件を別途検証する。
