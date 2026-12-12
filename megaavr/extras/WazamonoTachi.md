# Wazamono Tachi (太刀)

**English** | [日本語](WazamonoTachi.ja.md)

**Pro Micro compatible — AVR64DU32 / USB-C**

Wazamono Tachi is a redesign of the SparkFun Pro Micro form factor around the `AVR64DU32`, an AVR with native USB.  
There is no USB-to-serial converter chip; the microcontroller itself connects directly to the PC over USB-C.  
  
This page is the documentation for Wazamono Tachi. For an overview of the core as a whole, see the [README](../../README.md).  

---

## Overview

| Item | Detail |
|------|--------|
| MCU | AVR64DU32 |
| Form factor | SparkFun Pro Micro compatible |
| USB | USB-C (USB 2.0 Full-Speed, built into the MCU) |
| Clock | 24 MHz crystal (on-board; the internal oscillator is also selectable) |
| Power | USB 5 V / VIN input 5.5–24 V (operating voltage selectable between 5 V and 3.3 V with JP1) |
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
| Timers | TCA0 × 1 / TCB × 2 |
| USART | 2 |
| SPI | 2 |
| I2C | 1 |
| External interrupts | All pins |
| CCL (LUT) | 4 |
| Event system | 6 channels |
| Analog comparator (AC) | 1 |

<sub>Memory specifications and endurance figures are from datasheet DS40002548A (§8 Memories / §11 NVMCTRL / Electrical Characteristics).</sub>

---

## Comparison with the ATmega32U4 (Pro Micro)

The Pro Micro that Wazamono Tachi replaces uses the **ATmega32U4**.  
The Pro Micro is also a USB-native AVR, but the AVR64DU32 is a new-generation **AVRxt core**  
with substantially stronger clock, memory, and peripherals.  
It can also **switch between 5 V and 3.3 V operation on the same board**.   

| Item | Wazamono Tachi (AVR64DU32) | Pro Micro (ATmega32U4) |
|------|----------------------------|------------------------|
| Core | AVRxt (improved instruction timing) | Classic AVR |
| Max. clock | 24 MHz (over the full 1.8–5.5 V range) | 16 MHz (≥ 4.5 V) / typically 8 MHz at 3.3 V |
| Operating voltage | 5 V / 3.3 V (no component change) | 5 V / 3.3 V (component change required) |
| Flash | 64 KB | 32 KB |
| SRAM | 8 KB | 2.5 KB |
| EEPROM | 256 B | 1 KB |
| USERROW | 512 B | - |
| ADC | 10-bit 170 ksps, 21 ch | 10-bit 9.6 ksps, 12 ch |
| Timers | 16-bit × 3 (TCA0 + TCB × 2) | 16-bit × 2 + 8-bit × 1 + 10-bit × 1 |
| USART | 2 | 1 |
| SPI | 2 (one can act as client) | 1 (no client mode) |
| I2C | 1 | 1 |
| External interrupts | All pins | 4 | 
| CCL (LUT) | 4 | None |
| Event system | 6 ch | None |
| Analog comparator (AC) | 1 | None |

---

### Main performance advantages

- **Clock and processing speed** — 24 MHz operation (vs. 16 MHz on the ATmega32U4), and  
  the AVRxt core has improved timing on some instructions, giving roughly 12% higher benchmark scores at the same clock.  
- **Memory** — 2× the Flash (64 KB), about 3.2× the SRAM (8 KB). More headroom for large buffers, USB composite devices, and library-heavy sketches.  
- **New-generation peripherals** — CCL (4 logic blocks) and the event system (6 channels) allow hardware signal processing without the CPU.  
- **Analog input** — ADC channels increase to 21, so every GPIO supports analog input.  
- **Drive capability per pin** — The robust AVR I/O can source/sink in the 20 mA class.  
- **Additional UART** — Two hardware UARTs are available.  
- **RS-422/485** — RS-485 communication is possible using the USART (an external transceiver chip is required).  
- **Multiple operating voltages** — Thanks to the AVRxt core, 5 V or 3.3 V can be selected **without changing any peripheral components**.  
- **Crystal clock** — A 24 MHz crystal is on the board, so timing does not depend on the internal oscillator or on a USB connection.  
- **Wide input voltage range** — The RAW pin is replaced by a VIN pin that accepts up to **24 V DC**; the on-board buck converter generates 5 V at 600 mA.  
Compared with a typical Pro Micro, this gives both a higher supply capability and better power efficiency.

