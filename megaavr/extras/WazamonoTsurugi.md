# Wazamono Tsurugi (剣)

**English** | [日本語](WazamonoTsurugi.ja.md)

**Arduino Uno R3 compatible — AVR64DU32 / USB-C**

Wazamono Tsurugi is a redesign of the Arduino Uno R3 form factor around the `AVR64DU32`, an AVR with native USB.  
Where the Uno R3 needed a separate USB-to-serial chip, Tsurugi's microcontroller connects directly to the PC over USB-C.  
Its USB functionality is close to that of the Leonardo, but due to hardware constraints the dedicated SPI header pins are not independent from GPIO.  
It also carries a **DC jack input (up to 24 V) with a synchronous buck converter**, intended for industrial use.  
 
This page is the documentation for Wazamono Tsurugi. For an overview of the core as a whole, see the [README](../../README.md).  
**Status: prototype.** Pin definitions and the bootloader may change.  
 

---

## Overview

| Item | Detail |
|------|--------|
| MCU | AVR64DU32 |
| Form factor | Uno R3 compatible |
| USB | USB-C (USB 2.0 Full-Speed, built into the MCU) |
| Clock | 24 MHz crystal (on-board; the internal oscillator is also selectable) |
| Power | USB 5 V / DC jack 7–24 V DC |
| Upload | USB CDC bootloader (STK500v1) |

---

## Board specifications (AVR64DU32)

| Item | Value |
|------|-------|
| Flash | 64 KB (60 KB for sketches / 4 KB USB bootloader) |
| SRAM | 8 KB |
| EEPROM | 256 B |
| USERROW | 512 B |
| Max. operating frequency | 24 MHz |
| USB | USB 2.0 Full-Speed device |
| USB endpoints | IN 16 / OUT 16 (32 total) |
| ADC | 10-bit 170 ksps × 1 |
| Timers | 16-bit TCA0 × 1 / 16-bit TCB × 2 |
| USART | 2 |
| SPI | 2 |
| I2C | 1 |
| External interrupts | All pins |
| CCL (LUT) | 4 |
| Event system | 6 channels |
| Analog comparator (AC) | 1 |

<sub>Figures are from datasheet DS40002548A (AVR64DU32). Sketch Flash size and SRAM size are the values configured in boards.txt.</sub>

---

## Comparison with the ATmega328P (Arduino Uno R3) and ATmega32U4 (Arduino Leonardo)

The Arduino Uno R3 that Wazamono Tsurugi replaces uses the **ATmega328P** (no native USB / 8-bit MCU).  
The **ATmega32U4** (native USB / 8-bit MCU), which is close in performance, is included for comparison as well.  
The AVR64DU32 is a new-generation **AVRxt core** with built-in USB and stronger clock, memory, and peripherals across the board.  

| Item | Wazamono Tsurugi (AVR64DU32) | Arduino Uno R3 (ATmega328P) | Arduino Leonardo (ATmega32U4) |
|------|------------------------------|------------------------------|------------------------------|
| Core | AVRxt (improved instruction timing) | Classic AVR | Classic AVR |
| Max. clock | 24 MHz | 16 MHz | 16 MHz |
| USB | Built into the MCU (no converter chip) | None (separate USB chip on the board) | Built into the MCU (no converter chip) |
| Flash | 64 KB | 32 KB | 32 KB |
| SRAM | 8 KB | 2 KB | 2.5 KB |
| EEPROM | 256 B | 1 KB | 1 KB |
| USERROW | 512 B | - | - |
| ADC | 10-bit 170 ksps, 21 ch | 10-bit 9.6 ksps, 6 ch | 10-bit 9.6 ksps, 12 ch |
| Timers | 16-bit × 3 (TCA0 + TCB × 2) | 16-bit × 1 + 8-bit × 2 | 16-bit × 2 + 8-bit × 1 + 10-bit × 1 |
| USART | 2 | 1 | 1 |
| SPI | 2 (one can act as client) | 1 (no client mode) | 1 (no client mode) |
| I2C | 1 | 1 | 1 |
| External interrupts | All pins | 2 | 4 | 
| CCL (LUT) | 4 | None | None |
| Event system | 6 ch | None | None |
| Analog comparator (AC) | 1 | None | None |

