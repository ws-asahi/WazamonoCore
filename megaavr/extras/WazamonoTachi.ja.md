# Wazamono 太刀(Tachi)

[English](WazamonoTachi.md) | **日本語**

**Pro Micro 互換機 — AVR64DU32 / USB-C**

Wazamono Tachi は、SparkFun Pro Micro と同じフォームファクタを USB ネイティブな AVR `AVR64DU32` で再設計したボードです。  
USB-シリアル変換チップを搭載せず、マイコン単体で USB-C により PC と直接つながります。  
 
このページは Wazamono Tachi 専用のドキュメントです。コア全体の概要は [README](../../README.ja.md) を参照してください。  

---

## 概要

| 項目 | 内容 |
|------|------|
| MCU | AVR64DU32 |
| フォームファクタ | SparkFun Pro Micro 互換 |
| USB | USB-C(USB 2.0 Full-Speed、マイコン内蔵) |
| クロック | 24 MHz 内蔵発振 |
| 電源 | USB 5V / VIN 入力 5.5-24V (駆動電源は JP1 で 5V / 3.3V を選択) |
| 書き込み | USB CDC ブートローダ(STK500v1) |

---

## ボード諸元(AVR64DU32)

| 項目 | 値 |
|------|----|
| Flash | 64 KB(うちスケッチ用 60 KB/USB ブートローダ 4 KB) |
| SRAM | 8 KB |
| EEPROM | 256 B |
| USERROW | 512 B |
| 最大動作周波数 | 24 MHz |
| USB | USB 2.0 Full-Speed デバイス |
| USB-EP | IN16 / OUT16 (合計32) |
| ADC | 10-bit 170 ksps × 1 |
| タイマ | TCA0 ×1 / TCB ×2 |
| USART | 2 |
| SPI | 2 |
| I2C | 1 |
| 外部割り込み | 全ピン |
| CCL(LUT) | 4 |
| イベントシステム | 6 チャネル |
| アナログコンパレータ(AC) | 1 |

<sub>各領域の仕様・耐久回数はデータシート DS40002548A(§8 Memories/§11 NVMCTRL/電気的特性)に基づく。</sub>

---

## ATmega32U4(Pro Micro)との比較

Wazamono Tachi が置き換える Pro Micro は **ATmega32U4** を搭載しています。  
Pro Micro は USB 内蔵 AVR ですが、AVR64DU32 は新世代の **AVRxt コア**で、  
クロック・メモリ・周辺機能が大きく強化されています。  
また**同一基板上で 5V と 3.3V の動作電圧切り替え**が可能です。   

| 項目 | Wazamono Tachi (AVR64DU32) | Pro Micro (ATmega32U4) |
|------|----------------------------|----------------------------|
| コア | AVRxt(命令タイミング改善) | 旧来 AVR |
| 最大クロック | 24 MHz(1.8–5.5V 全域) | 16 MHz(4.5V 以上)/3.3V では通常 8 MHz |
| 動作電圧 | 5V / 3.3V(部品変更不要) | 5V / 3.3V(部品変更が必要) |
| Flash | 64 KB | 32 KB |
| SRAM | 8 KB | 2.5 KB |
| EEPROM | 256 B | 1 KB |
| USERROW | 512 B | - |
| ADC | 10-bit 170ksps 21ch | 10-bit 9.6ksps 12ch |
| タイマ | 16-bit ×3(TCA0 + TCB ×2) | 16bit ×2 + 8-bit ×1 + 10-bit ×1 |
| USART | 2 | 1 |
| SPI | 2(1つはスレーブ可) | 1(スレーブ不可) |
| I2C | 1 | 1 |
| 外部割り込み | 全ピン | 4 | 
| CCL(LUT) | 4 | なし |
| イベントシステム | 6 ch | なし |
| アナログコンパレータ(AC) | 1 | なし |

---

### 性能上の主な利点

- **クロックと処理速度** — 24 MHz 動作(ATmega32U4は 16 MHz)に加え、  
  AVRxt コアは一部命令のタイミングが改善されており、ベンチマークでは同一クロックでも約 12% 高速です。  