---

### Points to note

- **The ATmega32U4 has more EEPROM** (1 KB vs. 256 B).
- Applications that store a lot of non-volatile data may need to revisit their storage strategy (User Row or Flash; see "Data storage areas" below).
- The RAW pin is now a VIN pin, so the Pro Micro behaviour of the USB voltage appearing directly on the RAW pin no longer applies.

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
| Tachi (5.0V) | AVR64DU32 | 24 | 14.18 | 0.13 | 18.91 |
| Tachi (3.3V) | AVR64DU32 | 24 | 14.18 | 0.13 | 18.91 |
| Pro Micro (5.0V) | ATmega32U4 | 16 | (did not run) | 0.08 | 11.60 |
| Pro Micro (3.3V) | ATmega32U4 | 8 | (did not run) | 0.04 | 5.77 |
| Pro Micro (3.3V) | RP2040(Philhower 6.0.0) | 133 | 254.94 | 1.74 | 378.20 |

---

## Pin mapping

The numbering matches the SparkFun Pro Micro.  
Every external pin is connected to the ADC.  
Basic pin numbers are identical to the Pro Micro; pins that originally lacked an ADC channel have been given new analog pin numbers.  

| Pin | MCU | Alias | ADC ch | Main functions |
|-----|-----|-------|--------|----------------|
| D0 | PA5 | A11 | AIN25 | **RX** (Serial1) / **MOSI** (SPI1) |
| D1 | PA4 | A12 | AIN24 | **TX** (Serial1) / **MISO** (SPI1) |
| D2 | PA2 | A13 | AIN22 | **SDA** (I2C) |
| D3 | PA3 | A14 | AIN23 | ~PWM (TCB1 WO) / **SCL** (I2C) |
| D4 | PC3 | A6 | AIN31 | ~PWM (TCB1 + LUT1) |
| D5 | PD0 | A15 | AIN0 | ~PWM (TCA0 WO0) / **IN0** (CustomLogic) |
| D6 | PD1 | A7 | AIN1 | ~PWM (TCA0 WO1) / **IN1** (CustomLogic) |
| D7 | PA6 | A16 | AIN26 | ~PWM (TCB1 + LUT0) / **XCK** (Serial1) / **CLK** (SPI1) |
| D8 | PA7 | A8 | AIN27 | **XDIR** (Serial1) / **OUT** (AnalogComp) / EVOUTA / CLKOUT |
| D9 | PD2 | A9 | AIN2 | ~PWM (TCA0 WO2) / **IN2** (CustomLogic) / **P** (AnalogComp) / EVOUTD |
| D10 | PD3 | A10 | AIN3 | ~PWM (TCA0 WO3) / **OUT** (CustomLogic) / **N** (AnalogComp) |
| D13 | PF3 | A20 | AIN19 | **LED_BUILTIN** (on-board user LED) / **OUT** (CustomLogic1) |
| D14 | PD5 | A17 | AIN5 | ~PWM (TCA0 WO5) / **MISO** (SPI) |
| D15 | PD6 | A18 | AIN6 | **SCK** (SPI) / **TX** (Serial2) |
| D16 | PD4 | A19 | AIN4 | ~PWM (TCA0 WO4) / SPI **MOSI** |
| D17 | PF4 | - | AIN20 | **LED_BUILTIN_RX** (driven by USB-CDC activity) |
| D30 | PF5 | - | AIN21 | **LED_BUILTIN_TX** (driven by USB-CDC activity) |
| A0 | PD7 | D18 | AIN7 | **SS** (SPI) / **RX** (Serial2) / **AREF** |
| A1 | PF0 | D19 | AIN16 | **IN0** (CustomLogic1) |
| A2 | PF1 | D20 | AIN17 | **IN1** (CustomLogic1) |
| A3 | PF2 | D21 | AIN18 | **IN2** (CustomLogic1) / EVOUTF |

