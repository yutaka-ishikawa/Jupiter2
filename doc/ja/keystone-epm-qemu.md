
## 共存ゲストの起動確認

Linux 6.18.3、Keystone ドライバ、OP-TEE、fTPM TA、tee-supplicant を構築した。
既存の fTPM 試験は IMA の確認後に電源断する。EPM 試験用ビルドでは
IMA 成功後にドライバをロードし、指定した 1 件を実行してから電源断する。
R3 はネットワーク不要、R4 は lo を有効にする。
混在構成で起動した OpenSBI から次の UART 出力を取得した。

```text
[K3-PMP] root plan regular=13 opensbi-mask=0x9fff keystone-mask=0x6000 free=2
```