- **メモリ** — Flash 2 倍(64 KB)、SRAM 約 3.2 倍(8 KB)。大きなバッファ、USB 複合デバイス、ライブラリを多用するスケッチで余裕が生まれます。  
- **新世代の周辺機能** — CCL(4 論理ブロック)とイベントシステム(6 チャネル)により、CPU を介さないハードウェア信号処理が可能。  
- **アナログ入力** — ADC チャネルが 21 に増加し全 GPIO がアナログ入力に対応します。  
- **ピンあたりの駆動能力** — AVR の堅牢な I/O により、20mA クラスの出力が可能です。  
- **追加の UART** — 2 系統の UART シリアル通信を利用可能です。  
- **RS-422/485 への対応** — USART を使用して RS-485 通信が可能(外部の追加チップが必要)。  
- **複数電圧への対応** — AVRxt のコア特性を活かして 5V または 3.3V の切り替えを**周辺部品の変更なしに可能**です。  
- **広い入力電源範囲** — RAW 端子が VIN 端子に変更され最大 **DC24V** を入力でき、基板上のバックコンバーターで 5V 600mA を生成します。   
一般的な Pro Micro と比較して高い電力供給能力を持ち、同時に高い省電力性を持ちます。

---

### 留意点

- **EEPROM 容量は ATmega32U4 のほうが大きい**(1 KB 対 256 B)。
- 多くの不揮発データを保存する用途では保存方法の見直し(User Row やフラッシュの活用)が必要になる場合があります(後述「データ記憶領域」参照)。
- RAW 端子が VIN 端子になっており、USB 電圧がそのまま RAW 端子に出る Pro Micro 特有の仕様は無くなっています。

---

## データ記憶領域

AVR64DU32 には用途の異なる複数の不揮発メモリ領域があります。  
ATmega と比べて EEPROM は小さくなりましたが(256 B)、代わりに **USERROW(使用者列)** などの新しい領域が使えます。   

| 領域 | 容量 | 消去単位 | 書き換え耐久 | チップ消去(再書き込み)で | 対応ライブラリ |
|------|------|----------|--------------|----------------------------|----------------|
| EEPROM | 256 B | バイト(1–32 B) | 10 万回 | 消える(EESAVE ヒューズで保持可) | `EEPROM.h` |
| USERROW | 512 B | 512 B ページ一括 | 1,000 回 | **残る** | `USERSIG.h` |
| Flash(APPDATA) | スケッチ領域の空き | 512 B ページ | 1,000 回 | 消える | `Flash.h` |
| SIGROW | 読み取り専用 | — | — | — | 工場書き込みの 16 B 個体シリアル番号を含む |

<sub>各領域の仕様・耐久回数はデータシート DS40002548A(§8 Memories/§11 NVMCTRL/電気的特性)に基づく。</sub>

---

## ベンチマークテスト

他互換機種とのベンチマークテストの結果です。  
各テスト結果は5回の平均値です。  

| 機種 | MCU | Clock(MHz) | CoreMark 1.0 Iter./Sec | EmbeddedLinpack MFLOPS | Original Shieve Iter./Sec |
|------|-----|------------|------------------------|------------------------|---------------------------|
| Tachi (5.0V) | AVR64DU32 | 24 | 14.18 | 0.13 | 18.91 |
| Tachi (3.3V) | AVR64DU32 | 24 | 14.18 | 0.13 | 18.91 |
| Pro Micro (5.0V) | ATmega32U4 | 16 | (動作せず) | 0.08 | 11.60 |
| Pro Micro (3.3V) | ATmega32U4 | 8 | (動作せず) | 0.04 | 5.77 |
| Pro Micro (3.3V) | RP2040(Philhower 6.0.0) | 133 | 254.94 | 1.74 | 378.20 |

---

## ピンマッピング

SparkFun Pro Micro と同じ番号付けです。  
全ての外部ピンが ADC に接続されています。  
基本的なピン番号は Pro Micro と同一で、元々 ADC を持たなかったピンには新たなピン番号が割り当てられています。  

