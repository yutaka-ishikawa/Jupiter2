**English** | [日本語](../ja/milkv-jupiter2-specs-comparison-sources.md)

<a id="milk-v-jupiter2-技術仕様比較スライドの調査記録"></a>

# Milk-V Jupiter2 Technical Specifications and Comparison Slides

Date of investigation: 2026-11-09 (JST)

PowerPoint：`milkv-jupiter2-specs-comparison.pptx` PICK UP

<a id="読み方"></a>

## RECRUIT

- The manufacturer's nominated, the actual machine record of the specified repository, and the third party's logo are distinguished.
- No new real-machine measurement.
- EEMBC List 877 items are acquired by 25. JH7110 #13585 is confirmed and SpacemiT/K3/P550 is not confirmed.
- EEMBC API value is calculated by 10000 score/mhz/cmpmhz.
- RuyiSDK Jupiter2：GCC 15228.812914、Clang 9520.512377。P550：GCC 8062.742799、Clang 6000.436395。
- Because of the hart and frequency unknown, it is not handled as the CPU performance ratio of the same condition.
- Distinguished security engine and independent secure CPU, RT24 management core, OP-TEE.
- The startup sequence is separated from BSP/U-Boot and K3 Ubuntu UEFI.

<a id="スライドと出典"></a>

## Slides and Sources

<a id="1-milk-v-jupiter2-技術仕様とrisc-v機比較"></a>

### 1. Milk-V Jupiter2 Technical Specification and RSC-V Machine Comparison

Source: S1, S2, S3



<a id="2-先に押さえるべき4点"></a>

### 2. 4 points to press

Source: S1, S2, S3, S20, S21



<a id="3-アーキテクチャモデル用途別の3サブシステム"></a>

### 3. Architecture Model: 3 Subsystems by Application

Source: S2, S3, S27, S25



<a id="4-キャッシュ階層x100とa100を分けて読む"></a>

### 4. Cash hierarchy: Read X100 and A100

Source: S2, S4



<a id="5-メモリ仕様とストレージ"></a>

### 5. Memory specifications and storage

Source: S1, S2, S3



<a id="6-jupiter2のioボード上に出ているもの"></a>

### 6. Jupiter2 I/O: What is on the board

Source: S1



<a id="7-opensbiのバージョン実機とソースを照合"></a>

### 7. OpenSBI version: Consolidation of real machine and source

Source: S3, S5



<a id="8-security-processor確認できた仕様と役割"></a>

### 8. Security processor: the specification and roles that were confirmed

Source: S2, S26, S30, S31



<a id="9-rt24管理コアop-teekeystone-smの関係"></a>

### 9. RT24 Management Core, OP-TEE, Keystone SM Connection

Source: S2, S26, S27



<a id="10-boot-sequenceベンダー系の起動と常駐サービス"></a>

### 10. Boot sequence: Vendor-based startup and resident service

Source: S2, S3, S28



<a id="11-boot-sequenceuefi構成とセキュアブートの境界"></a>

### 11. Boot sequence: UEFI configuration and secure boot boundaries

Source: S28, S29, S26



<a id="12-購入候補との比較①cpuisaキャッシュ"></a>

### 12. Comparison with the Candidates 1: CPU, sampling, cache

Source: S1, S2, S6, S7, S8, S9, S10, S25



<a id="13-購入候補との比較②メモリio"></a>

### 13. Comparison with the Candidates 2: Memory I/O

Source: S1, S6, S7, S8, S9



<a id="14-購入可能性販売経路と在庫を分けて確認"></a>

### 14. Purchaseability: Check the sales route and inventory

Source: S11, S12, S13, S14, S15, S16, S7



<a id="15-coremarkeembcへの登録を確認"></a>

### 15. CoreMark: Check registration for EMBC

Source: S17, S18, S19

score, mhz, and cmpmhz are excluded in 10000. Threads=0 is displayed as 1 in List JS. JH7110 is a 4-core mounted machine, but the registration value is single.

<a id="16-coremarkjupiter2とp550の公開実行例"></a>

### 16. CoreMark: Example of public execution of Jupiter2 and P550

Source: S20, S21

Jupiter2: Bianbu4.0.1, document update 2026: 27-22. P550: Fedora44, 2026-09-17. GCC16.1.1 20260624 and Clang22.1.8. -O2 but march is different. It is not a pure core performance ratio because it is not fixed frequency · affinity.

<a id="17-coremark以外何を比較するとよいか"></a>

### 17. Other than CoreMark: What should I compare?

Source: S23, S24, S25



<a id="18-公開hpl結果比較の出発点になる"></a>

### 18. HPL Results: Comparison Start

Source: S23



<a id="19-k3の公開測定と追加できる比較"></a>

### 19. K3 Public Measurement and Additional Comparison

Source: S22, S24, S25



<a id="20-推奨する実測条件x100とa100を必ず分離"></a>

### 20. Recommended real-time conditions: X100 and A100 are always separated

Source: S2, S3, S20, S21, S24



<a id="21-選定上の結論"></a>

### 21. Selection conclusion

Source: S1, S2, S3, S20, S21, S23



<a id="22-出典一覧-13"></a>

### 22. List of Sources 1/3

S1, S2, S3, S4, S5, S6, S7, S8, S9, S10, S11



<a id="23-出典一覧-23"></a>

### 23. 2/3

S12, S13, S14, S15, S16, S17, S18, S19, S20, S21, S22



<a id="24-出典一覧-33"></a>

### 24. Source List 3/3

Source: S23, S24, S25, S26, S27, S28, S29, S30, S31



<a id="url一覧"></a>

## URL List

