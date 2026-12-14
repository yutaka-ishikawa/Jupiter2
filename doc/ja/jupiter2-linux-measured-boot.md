[English](../en/jupiter2-linux-measured-boot.md) | **日本語**

# Jupiter2のブート測定対象とPCR割り当て

表のupstream欄は、U-Boot本体のLinux直接起動用Measured Boot
（`CONFIG_MEASURED_BOOT=y`）を指す。TPMへ測定時に直接extendする経路で、
UEFI/TCG2経路には別のプロファイルがある。

| 測定対象 | upstream U-Boot | Jupiter2 | 測定処理の由来 |
| --- | --- | --- | --- |
| OpenSBI、U-Boot本体、OP-TEE Core、ESOSペイロード | 対象外 | PCR 0 | Jupiter2固有のSPL |
| 選択したFIT構成名、SPLが後段へ渡すDTB | 対象外 | PCR 1 | Jupiter2固有のSPL |
| Linux Image | PCR 8 | PCR 8 | upstreamと同じ割り当て。Jupiter2ではU-Bootが実行時のImageをハッシュする |
| initrd | PCR 9 | PCR 9 | upstreamと同じ割り当て。Jupiter2ではLinuxへ渡す配置済みinitrdをハッシュする |
| Linux用DTB | PCR 1（`CONFIG_MEASURE_DEVICETREE=y`） | PCR 1 | upstreamと同じ割り当て。Jupiter2ではU-Bootのfixup後のDTBをハッシュする |
| Linux起動引数 | PCR 1（`bootargs` 環境変数） | PCR 1（最終DTBの `/chosen/bootargs`） | upstreamと同じ割り当て。Jupiter2はLinuxに実際に渡す文字列をハッシュする |
| Linux IMAのboot_aggregateと実行時測定 | Linux IMAの設定に従う | PCR 10 | Linux IMA |

[upstream U-BootのMeasured Boot](https://docs.u-boot.org/en/latest/usage/measured_boot.html) ·
[upstreamのPCR割り当て](https://github.com/u-boot/u-boot/blob/master/boot/bootm.c)

## Jupiter2での引き渡し

`JUPITER2_MEASURED_BOOT=1` でCore・fTPM TA・FITを同じ構成でビルドする。
SPLが既存のPCR 0・1イベントを採取し、後続イベントが必要であることをOP-TEE向けDTBに記録する。
U-Boot本体はLinuxへのジャンプ直前に、PCR 8、9、1（DTB）、1（起動引数）の順に
ダイジェストをSBI呼び出しでOpenSBIへ渡す。OpenSBIがイベント種別・PCR・順序を固定し、
予約済みの保護領域にログを追記する。すべて揃うまで完了長を公開しない。
OP-TEEは完了長を確認してからログを提供し、fTPM TAがSHA-256バンクへ再生する。
Linux IMAは、その後にPCR 0〜9からboot_aggregateを採取する。

この方式でU-Bootが計算したダイジェストを信頼できる条件は、起動したU-Boot本体と
その前段の信頼性に依存する。FSBLと統合FITは同じビルドから生成し、
対応するOP-TEE CoreとfTPM TAを組み合わせる。


## QEMUの読み出し結果

試験用Linux 6.18.3を、Jupiter2 QEMU（16 hart）上でパッチ適用済みのU-Boot本体の
`booti` から起動した。SPLの初期2イベントはQEMUローダーで注入し、
汎用RISC-V QEMU向けU-Bootの起動アドレスとRAM上限はJupiter2のメモリ配置に合わせた。
Image、initrd、入力DTB、初期イベントを固定し、起動引数の `audit=0` と `audit=1` を切り替えた。

```bash
tpm2_pcrread -T device:/dev/tpmrm0 sha256:0,1,2,3,4,5,6,7,8,9,10
```

両起動で読み出しは終了コード0。SHA-256バンクを以下に示す。

| PCR | `audit=0` | `audit=1` |
| --- | --- | --- |
| 0 | `58e2a9440454d4956cd33867c368245098ce386870e16b62da65617563de5290` | `58e2a9440454d4956cd33867c368245098ce386870e16b62da65617563de5290` |
| 1 | `393470638815dd297a024507f03728c714672670c6a813587e936804faa63679` | `9ef8bd3382de1244fbea9ff6c03774a4d2c3f5979458d97413827910b46339a9` |
| 8 | `b69789ee7bbd8d3f76e87e8e4ad154fcd45fb5db2985f41bb351f7720f7e8880` | `b69789ee7bbd8d3f76e87e8e4ad154fcd45fb5db2985f41bb351f7720f7e8880` |
| 9 | `369f30fc6360c13f442a79ca9181209eb611bc2acdd2ca9000862cff868ba34d` | `369f30fc6360c13f442a79ca9181209eb611bc2acdd2ca9000862cff868ba34d` |
| 10 | `dbf2882a936f2257353a9735a5a90f65fce9189ab52aaa8c71d8d812e807a28b` | `2a32754840c490ddcdd5f47d5d63850aad8302f29b89b6c748d6f498ab15e0eb` |


PCR 2〜7は両起動ともゼロ。両起動とも、イベント順の再計算値は全PCRの読み出し値と一致した。
U-Bootが出力したImage・initrd・bootargsのダイジェストを、それぞれ試験用Imageのメモリ範囲、
initramfsファイル、Linuxが表示した起動引数のSHA-256と照合した。
Linux IMAのboot_aggregateはPCR 0〜9の連結から再計算し、PCR 10への反映も照合した。
実機でのSPLログ生成、ESOSを含む実機用FITの起動とログ引き渡しは未検証。