| ピン名 | MCU | ピン別名 | ADC ch | 主な機能 |
|--------|-----|---------|--------|---------|
| D0 | PA5 | A11 | AIN25 | **RX**(Serial1) / **MOSI**(SPI1)|
| D1 | PA4 | A12 | AIN24 | **TX**(Serial1) / **MISO**(SPI1)|
| D2 | PA2 | A13 | AIN22 | **SDA**(I2C) |
| D3 | PA3 | A14 | AIN23 | ~PWM(TCB1 WO) / **SCL**(I2C) |
| D4 | PC3 | A6 | AIN31 | ~PWM(TCB1 + LUT1) |
| D5 | PD0 | A15 | AIN0 | ~PWM(TCA0 WO0) / **IN0**(CustomLogic) |
| D6 | PD1 | A7 | AIN1 | ~PWM(TCA0 WO1) / **IN1**(CustomLogic) |
| D7 | PA6 | A16 | AIN26 | ~PWM(TCB1 + LUT0) / **XCK**(Serial1)/ **CLK**(SPI1) |
| D8 | PA7 | A8 | AIN27 | **XDIR**(Serial1) / **OUT**(AnalogComp) / EVOUTA / CLKOUT |
| D9 | PD2 | A9 | AIN2 | ~PWM(TCA0 WO2) / **IN2**(CustomLogic) / **P**(AnalogComp) / EVOUTD |
| D10 | PD3 | A10 | AIN3 | ~PWM(TCA0 WO3) / **OUT**(CustomLogic) / **N**(AnalogComp) |
| D14 | PD5 | A17 | AIN5 | ~PWM(TCA0 WO5) / **MISO**(SPI) |
| D15 | PD6 | A18 | AIN6 | **SCK**(SPI) / **TX**(Serial2) |
| D16 | PD4 | A19 | AIN4 | ~PWM(TCA0 WO4) / SPI **MOSI** |
| D17 | PF3 | A20 | AIN19 | **LED_BUILTIN**(基板上ユーザー LED) / **OUT**(CustomLogic1) |
| D30 | PA0 | - | - | **LED_BUILTIN_TX**(USB-CDC と連動) |
| D31 | PA1 | - | - | **LED_BUILTIN_RX**(USB-CDC と連動) |
| A0 | PD7 | D18 | AIN7 | **SS**(SPI) / **RX**(Serial2) / **AREF** |
| A1 | PF0 | D19 | AIN16 | **IN0**(CustomLogic1) |
| A2 | PF1 | D20 | AIN17 | **IN1**(CustomLogic1) |
| A3 | PF2 | D21 | AIN18 | **IN2**(CustomLogic1) / EVOUTF |
| A4 | PF4 | D22 | AIN20 | テストパッド TP1(ヘッダなし) |
| A5 | PF5 | D23 | AIN21 | テストパッド TP2(ヘッダなし) |

> 
> **D3 / D4 / D7 の PWM は択一**です。  
> 1 本の TCB1 波形をいずれかのピンに出し分ける構造のため、最後に `analogWrite()` したピンが出口になります(既定は D3)。  
> 3 本同時に異なる PWM は出せません。周波数・デューティは 3 ピンで共通です。  
> tone などで TCB1 を使用する時は 3 つとも PWM が無効化されます。  
> 
> **A0 は AREF または SPI SS (スレーブ側) として使用できます**。  
> それぞれの機能は排他利用です。  
> 
> D17 / D30 / D31 は物理ピンを持ちません。
> A4 / A5 はヘッダに出ておらず、裏面テストパッドのみです。 
> 

---

### シリアルポート

| オブジェクト | 実体 | ピン | 備考 |
|-------------|------|-----|------|
| `Serial` | USB CDC | USB-C | シリアルモニタ(仮想 COM) |
| `Serial1` | USART0 | D0(RX) / D1(TX) | Pro Micro 互換ハードウェア UART |
| `Serial2` | USART1 | A0(RX) / D15(TX) | 追加 UART |

> 
> Serial1は XCK(D7) / XDIR(D8) と併用して **RS-485 の方向制御や SPI ホストモードにも対応**。  
>  
> `Serial` は `USBSerial` の別名として定義されており USB-CDC を利用します。  
> 

---

### SPI

| オブジェクト | SPI | SPI1 |
|-------------|-----|------|
| 信号 | ピン(スレーブ可) | ピン(ホストのみ) |
| MOSI | D16 | D0 |
| MISO | D14 | D1 |
| SCK | D15 | D7 |
| SS | A0 | なし |

>  
> **クライアント(受信側)動作:** ハードウェア SS(A0) が実ピンにあるため、  
> 付属の **SPISlave ライブラリ**（ESP8266 互換 API）で SPI スレーブとしても動作できます。  
> その間 A0 ピンは SS 入力となり、外部基準電圧(`analogReference(EXTERNAL)`)・Serial2 とは排他です。 
>  
> 詳細は [libraries/SPISlave](../libraries/SPISlave/README.md) を参照。  
>  