> 
> **PWM on D3 / D4 / D7 is mutually exclusive.**  
> A single TCB1 waveform is routed to one of these pins, so the pin most recently written with `analogWrite()` becomes the output (default: D3).  
> Three different PWM signals cannot be produced at once; frequency and duty are shared by all three pins.  
> When TCB1 is taken by `tone()` or similar, PWM is disabled on all three.  
> 
> **A0 can be used as AREF or as the SPI SS (client side).**  
> These functions are mutually exclusive.  
> 
> D13 / D17 / D30 are the on-board LEDs and have no physical pin.  
> The RX / TX LED numbers (17 / 30) are those of the Pro Micro; LED_BUILTIN uses 13, as on Tsurugi and Kunai.  
> PA0 / PA1 carry the crystal and have no pin number.  
> `A4` / `A5` are defined only so that Pro Micro sketches compile (the SparkFun variant defines them for pins that are not routed either); they point at no pin, and writing to them does nothing.  
> 

---

### Serial ports

| Object | Hardware | Pins | Notes |
|--------|----------|------|-------|
| `Serial` | USB CDC | USB-C | Serial monitor (virtual COM) |
| `Serial1` | USART0 | D0 (RX) / D1 (TX) | Pro Micro compatible hardware UART |
| `Serial2` | USART1 | A0 (RX) / D15 (TX) | Additional UART |

> 
> Serial1 can be combined with XCK (D7) / XDIR (D8) for **RS-485 direction control or SPI host mode**.  
>  
> `Serial` is defined as an alias of `USBSerial` and uses USB-CDC.  
> 

---

### SPI

| Object | SPI | SPI1 |
|--------|-----|------|
| Signal | Pin (client capable) | Pin (host only) |
| MOSI | D16 | D0 |
| MISO | D14 | D1 |
| SCK | D15 | D7 |
| SS | A0 | None |

>  
> **Client (receiver) operation:** Because the hardware SS (A0) is on a real pin,  
> the bundled **SPISlave library** (ESP8266-compatible API) lets the board act as an SPI client.  
> While it does, A0 becomes the SS input and is mutually exclusive with the external reference (`analogReference(EXTERNAL)`) and Serial2. 
>  
> See [libraries/SPISlave](../libraries/SPISlave/README.md) for details.  
>  

>  
> **SPI clock note:** The AVR DU SPI prescaler only offers /2, /4, /8 ..., so at 24 MHz a `SPISettings(14000000)` request rounds to **12 MHz** - faster than the Pro Micro (8 MHz).  
> The bundled **Ethernet library** already requests 8 MHz for the W5100. Pick any GPIO as CS with `Ethernet.init(pin)`. D15 (SCK) is shared with Serial2 TX.  
>  

---

### I2C (Wire)

| Signal | Pin |
|--------|-----|
| SDA | D2 |
| SCL | D3 |

> 
> Located on D2/D3, the same as the Pro Micro.  
> A plain `Wire.begin()` works as-is.  
> 
> `Wire.begin()` turns on the internal pull-ups of SDA/SCL (about 20 kΩ) and `Wire.end()` turns them off again (the same behaviour as the Pro Micro). They pull up to VCC (5V or 3.3V, as selected with JP1).  
> The internal pull-ups are weak: with long wiring, many devices or 400 kHz operation, add external pull-up resistors (around 4.7 kΩ) from SDA/SCL to VCC.  
> To run without the internal pull-ups, call `digitalWrite(SDA, LOW); digitalWrite(SCL, LOW);` after `Wire.begin()`, as on the Pro Micro. Do this when running at 5V on an I2C bus that is pulled up to 3.3V, so that the bus voltage does not rise above 3.3V.  
> 

---

### PWM (`analogWrite()`)

- **D5 / D6 / D9 / D10 / D14 / D16** - TCA0
- **D3 / D4 / D7** - The 8-bit PWM waveform of TCB1, output directly or via a LUT (mutually exclusive)
- Compared with the Pro Micro, PWM has been added on D14 / D16.

