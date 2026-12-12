# Wazamono Kunai (苦無)

**English** | [日本語](WazamonoKunai.ja.md)

**Seeeduino XIAO compatible — AVR32DU20 / USB-C**

Wazamono Kunai is a redesign of the ultra-compact Seeeduino XIAO form factor around the `AVR32DU20` AVR.
It is less powerful than the SAMD21 in the Seeeduino XIAO, but the AVR microcontroller brings switchable 5 V / 3.3 V operation and high-drive GPIO.
  
This page is the documentation for Wazamono Kunai. For an overview of the core as a whole, see the [README](../../README.md).  
**Status: prototype.** Pin definitions and the bootloader may change. The final BOM and schematic are in preparation.  

---

## Overview

| Item | Detail |
|------|--------|
| MCU | AVR32DU20 (20-pin) |
| Form factor | Seeeduino XIAO compatible |
| USB | USB-C (USB 2.0 Full-Speed, built into the MCU) |
| Clock | 24 MHz internal oscillator |
| Power | USB 5 V / VIN input 4–6 V (operating voltage selectable between 5 V and 3.3 V with JP1) |
| Upload | USB CDC bootloader (STK500v1) |

---

## Board specifications (AVR32DU20)

| Item | Value |
|------|-------|
| Flash | 32 KB (28 KB for sketches / 4 KB USB bootloader) |
| SRAM | 4 KB |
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
| CCL (LUT) | 3 |
| Event system | 4 channels |
| Analog comparator (AC) | 1 |

<sub>Figures are from the AVR16/32DU family datasheet (DS40002576).</sub>

---

## Comparison with the SAMD21 (Seeeduino XIAO)

The Seeeduino XIAO that Wazamono Kunai replaces uses the **ATSAMD21G18**.  
The AVR32DU20 is an **8-bit AVRxt core** and does not match the SAMD21 in compute performance or memory,  
but it differentiates itself with **native 5 V operation**, **high output current**, and the ease of use that comes with AVR peripherals.  
It can also **switch between 5 V and 3.3 V operation on the same board**.  

| Item | Wazamono Kunai (AVR32DU20) | Seeeduino XIAO (SAMD21G18) |
|------|----------------------------|----------------------------|
| Core | 8-bit AVRxt | 32-bit ARM Cortex-M0+ |
| Max. clock | 24 MHz | 48 MHz |
| Operating voltage | 5 V / 3.3 V | 3.3 V only |
| Flash | 32 KB | 256 KB |
| SRAM | 4 KB | 32 KB |
| EEPROM | 256 B | None (Flash emulation) |
| ADC | 10-bit | 12-bit |
| DAC | None | 10-bit × 1 |
| USB | Full-Speed device (built in) | Full-Speed device (built in) |
| USART | 2 | SERCOM × 6 (shared) |
| SPI | 2 (one host only) | SERCOM × 6 (shared) |
| I2C | 1 | SERCOM × 6 (shared) |
| External interrupts | All pins | Almost all pins |
| CCL (LUT) | 3 | None |
| Event system | 4 ch | None |
| Analog comparator (AC) | 1 | None |

---

### Main performance advantages

- **AVR / Arduino-AVR ecosystem** — The wealth of libraries and examples for AVR microcontrollers work as-is or with minor changes.
- **New-generation peripherals** — CCL (3 logic blocks), AC (1 analog comparator), the event system (4 channels), and more allow hardware signal processing without the CPU.
- **Drive capability per pin** — The robust AVR I/O can source/sink in the 20 mA class; the Seeeduino XIAO manages about 7 mA.
- **Additional UART** — Two hardware UARTs are available.
- **RS-422/485** — RS-485 communication is possible using the USART (an external transceiver chip is required).
- **Multiple operating voltages** — Thanks to the AVRxt core, 5 V or 3.3 V can be selected.

### Points to note

- **The SAMD21 has more memory and compute performance** (several times faster in simple arithmetic, 8× the memory).
- **The ADC is 10-bit** (the SAMD21 has a 12-bit ADC), and some pins have no ADC.
- **PWM is 8-bit on up to 7 pins, and there is no DAC** (the SAMD21 has PWM on every pin plus a 10-bit DAC on D0).
- **No TX / RX LEDs.** The one LED a sketch controls is LED_BUILTIN (D13).

---

## Data storage areas