>  
> **SPI クロックの注意:** AVR DU の SPI 分周は /2, /4, /8 ... のため、24 MHz 動作では `SPISettings(14000000)` の要求が **12 MHz** に丸められ、Pro Micro(8 MHz)より速くなります。  
> 同梱の **Ethernet ライブラリ**は W5100 のためにこの要求を 8 MHz に変更済みです。CS は任意の GPIO を `Ethernet.init(pin)` で指定してください。D15(SCK) は Serial2 の TX と共用です。  
>  

---

### I2C(Wire)

| 信号 | ピン |
|------|------|
| SDA | D2 |
| SCL | D3 |

> 
> Pro Micro と同じ D2/D3 に配置されています。  
> 通常の `Wire.begin()` でそのまま使えます。  
> 
> `Wire.begin()` で SDA/SCL の内蔵プルアップ(約 20 kΩ)が有効になり、`Wire.end()` で解除されます(Pro Micro と同じ動作)。プルアップ先は VCC(JP1 で選択した 5V または 3.3V)です。  
> 内蔵プルアップは弱いため、配線が長い場合・デバイスが多い場合・400 kHz で使う場合は、SDA/SCL と VCC の間に外付けのプルアップ抵抗(4.7 kΩ 程度)を追加してください。  
> 内蔵プルアップを使わない場合は、Pro Micro と同じく `Wire.begin()` の後で `digitalWrite(SDA, LOW); digitalWrite(SCL, LOW);` を実行します。5V 動作で 3.3V にプルアップされた I2C バスへ接続する場合は、バスの電圧が 3.3V を超えないよう無効にしてください。  
> 

---

### PWM(`analogWrite()`)

- **D5 / D6 / D9 / D10 / D14 / D16** - TCA0
- **D3 / D4 / D7** - TCB1 の 8bit PWM 波形を直接または LUT 経由で出力(排他使用)
- Pro Micro に対して D14 / D16 へ PWM 機能が追加されています。

> 
> **排他 PWM:** TCB1 が他の用途に使われている間、`analogWrite(D3)`(または D4, D7) は PWM をあきらめて単純な HIGH/LOW 出力(127 を閾値)に切り替わります。  
> `tone()` は TCB1 を使うため、実行中は D3, D4, D7 の PWM が停止します。  
> これは Pro Micro の Timer3(`tone()` 実行中は D5 が停止)に相当する挙動です。  
> 

---

### アナログ入力

- シルク表記の **A0–A3**(= D18–D21)
- **A4 / A5**(= D22 / D23)はテストパッドのみ
- 各デジタルピンも ADC チャネルを持ち、A6–A20 として参照可能(A11 の欠番なし・連番)(D30 / D31 を除く)

---

### クロック出力(CLKOUT)

- メインクロック(CLK_PER)を **D8** へ出力できます。外部 IC へのクロック供給、他 MCU との同期、実クロックの測定に使えます。
- 付属の **ClockOut ライブラリ**で `ClockOut.begin()` / `ClockOut.end()` により開閉します(詳細は [libraries/ClockOut](../libraries/ClockOut/README.md))。

>  
> 24MHz の連続矩形波は EMI 源になるため、必要な期間だけ有効化する運用を推奨します。  
> D8 は AC0 出力・EVOUTA と共用のため、それらが使用中は `begin()` が `false` を返します。  
>  

---

## クロック

