# WazamonoCore

[English](README.md) | **日本語**

**Wazamono(業物)シリーズ専用 Arduino コア**
USB ネイティブな新世代 AVR(AVR DU シリーズ)を搭載した Arduino 互換ボード「Wazamono」シリーズのためのボードサポートパッケージ(Arduino core)です。

![platform](https://img.shields.io/badge/platform-AVR%20DU-blue)
![license](https://img.shields.io/badge/license-LGPL--2.1-green)
![version](https://img.shields.io/badge/core-v0.0.7-orange)
![based on](https://img.shields.io/badge/based%20on-DxCore-lightgrey)

  
Wazamono シリーズは、定番の Arduino 互換ボードを **USB を内蔵した新世代 AVR** で置き換えることを目指したボード群です。  
USB-シリアル変換チップを別途搭載せず、マイコン単体で PC と直接つながります。  
WazamonoCore は、これらのボードを Arduino IDE で開発するための専用コアで、  
[DxCore](https://github.com/SpenceKonde/DxCore) をベースに **Wazamono シリーズに必要な部分だけを残して再構成** しています。  
 
⚠️ **開発版(0.0.7 系)です。** API・ボード定義・ブートローダは予告なく変更されることがあります。  
 

---

## 対応ボード

| ボード | MCU | フォームファクタ | 状態 |
|--------|-----|------------------|------|
| [**Wazamono 太刀(Tachi)**](megaavr/extras/WazamonoTachi.ja.md) | AVR64DU32 | Pro Micro 互換 / USB-C | 🔧 試作中 |
| [**Wazamono 剣(Tsurugi)**](megaavr/extras/WazamonoTsurugi.ja.md) | AVR64DU32 | Uno R3 互換 / USB-C | 🔧 試作中  |
| [**Wazamono 苦無(Kunai)**](megaavr/extras/WazamonoKunai.ja.md) | AVR32DU20 | XIAO 互換 / USB-C | 🔧 試作中 |

>  
> このコアには **Tachi**、**Tsurugi**、**Kunai**の variant が含まれています。  
>  

---

## 心臓部 - AVR DU シリーズ

Wazamono シリーズは全機種が USB を内蔵した新世代 AVR「**AVR DU**」を採用しています。  
USB-シリアル変換チップなしで PC と直接通信できることが最大の特長です。  
Tachi と Tsurugi は **AVR64DU32**、小型の Kunai は **AVR32DU20** を搭載します。  

| 項目 | AVR64DU32 | AVR32DU20 |
|------|------|------|
| Flash | 64 KB | 32 KB |
| SRAM | 8 KB | 4 KB |
| EEPROM | 256 B | 256 B |
| USERROW | 512 B | 512 B |
| 動作クロック | 24 MHz (12/16/20/24 MHz 選択可) | 24 MHz (12/16/20/24 MHz 選択可) |
| USB | USB 2.0 Full-Speed | USB 2.0 Full-Speed |
| ADC | 10-bit 170ksps 21ch | 10-bit 170ksps 11ch |
| USART | 2 | 2 |
| SPI | 2(1つはスレーブ可)| 2(1つはスレーブ可)|
| I2C | 1 | 1 |
| CCL(LUT) | 4 | 3 |
| イベントシステム | 6 ch | 4 ch |
| アナログコンパレータ(AC) | 1 | 1 |

<sub>諸元はデータシート DS40002548A(AVR64DU28/32)/ DS40002576(AVR16/32DU ファミリ)に基づく。</sub> 

---

## 特長

- **基礎性能の向上** - 動作クロック1.5倍、命令処理の高速化、
- **記憶領域の刷新** - 新しく USERROW / Flash などの記憶領域が追加(一方 EEPROM 容量は 256 B へ減少)。
- **USB ネイティブ** - 追加の USB-シリアル変換チップが不要。`Serial` がそのまま USB仮想シリアルポートになります。
- **USB ブートローダ** - USB-CDC(STK500v1)経由でスケッチを書き込み。
- **HID / MIDI 対応** - USB キーボード・マウス等の HID、および USB-MIDI などをサポート。
- **高い互換性** - 同系統の MCU を採用しているため UnoR3 や ProMicro のコードをほぼそのまま実装可能。
- **各ピンの出力能力** - ピンあたりの電流出力は 20 mA を維持しており、UnoR4 の 8 mA では動かせない外部機器も動作可能。
- **多数のピンでアナログ入力に対応** - 全てのデジタル入出力ピンでアナログ値の読取りが可能(Kunai のみ一部なし)。
- **UPDI 対応** - UPDI デバッガーなどで動作中の MCU にアクセス可能。
- **ネイティブ avr-gcc 対応** - DxCore と異なる点として最新の avr-gcc コンパイラを使用(今後も順次更新されます)。
- **64 bit 浮動小数点演算対応** - プログラムサイズは大きくなりますが 64 bit 浮動小数を扱えます(long doubleとして実装)。
- **電源制御は主に日本製部品を採用** - 主に電源制御周りのICは Torex 製で統一されています。
- **USB 電源保護に理想ダイオードを採用** - USB バスパワーで使用する時も電圧ロスがほぼ無い DC5V を供給できます。

---

## インストール

### ボードマネージャ経由(推奨)

1. Arduino IDE の **ファイル > 基本設定 > 追加のボードマネージャの URL** に以下を追加します。

   ```
   https://wazamono.ws-asahi.net/package_wazamono_index.json
   ```

2. **ツール > ボード > ボードマネージャ** で「**Wazamono**」を検索し、
   **Wazamono Boards (AVR DU series)** をインストールします。

3. コア本体に加えて、専用ツールチェーン(avr-gcc 15.2.0 / avrdude 8.1)が
   自動的にダウンロード・設定されます。追加の設定は不要です。

詳しい手順・手動インストール(開発者向け)は [Installation.md](Installation.md) を参照してください。

---

### 必要環境

- Arduino IDE 1.8.13 以降、または 2.x
- ブートローダーの書き換えにはUPDI プログラマ(PICkit 4/5、Atmel-ICE、jtag2updi 等)が必要になります。

>  
> Linux をお使いの場合、Arduino IDE は必ず [arduino.cc](https://www.arduino.cc) 配布版を使用してください。  
> ディストリのパッケージマネージャ版は改変されており、正常に動作しません。  
>  

---

## クイックスタート

1. **ツール > ボード > WazamonoCore** から使用したい機種を選択
2. USB ケーブルで接続し、書き込み

**Lチカ:**
```cpp
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
}
void loop() {
  digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
  delay(500);
}
```

**USB シリアル:**
```cpp
void setup() {
  Serial.begin(115200);
}
void loop() {
  Serial.println(millis());
  delay(1000);
}
```

---

## ボード / MCU 識別マクロ

| マクロ |  用途 |
|--------|------|
| `ARDUINO_AVR_TSURUGI` | ボード識別用 |
| `ARDUINO_AVR_TACHI` | ボード識別用 |
| `ARDUINO_AVR_KUNAI` | ボード識別用 |
| `__AVR_AVR64DU32__` | MCU 識別用 |
| `__AVR_AVR32DU20__` | MCU 識別用 |
| `__AVR_DU__` | 製品グループ `"DU"` 識別用 |


---

## VID / PID

VID および PID についてはまだ未確定で、現時点では pid.codes によって提供されている開発用 ID が割り当てられています。  
VID は 0x1209 で共通です。  

| ボード | ブートローダー PID | アプリケーション PID |
|-------|-------------------|---------------------|
| Tsurugi |  0x0007 | 0x0008 |
| Tachi | 0x0005 | 0x0006 |
| Kunai | 0x0009 | 0x000A |

---

## 書き込み

1. ボードを USB で接続します。
2. Arduino IDE からスケッチを書き込みます。書き込み開始時に **1200bps タッチ**が行われ、USB CDC ブートローダへ自動遷移します。
3. 自動遷移しない場合は、**リセットボタンのダブルタップ**でブートローダに入れます。

初回のみ、または USB ブートローダを書き込み直す場合は、UPDI プログラマ(PICkit 4/5、Atmel-ICE、jtag2updi 等)を UPDI ピンに接続して書き込みます。

---

### クロックオートチューンの実測

AVR DU の OSCHF は USB の SOF を基準に自らの周波数を補正する機能(オートチューン)を持ち、  
コアは USB 初期化時にこれを有効にしています(Incremental 算法)。他のモダン AVR には無い DU 固有の機能です。  
Tachi と Kunai で、外部基準に対して周波数を連続測定した結果をまとめます。  
Tsurugi では、この結果がシステムクロックに当てはまるのは内蔵クロックを選んだ場合だけです。  
USB クロックはどちらの設定でもこの挙動になります。  

| 状態 | 周波数の精度(実測) |
|------|---------------------|
| USB 接続中 | **±0.12% 以内**。温度が変わっても追従して維持 |
| USB 接続後に切断 | 切断時点の補正値を保持。以後は温度に応じてずれる |
| USB 未接続| 工場校正のみ。データシート上の保証は ±2% |

- **運用中も追従します。** 補正は列挙時だけでなく、USB 接続中は常に働きます。  
周波数が約 ±0.1% の不感帯を外れると 1 段ずつ戻します。  
ダイ温度センサーの読みで最大約 15 °C の幅の温度変化を与えた時、周波数は ±0.12% 以内に保たれました(USB フルスピードの許容は ±0.25%)。  
- **補正は段差で行われます。** 1 段は約 0.07%(上げ)/約 0.04%(下げ)で、USB 接続中はこの大きさの周波数の段差が随時起こり得ます。  
`millis()` や UART には影響しない大きさですが、周波数の短期安定性そのものが必要な用途では考慮してください。

---

### クロック速度の選択肢

Arduino IDE の「ツール > Clock Speed」で次の 5 つを選べます。

| メニュー | F_CPU | 主な用途 |
|---------|-------|---------|
| 24 MHz external | 24 MHz | 水晶の周波数精度で動作（Tsurugiのみ） |
| 24 MHz internal | 24 MHz | 水晶を使わずに動作させる場合 |
| 20 MHz internal | 20 MHz | 20 MHz 系 AVR(ATtiny 等)とのタイミング互換 |
| 16 MHz internal | 16 MHz | classic AVR(16 MHz)とのタイミング互換、省電力 |
| 12 MHz internal | 12 MHz | 省電力(USB を使う場合の下限) |

>  
> USB の 48 MHz(CLK_USB)は OSCHF の固定 4 MHz 出力と PLL48M から作られ、主クロック(CLK_PER)とは独立です。  
> CLK_PER は 12 MHz 以上が必要なので(DS40002548B 28.3.1.1)、上記のどのクロックでも USB-CDC は動作します。  
> PWM の周波数と `delayMicroseconds()` などの時間処理は F_CPU に追従します。  
> `millis()` / `micros()` はどの選択肢でも正しく動作します。  
> 実機での動作確認は 24 MHz を中心に行っています。  
>  
> internal の各設定は水晶を一切使いません。
> 低い周波数で動かす場合や、水晶が故障してもスケッチを動かし続けたい場合はこちらを選んでください。  
>  

## ライセンスとクレジット

>  
> WazamonoCore は [DxCore](https://github.com/SpenceKonde/DxCore)(© Spence Konde、LGPL 2.1)から派生した **製品専用フォーク**です。  
> 本コアも **LGPL 2.1** で配布されます。  
>  

- ベースコア: **DxCore** - © Spence Konde 2021–2022、および各 Arduino コア
- Wazamono 向けカスタマイズ・USB スタック・ボード定義: © Workshop Asahi 2026
- 「Wazamono(業物)」「Tachi(太刀)」「Tsurugi(剣)」「Kunai(苦無)」は Workshop Asahi の製品名です

>  
> ライセンス全文は [LICENSE.md](LICENSE.md) を参照してください。  
> 一部のファイル・ライブラリは別ライセンスで提供される場合があり、その旨は各ファイル先頭に記載されています。  
>  