The AVR32DU20 has several non-volatile memory areas for different purposes.    
However, they fall well short of the SAMD21 in capacity and endurance.  
This board is not suited to storing large amounts of data.  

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
| Kunai (5.0V) | AVR32DU20 | 24 | 14.18 | 0.13 | 18.91 |
| Kunai (3.3V) | AVR32DU20 | 24 | 14.18 | 0.13 | 18.91 |
| Seeeduino XIAO | SAMD21G18 | 48 | 51.73 | 0.22 | 87.45 |

---

## Pin mapping

The numbering matches the Seeeduino XIAO.  
Unlike the SAMD21, however, some GPIOs lack PWM or ADC.  
No PWM: D1, D3, D8  
No ADC: D6, D7  
D13 is the on-board LED (LED_BUILTIN) and has no header pin.  

| Pin | MCU | Alias | ADC ch | Main functions |
|-----|-----|-------|--------|----------------|
| D0 | PC3 | A0 | AIN31 | ~PWM (TCB1 + LUT1) |
| D1 | PA7 | A1 | AIN27 | **SS** (SPI) / **OUT** (AnalogComp) / EVOUTA / CLKOUT |
| D2 | PD6 | A2 | AIN6 | ~PWM (TCB1 + LUT2) / **TX** (Serial2) / **P** (AnalogComp) |
| D3 | PD7 | A3 | AIN7 | **RX** (Serial2) / **AREF** / **N** (AnalogComp) / EVOUTD |
| D4 | PA2 | A4 | AIN22 | **I2C SDA** / ~PWM (TCA0 WO2) / **XCK** (Serial1) / **CLK** (SPI1) / **IN2** (CustomLogic) |
| D5 | PA3 | A5 | AIN23 | **I2C SCL** / ~PWM (TCA0 WO3) / **XDIR** (Serial1) / **OUT** (CustomLogic) |
| D6 | PA0 | — | — | **TX** (Serial1) / ~PWM (TCA0 WO0) / **MISO** (SPI1) / **IN0** (CustomLogic) |
| D7 | PA1 | — | — | **RX** (Serial1) / ~PWM (TCA0 WO1) / **MOSI** (SPI1) / **IN1** (CustomLogic) |
| D8 | PA6 | A8 | AIN26 | **SCK** (SPI) |
| D9 | PA5 | A9 | AIN25 | ~PWM (TCA0 WO5) / **MISO** (SPI) |
| D10 | PA4 | A10 | AIN24 | ~PWM (TCA0 WO4) / **MOSI** (SPI)  |
| D13 | PD5 | — | AIN5 | **LED_BUILTIN** (on-board user LED, lit by HIGH; no header pin) |

> 
> **PWM on D0 / D2 is mutually exclusive.**  
> A single TCB1 waveform is routed to one of these pins through CCL LUT1 (D0) or LUT2 (D2), so the pin most recently written with `analogWrite()` becomes the output (default: D0).  
> Two different PWM signals cannot be produced at once; frequency and duty are shared by both pins.  
> When TCB1 is taken by `tone()` or similar, PWM is disabled on both.  
> D2 is also the Serial2 TX pin, so D2 PWM and Serial2 cannot be used together.  
>
> **D3 can be used as AREF.**  
> While it serves as AREF it cannot be used for anything else.  
>
> D13 has no header pin; it only drives the on-board LED.  
> D11 and D12 do not exist: `D11` / `D12` are not defined, and writes to pin numbers 11 / 12 are ignored.  
> 

---

### Serial ports

| Object | Hardware | Pins | Notes |
|--------|----------|------|-------|
| `Serial` | USB CDC | USB-C | Serial monitor (virtual COM) |
| `Serial1` | USART0 | D7 (RX) / D6 (TX) | Seeeduino XIAO compatible hardware UART |
| `Serial2` | USART1 | D3 (RX) / D2 (TX) | Additional UART |

> 
> Serial1 can be combined with XCK (D4) / XDIR (D5) for **RS-485 direction control or SPI host mode**.  
>  
> `Serial` is defined as an alias of `USBSerial` and uses USB-CDC.  
> 

---

### SPI

| Object | SPI | SPI1 |
| Signal | Pin (client capable) | Pin (host only) |
|--------|------|------|
| MOSI | D10 | D7 |
| MISO | D9 | D6 |
| SCK | D8 | D4 |
| SS | D1 | None |

>  
> **Client (receiver) operation:** Because the hardware SS (D1) is on a real pin,  
> the bundled **SPISlave library** (ESP8266-compatible API) lets the board act as an SPI client.  
> While it does, D1 becomes the SS input and is mutually exclusive with the AC0 output, EVOUTA, and CLKOUT (ClockOut).
>  
> See [libraries/SPISlave](../libraries/SPISlave/README.md) for details.  
>  

### I2C (Wire)