> 
> **Exclusive PWM:** While TCB1 is in use for something else, `analogWrite(D3)` (or D4, D7) gives up PWM and falls back to a plain HIGH/LOW output (threshold 127).  
> `tone()` uses TCB1, so PWM on D3, D4, and D7 stops while it is running.  
> This corresponds to Timer3 on the Pro Micro (D5 stops while `tone()` is running).  
> 

---

### Analog input

- **A0–A3** as printed on the silkscreen (= D18–D21)
- **A4 / A5** exist as names only (see the note under the pin table); they are not analog inputs
- Every header pin and D13 (LED_BUILTIN) also has an ADC channel and can be referenced as A6–A20 (contiguous, no gap at A11). D17 / D30 (the RX / TX LEDs) have no A-number

---

### Clock output (CLKOUT)

- The main clock (CLK_PER) can be output on **D8**. Useful for clocking external ICs, synchronizing with another MCU, or measuring the actual clock.
- The bundled **ClockOut library** turns it on and off with `ClockOut.begin()` / `ClockOut.end()` (see [libraries/ClockOut](../libraries/ClockOut/README.md)).

>  
> A continuous 24 MHz square wave is an EMI source; enable it only for as long as needed.  
> D8 is shared with the AC0 output and EVOUTA, so `begin()` returns `false` while either of those is in use.  
>  

---

## Clock

| Item | Value |
|------|-------|
| Part | Epson TSX-3225, 24 MHz (X1E0000210127) |
| Frequency tolerance | ±10 ppm at 25 °C |
| Frequency vs. temperature | ±20 ppm, −40 to +85 °C |
| Internal oscillator, for comparison | ±2% guaranteed by the datasheet; see the measurements below |