- S1 [Milk-V Jupiter2](https://milkv.io/jupiter2)
- S2 [SpacemiT K3 Datasheet v1.9 (CPU, Memory, Security)](https://github.com/spacemit-com/docs-chip/blob/main/en/key_stone/k3/k3_docs/k3_ds.md)
- S3 [Specification repository: Jupiter2 real-world survey](https://github.com/yutaka-ishikawa/public/blob/b98b974b7415db6060d47930a1de79ce91f7e54e/doc/jupiter2-hardware-compatibility.md)
- S4 [K3 CPU Device Tree](https://github.com/yutaka-ishikawa/public/blob/b98b974b7415db6060d47930a1de79ce91f7e54e/linux-k3/arch/riscv/boot/dts/spacemit/k3-cpus.dtsi)
- S5 [OpenSBI 1.6 Source Definition](https://github.com/yutaka-ishikawa/public/blob/b98b974b7415db6060d47930a1de79ce91f7e54e/opensbi/include/sbi/sbi_version.h)
- S6 [Milk-V Megrez Specification](https://milkv.io/megrez)
- S7 [HiFive Premier P550](https://www.sifive.com/development-platforms/hifive-premier-p550)
- S8 [VisionFive 2](https://doc-en.rvspace.org/VisionFive2/Quick_Start_Guide/General/specification_pb.html)
- S9 [LP : LP : LP : LP : LP : LP : LP : LP : LP : LP : LP : LP : LP : LP : LP : LP : LP : LP : LP : LP : LP : LP : LP : LP LP : LP : LP LP : LP : LP LP : LP LP LP : LP LP LP LP LP LP LP : LP LP : : : LP LP : : : LP LP : : LP : : LP LP : : LP LP : LP LP : LP LP LP LP LP : : LP : : LP LP : LP LP LP LP LP LP : LP LP LP LP LP LP LP LP LP : : LP LP : : LP : : LP LP](http://www.orangepi.org/html/hardWare/computerAndMicrocontrollers/details/Orange-Pi-RV2.html)
- S10 [SpacemiT K1 Cache Specification](https://github.com/spacemit-com/docs-chip/blob/main/en/key_stone/k1/k1_docs/k1_ds.md)
- S11 [ARACE Jupiter2](https://arace.tech/products/milk-v-jupiter-2.js)
- S12 [ARACE Current Sales Products and Stocks](https://arace.tech/products.json?limit=250)
- S13 [Milk-V Jupiter NX](https://milkv.io/jupiter-nx)
- S14 [Orange Pi 's 's 's 's 's 's 's ''](https://www.anyuno.com/en/products/orange-pi-rv2)
- S15 [VisionFive 2](https://youyeetoo.com/collections/top-sellers/products/visionfive-2-v13b-local-warehouse)
- S16 [P550 Arrow Sales Page](https://www.arrow.com/ja/products/hf106-001/sifive-inc.html)
- S17 [EEMBC CoreMark Registration List](https://www.eembc.org/coremark/scores.php)
- S18 [EEMBC CoreMark List API (acquires 25 items at a time)](https://www.eembc.org/coremark/ajax/get_coremark_scores.php?itemsPerPage=25&offset=0&stableSortStack=%5B-11%5D)
- S19 [EEMBC JH7110 Registration #13585](https://www.eembc.org/viewer/?benchmark_seq=13585)
- S20 [RuyiS-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-S-](https://github.com/ruyisdk/board-docs/blob/main/Jupiter2/Coremark/README_zh.md)
- S21 [RuyiS-S-S-P550 CoreMark](https://github.com/ruyisdk/board-docs/blob/main/Premier_P550/Coremark/README_zh.md)
- S22 [K3 CoM260 CoreMark](https://openbenchmarking.org/result/2604063-NE-K3335184577)
- S23 [HPL Publication Results List (community)](https://github.com/geerlingguy/top500-benchmark/blob/master/README.md)
- S24 [Phoronix : 2-32/P550/VisionFive2 comparison (2025-04-23)](https://www.phoronix.com/review/orange-pi-rv2-benchmarks)
- S25 [CNX K3 Initial Measurement (2026-01-23, Prototype Environment)](https://www.cnx-software.com/2026/01/23/spacemit-k3-16-core-risc-v-soc-system-information-and-early-benchmarks/)
- S26 [K3 Security Engine Search and Link to Fixed Sources](https://github.com/yutaka-ishikawa/public/blob/b98b974b7415db6060d47930a1de79ce91f7e54e/doc/jupiter2-security-engine-rng.md)
- S27 [ESOS: RT24×2, 614.4 MHz, 5MB RAM each](https://github.com/spacemit-com/esos/blob/e5cd04556b98c0054256f165cc2c6d4d25326a15/README.md)
- S28 [K3 Ubuntu Images: Startup Segment](https://github.com/spacemit-com/K3-Ubuntu-Images/blob/main/README.rst)
- S29 [U-Boot: K3 BootROM authentication format](https://docs.u-boot.org/en/latest/board/spacemit/smtimage.html)
- S30 [OP-TEE K3 platform（WTM／TE200）](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/platform_config.h)
- S31 [OP-TEE K3 RNG driver](https://github.com/spacemit-com/optee_os/blob/2fbd6ae54d89ff8621cdc1b5379c6bbe6f2d3c59/core/arch/riscv/plat-k3/k3_prng.c)

<a id="テンプレート適用"></a>

## Template application

- User `Milk-V-jupiter2.pptx` Use
- Holds the name, logo, master, theme and layout of the cover.
- The title and body of the content page inherits the master format from the placeholder.
- The table is PowerPoint standard table and the graph is changed to the standard chart. The table is used by the Master Meiryo UI and 18pt.
- Keep the original 24 information and source. Long title descriptions are saved in speaker notes.