| Signal | Pin |
|--------|-----|
| SDA | D4 |
| SCL | D5 |

> 
> Located on D4/D5, the same as the Seeeduino XIAO.  
> A plain `Wire.begin()` works as-is.  
> 
> `Wire.begin()` turns on the internal pull-ups of SDA/SCL (about 20 kΩ) and `Wire.end()` turns them off again. They pull up to VCC (5V or 3.3V, as selected with JP1). The Seeeduino XIAO (SAMD21) does not enable internal pull-ups, so wiring without pull-up resistors can work on the Kunai and still fail on a XIAO.  
> The internal pull-ups are weak: with long wiring, many devices or 400 kHz operation, add external pull-up resistors (around 4.7 kΩ) from SDA/SCL to VCC.  
> To run without the internal pull-ups, call `digitalWrite(SDA, LOW); digitalWrite(SCL, LOW);` after `Wire.begin()`. Do this in the following cases.  
> - Running at 5V on an I2C bus that is pulled up to 3.3V (the bus voltage would rise above 3.3V)  
> - Powering an I2C device down to save power while `Wire` stays enabled (the internal pull-ups feed current into the device; calling `Wire.end()` before sleeping stops it as well)  
> 

### PWM (`analogWrite()`)

- **D4, D5, D6, D7, D9, D10** - TCA0
- **D0 / D2** - The 8-bit PWM waveform of TCB1, output via CCL LUT1 / LUT2 (mutually exclusive)

>  
> **Exclusive PWM:** While TCB1 is in use for something else, `analogWrite(D0)` (or D2) gives up PWM and falls back to a plain HIGH/LOW output (threshold 127).  
> - `tone()` uses TCB1, so PWM on D0 and D2 stops while it is running.  
>  
> The Seeeduino XIAO can output PWM on every GPIO; Kunai has some restrictions on PWM output.
>  

### Analog input

- 10-bit ADC
- Pads **A0–A10** (A6/A7 do not exist)

> Due to hardware constraints, D6 / D7 have no analog input.

>  
> **SPI clock note:** The AVR DU SPI prescaler only offers /2, /4, /8 ..., so at 24 MHz a `SPISettings(14000000)` request rounds to **12 MHz**.  
> The bundled **Ethernet library** already requests 8 MHz for the W5100. Pick any GPIO as CS with `Ethernet.init(pin)`.  
>  

---

### Clock output (CLKOUT)

- The main clock (CLK_PER) can be output on **D1**. Useful for clocking external ICs, synchronizing with another MCU, or measuring the actual clock.
- The bundled **ClockOut library** turns it on and off with `ClockOut.begin()` / `ClockOut.end()` (see [libraries/ClockOut](../libraries/ClockOut/README.md)).

>  
> A continuous 24 MHz square wave is an EMI source; enable it only for as long as needed.  
> D1 is shared with the AC0 output and EVOUTA, so `begin()` returns `false` while either of those is in use.  
>  

---

## Clock