- Tachi carries a **24 MHz crystal** (X1, Epson TSX-3225) on PA0 / PA1 (XTALHF1 / XTALHF2).  
It is the **default system clock**; the internal OSCHF can be selected instead (see the options below).
- As on every AVR DU, the MCU comes out of reset on the internal oscillator (4 MHz) and the core switches to the crystal before `setup()` runs.  
The bootloader always runs on the internal oscillator.  
- The 48 MHz USB clock (CLK_USB) is generated by the internal PLL48M from OSCHF, which tracks the USB SOF while USB is connected (see "Measured auto-tune behaviour" below).  
**The auto-tune steps described below do not reach the system clock while the crystal is selected.**  
`millis()`, PWM, UART and CLKOUT are timed by the crystal, and only the USB clock follows OSCHF.  
- **If the crystal does not start,** the sketch does not run and LED_BUILTIN (D13) repeats a pattern with **three** short flashes.  
If it stops during operation (clock failure detection), the pattern has **four** short flashes.  
See [Ref_Clocks.md](Ref_Clocks.md#blink-codes-dxcore-only) for details.  
The board can still be re-programmed in that state: double-tap the reset button to enter the bootloader, then upload with one of the internal clock options.  
- **The earlier prototype boards have no crystal** (PA0 / PA1 drove the TX / RX LEDs there). Build for them with one of the internal clock options; with the default they show the three-flash pattern.

---

### Measured auto-tune behaviour

The AVR DU's OSCHF can correct its own frequency against USB SOF (auto-tune),  
and the core enables it when USB is initialised (Incremental algorithm).  
No other modern AVR has this. Below is what was measured on the Tachi and Kunai against an external reference (crystal-less boards).  
On the current Tachi these figures apply to the system clock only when an internal clock option is selected; the USB clock behaves this way with either option.  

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
| 24 MHz external (default) | 24 MHz | Normal use; frequency accuracy of the crystal |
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
> The internal options do not use the crystal at all.
> They are the ones to choose for the lower speeds, and for a sketch that has to keep running if the crystal fails.  
>  

---

## Power

- **USB-C (5 V):** Protected against reverse current by an ideal diode; supplies 5 V without damaging the host.
- **VIN input (5.5–24 V):** Fed through the VIN pin that replaces RAW, protected against reverse polarity by a Schottky diode, then an on-board buck converter with integrated inductor generates **5 V at 600 mA**.  
For reference, the LDO on the Pro Micro is rated 500 mA peak / 200 mA continuous.  
- **3.3 V:** An on-board LDO generates **3.3 V at 600 mA**.
- **Voltage selection:** Jumper pad **JP1** selects VCC as 5 V or 3.3 V.  
The AVR64DU32 runs at 24 MHz across the full 3.3–5 V range.  
- The Pro Micro (ATmega32U4) is forced to 8 MHz at 3.3 V; Tachi has no such restriction.  
It runs at up to 24 MHz at either voltage.

> 
> Tachi has no RAW pin; it is replaced by VIN.  
> The USB voltage cannot be taken directly from a RAW pin.  
> 
> Although not recommended, the board can also run at lower voltages (down to 1.8 V) by feeding the VCC pin from an external supply.  
> In that case, solder jumper pad **JP1** to the 3.3 V side.  
> Below 3.3 V, however, USB operation is not guaranteed.  
> 


---

## LEDs and switches

| Part | Color | Connection | Purpose |
|------|-------|------------|---------|
| Power LED | Green | Power rail | Power indicator |
| LED_BUILTIN | White | D13 = PF3 (lit by HIGH) | User LED |
| LED_BUILTIN_RX | Red | D17 = PF4 (lit by LOW) | USB-CDC receive activity |
| LED_BUILTIN_TX | Red | D30 = PF5 (lit by LOW) | USB-CDC transmit activity |
| Reset | RESET | Tactile switch |

> 
> The RX / TX LEDs flash with a ~100 ms pulse on CDC transmit/receive and coexist with `digitalWrite(D17, ...)` / `digitalWrite(D30, ...)` from the sketch.  
> All four LEDs are fed from VCC, the MCU supply selected by JP1, and the MCU pin sinks the LED current: they are brighter at 5 V than at 3.3 V, and the power LED is lit only once JP1 has been closed.  
> LED_BUILTIN is wired active-LOW like the others, but the core inverts the pin, so it is lit by HIGH as on Tsurugi and Kunai. It starts as an output, switched off.  
>  
> The `TXLED1`/`TXLED0`/`RXLED1`/`RXLED0` macros from Pro Micro sketches (1 = on, 0 = off) are also defined.  
> As on the 32U4 core, the ~100 ms activity pulse from the variant overrides the pin during USB-CDC traffic.  
> The TX LED only reflects data the host can take: `Serial` writes are dropped while the port is not open (no DTR) and while the bus is suspended (cable unplugged, host asleep),  
> and a pulse still running when the bus goes quiet is ended immediately - so the LED never stays lit after the cable is pulled, as on the Leonardo.  
> 

---

## Uploading

1. Connect the board over USB.
2. Upload the sketch from the Arduino IDE. A **1200 bps touch** is performed at the start of the upload and the board enters the USB CDC bootloader automatically.
3. If it does not enter the bootloader automatically, **double-tap the reset button**.

For the first flash, or to rewrite the USB bootloader, connect a UPDI programmer (PICkit 4/5, Atmel-ICE, jtag2updi, etc.) to the UPDI pad.

<sub>The development VID/PID is from the pid.codes test range (application `0x1209:0x0006` / bootloader `0x1209:0x0005`).</sub>

---

## Board / MCU identification macros

| Macro | Purpose |
|-------|---------|
| `ARDUINO_AVR_TACHI` | Board identification |
| `__AVR_AVR64DU32__` | MCU identification |
| `__AVR_DU__` | Product group `"DU"` identification |

---

## Software compatibility (Pro Micro)

- Tachi aims to minimize the effort of porting from the Pro Micro.
- The instruction set is essentially the same as the classic megaAVR.

> 
> The register layout has changed substantially, so porting code that manipulates registers directly is considerably harder.
> 

---

## Main components

> 
> The final BOM and schematic for Tachi are in preparation and will be added to this page once fixed.
> 

---

## Official documentation

- AVR64DU32 product page: <https://www.microchip.com/en-us/product/AVR64DU32>
- Datasheet: DS40002548B (AVR64DU32)