---

## Comparison with the RA4M1 (Arduino Uno R4)

Compared with the Renesas RA4M1 in the Uno R4, the AVR64DU32 falls short in most respects.  
There are, however, a few areas where the AVR64DU32 comes out ahead.  

| Item | Wazamono Tsurugi (AVR64DU32) | Arduino Uno R4 (RA4M1) |
|------|------------------------------|------------------------------|
| Core | 8-bit AVRxt | 32-bit Arm Cortex-M4 |
| Max. clock | 24 MHz | 48 MHz |
| Operating voltage | 1.8–5.5 V | 1.6–5.5 V |
| USB | Built into the MCU (no converter chip) | Built into the MCU (no converter chip) |
| Flash | 64 KB | 256 KB |
| SRAM | 8 KB | 32 KB |
| EEPROM | 256 B | None (8 KB data flash, emulated by the core) |
| ADC | 10-bit 170 ksps, 21 ch | 14-bit, 18 ch |
| DAC | None | 12-bit × 1 |
| Timers | 16-bit × 3 (TCA0 + TCB × 2) | 32-bit × 2 + 16-bit × 6 (GPT) + 16-bit × 2 (AGT) |
| USART | 2 | 4 (SCI) |
| SPI | 2 (1 can act as client) | 2 (both can act as client) + 4 (SCI) |
| I2C | 1 | 2 + 4 (SCI) |
| External interrupts | **All pins** | 12 |
| CCL (LUT) | **4** | None |
| Event system | 6 ch | Yes (ELC) |
| Analog comparator (AC) | 1 | 2 (ACMPLP) |
| GPIO drive capability | **20 mA** | 4–8 mA / only part 20mA |

<sub>RA4M1 figures are from the Renesas RA4M1 Group Datasheet (R01DS0355) for the 64-pin R7FA4M1AB3CFM used on the Uno R4.</sub>

---

### Main performance advantages

- **USB built into the MCU** — The Uno R3 carried a separate USB-to-serial chip; Tsurugi does not need one.  
  `Serial` is the USB CDC virtual serial port as-is, and the board can also act as USB HID (keyboard/mouse) or USB-MIDI.  