- Tachi は PA0 / PA1(XTALHF1 / XTALHF2)に **24 MHz の水晶発振子**(Epson TSX-3225)を搭載しています。  
これが**既定のシステムクロック**で、内蔵発振器に切り替えることもできます(下記の選択肢参照)。
クロックの精度は ±0.005%です。
- AVR DU は常に内蔵発振器(4 MHz)でリセットから立ち上がり、コアが `setup()` の前に水晶へ切り替えます。  
ブートローダは常に内蔵発振器で動作します。  
- **下記のオートチューンによる周波数の段差は、水晶選択時のシステムクロックには現れません。**  
`millis()`・PWM・UART・CLKOUT は水晶が基準になり、OSCHF に追従するのは USB クロックだけです。  
- **水晶が発振しない場合**はスケッチが実行されず、LED_BUILTIN(D13)が短い点滅 **3 回**を含むパターンを繰り返します。  
動作中に停止した場合(クロック故障検出)は短い点滅が **4 回**になります。  
詳細は [Ref_Clocks.md](Ref_Clocks.md#blink-codes-dxcore-only) を参照してください。  
この状態でも書き込みは可能です。リセットボタンのダブルタップでブートローダに入り、内蔵クロックの設定で書き込んでください。  
- 水晶を使用しない場合 USB 通信の接続中ならクロックは **オートチューン**によって±2%程度に収束します。

---

## 電源

| 外部電源 | JP1 (VCC 選択) | VCC 電圧 | 最大電流 |
|---------|----------------|----------|---------|
| USB 5V | 5V 側 | 5V | 500mA | 
| USB 5V | 3.3V 側 | 3.3V | 500mA |
| VIN ピン 5.5-24V | 5V 側 | 5V | 600mA |
| VIN ピン 4-24V | 3.3V 側 | 3.3V | 600mA |
| VCC ピン(5V) | 5V 側 | 5V | 外部電源直結 |
| VCC ピン(3.3V) | 3.3V 側 | 3.3V | 外部電源直結 |

- **USB-C(5V):** 理想ダイオードで逆流保護し、外部電源との併用時もホストを破損させません。
- **VIN 入力(5V):** 入力された電圧と JP1 のハンダ付けの組み合わせで動作電圧を切り替えることができます。
- **VCC電圧切替:** ジャンパパッド **JP1** で VCC を 5V / 3.3V から選択します。  
AVR64DU32 は 3.3 / 5V の全範囲で 24 MHz 動作が可能です。  
- Pro Micro(ATmega32U4) では 3.3V 動作時に 8MHz 動作を強制されますがその制約はありません。  
どの電圧でも最大 24MHz で 動作します。

> 
> Tachi には RAW 端子は無く VIN 端子に置き換わっています。  
> USB 電圧を RAW 端子から直接取り出すことはできません。  
> 
> 非推奨ですが VCC 端子へ外部から電源を供給することで更に低い電圧（下限1.8V）で動作させることもできます。  
> この場合ジャンパパッド **JP1** は 3.3V 側へはんだ付けしてください。  
> ただし 3.3V を下回る場合 USB の動作は保障されません。  
> 


---

## LED とスイッチ

| 部品 | 色 | 接続 | 用途 |
|------|----|----|------|
| 電源 LED | 緑 | 電源ライン | 通電表示 |
| LED_BUILTIN | 白 | D13(HIGH で点灯)  | ユーザー LED |
| LED_BUILTIN_RX | 赤 | D17(LOW で点灯) | USB-CDC 受信アクティビティ |
| LED_BUILTIN_TX | 赤 | D30(LOW で点灯) | USB-CDC 送信アクティビティ |
| リセット | RESET | タクトスイッチ |

>  
> LED は選択されたVCCラインから給電され、MCU が電流を吸い込む接続です。そのため JP1 によって明るさが変化します。  
> LED_BUILTIN は回路上 LOW で点灯ですがコア側で出力を逆転させているため HIGH で点灯になります。
> 
> Rx / Tx LED は CDC 送受信の瞬間に約 100ms のパルスで点灯し、スケッチからの `digitalWrite(D17, ...)` / `digitalWrite(D30, ...)` と共存します。  
>  
> Pro Micro 系スケッチ互換の `RXLED1`/`RXLED0`/`TXLED1`/`TXLED0` マクロ(1=点灯、0=消灯)も定義済みです。  
> USB-CDC の通信中は約 100ms のアクティビティパルスが variant 側から上書きされる点も 32U4 コアと同じ挙動です。  
> Tx LED が示すのはホストが受け取れるデータだけです。  
> ポート未オープン(DTR なし)やバスのサスペンド中(ケーブル抜去・ホストのスリープ)は `Serial` への書き込みを捨て、  
> バスが止まった時点で残っているパルスは即座に終了するので、Leonardo と同様、ケーブルを抜いた後に LED が点いたままになることはありません。  
> 

---

## ソフトウェア互換性(Pro Micro)

- Tachi は Pro Micro からの移植の手間を最小化することを目指しています。
- 基本的には旧 megaAVR とほぼ同一の命令を持ちます。

>  
> レジスタ構成やピン番号は大幅に変化しているため、それらを直接操作するプログラムの移植は難易度が高くなります。  
>  

---

## 公式ドキュメント

- AVR64DU32 製品ページ: <https://www.microchip.com/en-us/product/AVR64DU32>
- データシート: DS40002548B(AVR64DU32)