- Kunai has **no crystal**; the system clock is generated from the internal OSCHF (default **24 MHz**; see the options below).
- The 48 MHz USB clock (CLK_USB) is generated by the internal PLL48M. While USB is connected, OSCHF tracks the USB SOF (a 1 ms signal timed by the host's crystal), so USB works to specification without a crystal (see "Measured auto-tune behaviour" below).

---

### Measured auto-tune behaviour

The AVR DU's OSCHF can correct its own frequency against USB SOF (auto-tune),  
and the core enables it when USB is initialised (Incremental algorithm).  
No other modern AVR has this. Below is what was measured on the Tachi and Kunai against an external reference.  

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

Four settings are available under **Tools > Clock Speed** in the Arduino IDE.

| Menu | F_CPU | Typical use |
|------|-------|-------------|
| 24 MHz internal (default) | 24 MHz | Normal use |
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

---

## Power

- **USB-C (5 V):** Protected against reverse current by an ideal diode, so the host is not damaged even when an external supply is connected at the same time.
- **VIN input (5 V):** The combination of the input voltage and the JP1 solder setting determines the operating voltage.
- **Voltage selection:** Jumper pad **JP1** selects VCC as 5 V or 3.3 V.  

> 
> To select the voltage, bridge the JP1 pad on the back to the desired voltage side with solder.  
> 
> Using XIAO-specific accessories with the 5 V setting is very likely to damage them.  
> Take care with the combination of the JP1 setting and the attached peripherals.  
> 

---

## LEDs and switches

| Part | Color | Connection | Purpose |
|------|-------|------------|---------|
| Power LED | Green | Power rail | Power indicator |
| LED_BUILTIN | White | D13 (lit by HIGH) | User LED |
| Reset | RESET | Tactile switch |

> 
> LED_BUILTIN (D13) is a user LED: `digitalWrite(LED_BUILTIN, HIGH)` lights it and `LOW` puts it out.  
> The core hands the pin to the sketch as an output with the LED off, so `pinMode(LED_BUILTIN, OUTPUT)` is optional.  
>  
> The LED is fed from the 3.3 V rail and the MCU pin (PD5) sinks its current, so the brightness is the same with either JP1 setting.  
> At the pin itself the circuit is therefore active-LOW; the core inverts the pin (`PORTD.PIN5CTRL` INVEN) so that sketches get the usual HIGH = lit, for `digitalWrite()`, `digitalRead()` and direct `PORTD` / `VPORTD` access alike.  
> `pinConfigure(LED_BUILTIN, PIN_INVERT_OFF)`, or overwriting `PORTD.PIN5CTRL`, brings the raw active-LOW behavior back.  
>  
> There are no USB-CDC TX / RX activity LEDs: `LED_BUILTIN_TX` / `LED_BUILTIN_RX` are not defined. (The rev0.2 prototype carried them on D11 / D12.)  
> The USB bootloader blinks the same LED while it is waiting for an upload.
>

---

## Uploading

1. Connect the board over USB.
2. Upload the sketch from the Arduino IDE. A **1200 bps touch** is performed at the start of the upload and the board enters the USB CDC bootloader automatically.
3. If it does not enter the bootloader automatically, **double-tap the reset pad with a jumper wire**.

For the first flash, or to rewrite the USB bootloader, connect a UPDI programmer (PICkit 4/5, Atmel-ICE, SerialUPDI, etc.) to the UPDI pad. Check the following first:

1. **Bridge JP1.** Boards ship with both the 5V and 3.3V sides open; until JP1 is bridged the MCU's VDD is unpowered (the power LED is on the LDO output, so it lights anyway).
2. **Check the real layout of the back pads.** The pads behind the USB connector replace the XIAO's SWDIO / SWCLK positions with VCC / UPDI.
   **rev0.2 erratum:** the silkscreen for these two pads is **swapped** relative to the actual circuit. The pad marked `VCC` is UPDI (PF7); the pad marked `UPDI` is VCC.
   PF7 has its internal pull-up enabled from the factory, so with the board powered over USB the UPDI pad reads close to VDD - an easy way to tell them apart.
3. UPDI only needs GND and UPDI. Power the board from USB and leave the programmer's VCC output unconnected.

<sub>The development VID/PID is from the pid.codes test range (application `0x1209:0x000A` / bootloader `0x1209:0x0009`).</sub>

---

## Board / MCU identification macros

| Macro | Purpose |
|-------|---------|
| `ARDUINO_AVR_KUNAI` | Board identification |
| `__AVR_AVR32DU20__` | MCU identification |
| `__AVR_DU__` | Product group `"DU"` identification |

---

## Software / hardware compatibility (Seeeduino XIAO)

- Kunai uses a new 8-bit AVR microcontroller, so there are many situations where it is not compatible with the SAMD21.
- Development in the Arduino IDE works in general, but anything that touches registers directly loses compatibility.
- On the other hand, it is highly compatible with the classic megaAVR and with the new AVRs, including Tachi / Tsurugi.

The following differ from the XIAO.  

- **No TX / RX LEDs**: LED_BUILTIN is D13 as on the XIAO, but the XIAO's TX / RX LEDs (pins 11 / 12) have no counterpart.
- **No SWCLK / SWDIO**: The pads behind the USB connector are not SWCLK / SWDIO but UPDI and HV RESET (pads for UPDI v2).
- **5 V operation possible**: When running at 5 V, the XIAO's 3.3 V supply pin carries 5 V, which can destroy peripherals rated for 3.3 V.
- **PWM on up to 7 pins**: D1, D3, and D8 have no PWM. PWM on D0 and D2 is mutually exclusive (one TCB1 waveform, shared with `tone()`).
- **No ADC on some pins**: A6 and A7 have no ADC.
- **Different variable sizes**: `int` is 2 bytes instead of 4. `double` is 4 bytes instead of 8 (`long double` is 8 bytes, matching). 

---

## Main components

> The final BOM and schematic for Kunai are in preparation and will be added to this page once fixed.

---

## Official documentation

- AVR32DU20 product page: <https://www.microchip.com/en-us/product/AVR32DU20>
- Datasheet: DS40002576B (AVR16/32DU family)