- **Clock and processing speed** — 24 MHz operation (1.5× the Uno's 16 MHz), and
  the AVRxt core has improved timing on some instructions, giving roughly 12% higher benchmark scores at the same clock.  
- **Memory** — 2× the Flash (64 KB), 4× the SRAM (8 KB).  
- **New-generation peripherals** — CCL (4 logic blocks) and the event system (6 channels) allow hardware signal processing without the CPU.  
- **Analog input** — ADC channels increase to 21, so every GPIO supports analog input.  
- **Drive capability per pin** — The robust AVR I/O can source/sink in the 20 mA class.  
- **Additional UART** — Two hardware UARTs are available.  
- **RS-422/485** — RS-485 communication is possible using the USART (an external transceiver chip is required).  
- **Wide input voltage range** — Up to 24 V can be fed through the DC jack; the on-board buck converter generates 5 V.  

---

### Points to note

- **The ATmega328P / ATmega32U4 have more EEPROM** (1 KB vs. 256 B).
- Applications that store a lot of non-volatile data may need to revisit their storage strategy (User Row or Flash; see "Data storage areas" below).

---

## Data storage areas

The AVR64DU32 has several non-volatile memory areas for different purposes.  
EEPROM is smaller than on the ATmega (256 B), but new areas such as **USERROW (user row)** are available instead.  

| Area | Size | Erase unit | Endurance | On chip erase (re-upload) | Library |
|------|------|------------|-----------|---------------------------|---------|
| EEPROM | 256 B | Byte (1–32 B) | 100,000 cycles | Erased (can be preserved with the EESAVE fuse) | `EEPROM.h` |
| USERROW | 512 B | Whole 512 B page | 1,000 cycles | **Preserved** | `USERSIG.h` |
| Flash (APPDATA) | Free space in the sketch area | 512 B page | 1,000 cycles | Erased | `Flash.h` |
| SIGROW | Read-only | — | — | — | Contains the factory-programmed 16-byte unique serial number |

<sub>Memory specifications and endurance figures are from datasheet DS40002548A (§8 Memories / §11 NVMCTRL / Electrical Characteristics).</sub>

---

## Benchmarks

Benchmark results against other compatible boards.   
Each results are averaged of 5 times.  

| Board | MCU | Clock(MHz) | CoreMark 1.0 Iter./Sec | EmbeddedLinpack MFLOPS | Original Shieve Iter./Sec |
|-------|-----|------------|------------------------|------------------------|---------------------------|
| Tsurugi | AVR64DU32 | 24 | 14.18 | 0.13 | 18.91 |
| Arduino Uno R3 | ATmega328P | 16 | (did not run) | 0.08 | 11.66 |
| Arduino Leonardo | ATmega32U4 | 16 | (did not write) | 0.08 | 11.59 |
| Arduino Uno R4 | RA4M1 | 48 | 81.78 | 2.87 | 140.01 |


---

## Pin mapping

The numbering matches the Arduino Uno R3.  
Every external pin is connected to the ADC.  
Basic pin numbers are identical to the Uno R3; pins that originally lacked an ADC channel have been given new analog pin numbers.  
The layout therefore differs considerably from the Leonardo.  

| Pin | MCU | Alias | ADC ch | Main functions |
|-----|-----|-------|--------|----------------|
| D0 | PA5 | A6 | AIN25 | **RX** (Serial1) / **MOSI** (SPI1) |
| D1 | PA4 | A7 | AIN24 | **TX** (Serial1) / **MISO** (SPI1) |
| D2 | PA7 | A8 | AIN27 | **XDIR** (Serial1) / **OUT** (AnalogComp) / EVOUTA / CLKOUT |
| D3 | PA6 | A9 | AIN26 | ~PWM (TCB1 + LUT0) / **XCK** (Serial1) / **CLK** (SPI1) |
| D4 | PC3 | A10 | AIN31 | ~PWM (TCB1 + LUT1) |
| D5 | PD0 | A11 | AIN0 | ~PWM (TCA0 WO0) / **IN0** (CustomLogic) |
| D6 | PD1 | A12 | AIN1 | ~PWM (TCA0 WO1) / **IN1** (CustomLogic) |
| D7 | PF5 | A13 | AIN21 | ~PWM (**TCB1 WO direct**, exclusive) |
| D8 | PF4 | A14 | AIN20 | - |
| D9 | PD2 | A15 | AIN2 | ~PWM (TCA0 WO2) / **IN2** (CustomLogic) / **P** (AnalogComp) / EVOUTD |
| D10 | PD3 | A16 | AIN3 | ~PWM (TCA0 WO3) / **OUT** (CustomLogic) / **N** (AnalogComp) |
| D11 | PD4 | A17 | AIN4 | ~PWM (TCA0 WO4) / **MOSI** (SPI) |
| D12 | PD5 | A18 | AIN5 | ~PWM (TCA0 WO5) / **MISO** (SPI) |
| D13 | PD6 | A19 | AIN6 | LED_BUILTIN / **SCK** (SPI) / **TX** (Serial2) |
| AREF | PD7 | D20 / A20 | AIN7 | AREF **(shared with GPIO)** / **SS** (SPI) / **RX** (Serial2) |
| A0 | PF0 | D14 | AIN16 | **IN0** (CustomLogic1) |
| A1 | PF1 | D15 | AIN17 | **IN1** (CustomLogic1) |
| A2 | PF2 | D16 | AIN18 | **IN2** (CustomLogic1) / EVOUTF |
| A3 | PF3 | D17 | AIN19 | **OUT** (CustomLogic1) |
| A4 | PA2 | D18 | AIN22 | **SDA** (I2C) |
| A5 | PA3 | D19 | AIN23 | **SCL** (I2C) |

>  
> **PWM on D3 / D4 / D7 is mutually exclusive.**  
> A single TCB1 waveform is routed to one of these pins, so the pin most recently written with `analogWrite()` becomes the output (default: D3).  
> Three different PWM signals cannot be produced at once; frequency and duty are shared by all three pins.  
> When TCB1 is taken by `tone()` or similar, PWM is disabled on all three.  
>  
> **AREF can be used as GPIO D20 / A20 or as the SPI SS (client side).**  
> These functions are mutually exclusive.  
>  
> **PA0 / PA1 carry the 24 MHz crystal** and have no Arduino pin number (see [Clock](#clock)).  
>  

---

### Serial ports

| Object | Hardware | Pins | Notes |
|--------|----------|------|-------|
| `Serial` | USB CDC | USB-C | Serial monitor (virtual COM) |
| `Serial1` | USART0 | D0 (RX) / D1 (TX) | Uno R3 compatible hardware UART |
| `Serial2` | USART1 | AREF (RX) / D13 (TX) | Additional UART |

>  
> Serial1 can be combined with XCK (D3) / XDIR (D2) for **RS-485 direction control or SPI host mode**.  
>  
> `Serial` is defined as an alias of `USBSerial` and uses USB-CDC.  
>  

---

### SPI

| Object | SPI | SPI1 |
| Signal | Pin (client capable) | Pin (host only) |
|--------|------|------|
| MOSI | D11 | D0 |
| MISO | D12 | D1 |
| SCK | D13 | D3 |
| SS | AREF | None |

>  
> **Client (receiver) operation:** Because the hardware SS (AREF) is on a real pin,  
> the bundled **SPISlave library** (ESP8266-compatible API) lets the board act as an SPI client.  
> While it does, AREF becomes the SS input and is mutually exclusive with the external reference (`analogReference(EXTERNAL)`), GPIO D20/A20, and Serial2.  
>  
> See [libraries/SPISlave](../libraries/SPISlave/README.md) for details.  
>  
>  

>  
> **SPI clock note:** The AVR DU SPI prescaler only offers /2, /4, /8 ..., so at 24 MHz a `SPISettings(14000000)` request rounds to **12 MHz** - faster than the Uno R3 (8 MHz).  
> W5100-based Ethernet shields cannot follow that speed, so the bundled **Ethernet library** requests 8 MHz instead (works at 12/16/20/24 MHz).  
> Uno R3 Ethernet shields plug in directly with CS = D10 (W5100) / D4 (SD card). D13 (SCK) is shared with Serial2 TX, so do not open Serial2 while Ethernet/SD is in use.  
> Other SPI devices whose Uno-oriented libraries request around 14 MHz may show the same problem.  
>  

---

### I2C (Wire)

| Signal | Pin |
|--------|-----|
| SDA | A4 |
| SCL | A5 |

>  
> Located on A4/A5, the same as the Uno R3. **This differs from the Leonardo.**  
> A plain `Wire.begin()` works as-is.  
>  

---

### PWM (`analogWrite()`)

- **D5 / D6 / D9 / D10 / D11 / D12** - TCA0
- **D3 / D4 / D7** - The 8-bit PWM waveform of TCB1, output directly or via a LUT (mutually exclusive)
- Compared with the Uno R3, PWM has been added on D12.

>  
> **Exclusive PWM:** While TCB1 is in use for something else, `analogWrite(D3)` (or D4, D7) gives up PWM and falls back to a plain HIGH/LOW output (threshold 127).  
> - `tone()` uses TCB1, so PWM on D3, D4, and D7 stops while it is running.  
> This corresponds to Timer2 on the Uno R3 (D3 and D11 stop while `tone()` is running).  
>  

---

### Analog input

- 10-bit ADC
- **A0–A5** on the Uno R3 header (= D14–D19)
- Every digital pin also has an ADC channel and can be referenced as A6–A20

> 
> There are many input channels but only one ADC, so calling `analogRead` on many channels in quick succession degrades stability (same behavior as the megaAVR).
> 

---

### Clock output (CLKOUT)

- The main clock (CLK_PER) can be output on **D2**. Useful for clocking external ICs, synchronizing with another MCU, or measuring the actual clock.
- The bundled **ClockOut library** turns it on and off with `ClockOut.begin()` / `ClockOut.end()` (see [libraries/ClockOut](../libraries/ClockOut/README.md)).

>  
> A continuous 24 MHz square wave is an EMI source; enable it only for as long as needed.  
> D2 is shared with the AC0 output and EVOUTA, so `begin()` returns `false` while either of those is in use.  
>  

---

## Clock

- Tsurugi carries a **24 MHz crystal** (X1, Epson TSX-3225) on PA0 / PA1 (XTALHF1 / XTALHF2). It is the **default system clock**; the internal OSCHF can be selected instead (see the options below).
- The 48 MHz USB clock (CLK_USB) is generated by the internal PLL48M from the internal OSCHF, independently of the crystal. While USB is connected, OSCHF tracks the USB SOF (a 1 ms signal timed by the host's crystal), so USB works to specification with either clock option (see "Measured auto-tune behaviour" below).

---

### On-board crystal

| Item | Value |
|------|-------|
| Part | Epson TSX-3225, 24 MHz (X1E0000210127) |
| Frequency tolerance | ±10 ppm at 25 °C |
| Frequency vs. temperature | ±20 ppm, −40 to +85 °C |
| Internal oscillator, for comparison | ±2% guaranteed by the datasheet; see the measurements below |

<sub>Crystal figures are the manufacturer's specification for the crystal alone; aging and the board's load capacitance add to them. The frequency of the assembled board has not been characterised yet.</sub>

- **PA0 / PA1 belong to the crystal under every clock option.** They have no Arduino pin number and cannot be used as GPIO, even when an internal clock is selected, because the crystal and its load capacitors stay connected to them.  
- **Start-up:** as on every AVR DU, the MCU comes out of reset on the internal oscillator (4 MHz) and the core switches to the crystal before `setup()` runs. The bootloader always runs on the internal oscillator.  
- **The auto-tune steps described below do not reach the system clock** while the crystal is selected: `millis()`, PWM, UART and CLKOUT are timed by the crystal, and only the USB clock follows OSCHF.  
- **If the crystal does not start,** the sketch does not run and LED_BUILTIN (D13) repeats a pattern with **three** short flashes; if it stops during operation (clock failure detection), the pattern has **four** short flashes. See [Ref_Clocks.md](Ref_Clocks.md#blink-codes-dxcore-only).  
  The board can still be re-programmed in that state: double-tap the reset button to enter the bootloader, then upload with one of the internal clock options.  

---

### Measured auto-tune behaviour

The AVR DU's OSCHF can correct its own frequency against USB SOF (auto-tune),  
and the core enables it when USB is initialised (Incremental algorithm).  
No other modern AVR has this. Below is what was measured on the Tachi and Kunai against an external reference.  
On Tsurugi these figures apply to the system clock only when an internal clock option is selected; the USB clock behaves this way with either option.  

| State | Frequency accuracy (measured) |
|-------|-------------------------------|
| USB connected | **Within ±0.12%**, maintained as temperature changes |
| USB connected, then disconnected | Holds the correction in effect at disconnect; drifts with temperature afterwards |
| USB disconnected | Factory calibration only. −0.44 to +0.08% across the some boards measured (datasheet guarantee: ±2%) |

- **It keeps tracking during operation.** Correction is not limited to enumeration;  
it stays active while USB is connected. Whenever the frequency leaves a dead band of roughly ±0.1%,  
it is stepped back one step at a time.  
Across temperature swings of up to about 15 °C as read by the die sensor (heating, then cooling with an ice pack),  
all three boards stayed within ±0.12% (USB full speed allows ±0.25%).  
- **Correction happens in steps.** One step is about 0.07% (up) / about 0.04% (down), so while USB is connected,  
frequency steps of this size can occur at any time.  
That is far too small to affect `millis()` or UART, but take it into account where short-term frequency stability itself matters.  
- **Without USB there is no tracking.** The internal oscillator runs faster as it warms, by about +0.015 to +0.035% per °C (from the change in the sensor reading).  
That is ample for UART (tolerance roughly ±2%), but not for applications that need absolute frequency accuracy.  

---

### Clock speed options

Five settings are available under **Tools > Clock Speed** in the Arduino IDE.

| Menu | F_CPU | Typical use |
|------|-------|-------------|
| 24 MHz crystal (on-board X1) (default) | 24 MHz | Normal use; frequency accuracy of the crystal |
| 24 MHz internal | 24 MHz | Running without the crystal (see the note below) |
| 20 MHz internal | 20 MHz | Timing compatibility with 20 MHz AVRs (e.g. ATtiny) |
| 16 MHz internal | 16 MHz | Timing compatibility with classic AVR (16 MHz), lower power |
| 12 MHz internal | 12 MHz | Lower power (the minimum when USB is in use) |

>  
> The 48 MHz USB clock (CLK_USB) is generated from OSCHF's fixed 4 MHz tap and PLL48M, independent of the main clock (CLK_PER).  
> CLK_PER only needs to be 12 MHz or higher (DS40002548B 28.3.1.1), so USB-CDC works with every option above.  
> PWM frequency and timing functions such as `delayMicroseconds()` follow F_CPU.  
> `millis()` / `micros()` work correctly with every option.  
> On-hardware testing has been done mainly at 24 MHz.  
>  
> The internal options do not use the crystal at all: the oscillator driver stays off and PA0 / PA1 are left as inputs.  
> They are the ones to choose for the lower speeds, and for a sketch that has to keep running if the crystal fails.  
>  

---

## Power

Tsurugi has **two power inputs**, either of which can supply the 5 V rail.

- **USB-C (5 V):** Protected against reverse current by an ideal diode; supplies 5 V without damaging the host.
- **DC jack (up to 24 V):** Fed through a 5.5/2.1 mm DC jack, protected against reverse polarity by a Schottky diode, then a **synchronous buck converter** generates 5 V DC at 600 mA.
- **3.3 V (for shield pins):** On-board LDO.

>  
> On paper the +5 V supply capability is below the Uno R3 (5 V, 1 A), but when powered from 9 V or more the Uno R3 / Leonardo lose capacity to heat.  
> Tsurugi's buck converter delivers a stable 600 mA at any input voltage, so above 9 V the situation reverses in Tsurugi's favor.  
> Around 7 V it stays below the Uno R3's capacity.  
>  

---

## LEDs and switches

| Part | Color | Connection | Purpose |
|------|-------|------------|---------|
| Power LED | Green | Power rail | Power indicator |
| LED_BUILTIN | White | D13 (active-HIGH) | User LED (the core uses it only for the clock-failure blink code) |
| Reset | RESET | Tactile switch |

>  
> Tsurugi has **no TX / RX activity LEDs**: their pins (PA0 / PA1) carry the 24 MHz crystal.  
> `LED_BUILTIN_TX` / `LED_BUILTIN_RX`, `TXLED0/1` / `RXLED0/1` and `D30` / `D31` are therefore not defined on this board.  
> A sketch written for the Leonardo / Pro Micro that uses them can guard the code with `#ifdef LED_BUILTIN_TX`.  
>  
> LED_BUILTIN (D13) is shared with SPI SCK, so, as on the Uno R3, the LED flickers with SCK traffic while SPI is in use.  
>  

---

## Uploading

1. Connect the board over USB.
2. Upload the sketch from the Arduino IDE. A **1200 bps touch** is performed at the start of the upload and the board enters the USB CDC bootloader automatically.
3. If it does not enter the bootloader automatically, **double-tap the reset button**.

For the first flash, or to rewrite the USB bootloader, connect a UPDI programmer (PICkit 4/5, Atmel-ICE, jtag2updi, etc.) to the UPDI pin.

<sub>The development VID/PID is from the pid.codes test range (application `0x1209:0x0008` / bootloader `0x1209:0x0007`).</sub>

---

## Board / MCU identification macros

| Macro | Purpose |
|-------|---------|
| `ARDUINO_AVR_TSURUGI` | Board identification |
| `__AVR_AVR64DU32__` | MCU identification |
| `__AVR_DU__` | Product group `"DU"` identification |

---

## Software compatibility (Arduino Uno R3)

- Tsurugi aims to minimize the effort of porting from the Uno R3 / Leonardo.  
- The instruction set is essentially the same as the classic megaAVR.  
- Compared with the Uno R3, `Serial` is pure USB-CDC.  
  D0 / D1 are available as `Serial1` (as on the Leonardo).  

>  
> The register layout has changed substantially, so porting code that manipulates registers directly is considerably harder.  
>  

---

## Main components

>  
> The final BOM and schematic for Tsurugi are in preparation and will be added to this page once fixed.  
>  

---

## Official documentation

- AVR64DU32 product page: <https://www.microchip.com/en-us/product/AVR64DU32>
- Datasheet: DS40002548B (AVR64DU32)
