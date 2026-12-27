# Changelog

The change history of WazamonoCore. WazamonoCore is the Arduino core for the Wazamono series, derived from [DxCore](https://github.com/SpenceKonde/DxCore) (1.6 series).

---

## Unreleased

### Toolchain wazamono3 (avrdude 8.3, avr-gcc 15.2.0-wazamono3): PICkit 5 and other USB composite programmers work on Windows

`platform.txt` now pins avrdude **8.3-wazamono3** (was 8.1-wazamono2) and avr-gcc **15.2.0-wazamono3** (was 15.2.0-wazamono2), both from [wazamono-toolchain `tools-15.2.0-wazamono3`](https://github.com/ws-asahi/wazamono-toolchain/releases/tag/tools-15.2.0-wazamono3). avr-gcc 15.2.0-wazamono3 is built from the same sources and patches as wazamono2 (GCC 15.2.0 / binutils 2.46.1 / avr-libc 2.3.2): the Linux build produces byte-identical hex files for the three boards. It is moved so that both tools come from one toolchain release.

- **Windows: the PICkit 5 is found.** 8.1-wazamono2 repackaged the official MSVC build of avrdude, which cannot open USB composite devices (avrdude #968): *Burn Bootloader* with a PICkit 5 ended in `no device found matching VID 0x04d8 ...`. 8.3-wazamono3 repackages the official MinGW build (libusb-1.0). Confirmed on hardware: *Burn Bootloader* on a Tsurugi (AVR64DU32) with a PICkit 5, all fuses and the bootloader verified. No driver change is needed.
- **A missing programmer is now reported as an error.** avrdude 8.1 exited with code 0 when it found no programmer, so the IDE showed the upload as done; 8.3 exits with 1.
- **Manual installations: run `tools/setup_toolchain.{sh,bat}` again** to get the new avrdude and avr-gcc. The script now installs the versions pinned in `megaavr/platform.txt` (it used the `toolsDependencies` of the newest platform in the index, which always lags behind the development tree). If `platform.txt` has no pins it falls back to the previous behaviour.
- `docs/package_wazamono_index.json` lists avrdude 8.3-wazamono3 (five hosts) and avr-gcc 15.2.0-wazamono3 (Windows, Linux x86_64, **macOS Intel / Apple Silicon**, and an Android arm64 build that the Arduino IDE and arduino-cli ignore). **The platform entry requires the wazamono3 tools from now on**, so a fresh Boards Manager installation gets them: the released 0.0.7 archive refers to its tools without a version and works with either set. macOS gets avr-gcc through the Boards Manager for the first time. Existing installations keep the tools they have until the platform is reinstalled or updated.
- `tools/make_release.sh` writes the platform's `toolsDependencies` from the pins in `platform.txt` and stops when a pinned version is not listed in the index, so the archive and the index cannot drift apart at release time.
- Not changed, not yet checked on hardware: *Upload Using Programmer* with the PICkit family. avrdude has no page erase for these programmers and erases the whole chip before writing, so the USB bootloader is expected to be lost by that command; burn the bootloader again afterwards. SerialUPDI is not affected.

### Tachi: LED pin numbers follow the Pro Micro, `LED_BUILTIN` lit by HIGH, LEDs fed from VCC (pin map rev.7)

The three LED pins of the production Tachi board get new Arduino pin numbers: the RX / TX activity LEDs take the Pro Micro's numbers (17 / 30) and `LED_BUILTIN` takes 13, the number it has on Tsurugi and Kunai. The LEDs stay on PF3 / PF4 / PF5; the core swaps the RX / TX roles of PF4 and PF5, so that each activity LED matches the `RX` / `TX` mark printed next to it (pin map rev.6 had the two reversed against the silkscreen). On the board, all four LEDs are now fed from VCC (the MCU supply selected by JP1) instead of +3V3.

| LED | rev.6 | rev.7 |
|-----|-------|-------|
| `LED_BUILTIN` (white) | D17 = PF3 | **D13** = PF3 |
| `LED_BUILTIN_RX` (red) | D31 = PF5 | **D17** = **PF4** |
| `LED_BUILTIN_TX` (red) | D30 = PF4 | D30 = **PF5** |

- **`LED_BUILTIN` is 13** (`variants/WazamonoTachi/pins_arduino.h`; `D13` is defined, table index 13 is PF3). Sketches that use the name need no change. A sketch that wrote the number 17 or `D17` for the user LED now drives the RX LED.
- **`LED_BUILTIN` is lit by HIGH**, as on Tsurugi and Kunai (it was lit by LOW). The LED is still wired active-LOW (VCC -> LED -> resistor -> PF3); `initVariant()` now sets `PORTF.PIN3CTRL.INVEN`, the arrangement Kunai uses, so `digitalWrite()`, `digitalWriteFast()`, `digitalRead()` and direct `PORTF` / `VPORTF` writes all see HIGH = lit (DS40002548B 18.5.16, 18.3.2.3). The pin is handed to the sketch as an OUTPUT at LOW (LED off); `pinMode(LED_BUILTIN, OUTPUT)` remains harmless. **A sketch written for the earlier polarity shows the LED inverted.** `pinConfigure(LED_BUILTIN, PIN_INVERT_OFF)` gives the raw pin back.
  - The RX / TX LEDs (D17 / D30) are not inverted: LOW = lit, as on the Pro Micro, and `TXLED1` / `RXLED1` still mean ON.
  - INVEN inverts peripheral outputs on the pin too: CCL LUT3 OUT (CustomLogic1) now lights the LED while the LUT output is HIGH.
  - The core's clock blink codes (`_blinkCode` in `wiring.c`: crystal did not start / clock failure) work on the raw pin. `_blinkCode` calls the new variant hook `WAZAMONO_BLINKCODE_LED_PREPARE()` first (Tachi: INVEN off, OUT bit 0), so the code is shown whatever the sketch last wrote to the LED. Other boards do not define the hook and are unchanged.
  - The bootloader drives PF3 without INVEN, as an active-LOW pin, exactly as before.
- **`LED_BUILTIN_RX` is 17 and `LED_BUILTIN_TX` is 30, as on the Pro Micro.** The RX LED moves from D31 to D17; **`D31` is no longer defined** (table index 31 is a gap, the tables keep 34 entries). The TX LED keeps the number 30, but its MCU pin is PF5 now and the RX LED is on PF4: `TXLED0/1`, `RXLED0/1` and the activity-LED driver in `wazamono_tachi_init.cpp` follow. Code that drove `PORTF` bits 4 / 5 directly must swap the two.
- `A20` stays on PF3, the MCU pin it has always named (that pin was D17 and is D13 now). D17 / D30 have no A-number; their ADC channels are `AIN20` / `AIN21`.
- The OUT pin of CCL LUT3 (CustomLogic1 on Tachi) is PF3 as before, so it is listed as `D13` now (`CustomLogic.h`, CustomLogic README, DualUnits example).
- LEDs on VCC: a pin at VCC level leaves no voltage across its LED at 5 V and at 3.3 V, and nothing flows from +3V3 through the LEDs into the MCU pins while VCC is absent. The LEDs are brighter with JP1 at 5 V than at 3.3 V; the power LED is lit only once JP1 has been closed. The move itself needs no core change.
- The USB bootloader is unchanged: it blinks PF3 only and does not need to be re-flashed.
- Documentation (`WazamonoTachi.md`): pin table, notes, analog section and LED table (pin numbers, polarity of each LED, LEDs fed from VCC). The A-number column of the pin table in the header comment of `pins_arduino.h` is brought in line with the aliases the file defines (it still showed the numbering from before the A11 gap was dropped). Comments in the PWMTest, PinToPin and ServoMaxTest examples follow; the "active-LOW on Tachi" notes are removed from the EEPROM, Flash and AnalogComp examples.

Compile-checked (see the commit message); **not yet run on the board**.

### Tachi: 24 MHz crystal, TX / RX LEDs moved to PF4 / PF5 (pin map rev.6)

The production Tachi board carries a 24 MHz crystal (X1, Epson TSX-3225 X1E0000210127, 11 pF load capacitors) on PA0 / PA1 - the same part and circuit as Tsurugi. The two USB-CDC activity LEDs move from PA0 / PA1 to PF4 / PF5, which were the A4 / A5 test pads of pin map rev.5.

- **Clock menu: `24 MHz external` (the on-board crystal X1) added as the first entry, so it is the default** (`boards.txt`; `clock=24crystal`, `CLOCK_SOURCE=1`). The internal 24 / 20 / 16 / 12 MHz entries are unchanged and stay selectable. A build that names `clock=24internal` explicitly is not affected; a build that relied on the menu default now uses the crystal. **The earlier prototype boards have no crystal: build for them with an internal entry** (with the default they stop in the core's clock-timeout blink code).
- **The activity LEDs (`LED_BUILTIN_TX` / `LED_BUILTIN_RX`, `TXLED0/1` / `RXLED0/1`, `TX_RX_LED_INIT`) are on PF4 / PF5** (`variants/WazamonoTachi/pins_arduino.h`, `wazamono_tachi_init.cpp`). Their pin numbers are those of pin map rev.7 (entry above). Sketches that use the names need no change; code that drove `PORTA` bits 0 / 1 directly must be changed. On an earlier prototype board the LEDs on PA0 / PA1 stay dark with this core.
- **PA0 / PA1 are reserved for the crystal under every clock option**: table index 24 / 25 as `NOT_A_PIN`, `NUM_INTERNALLY_USED_PINS` fixed at 2. The USART0 default position and TWI0 ALT3 (both PA0 / PA1) were already not offered on Tachi. The pin tables keep 34 entries (PF6 / PF7 = 32 / 33).
- **`D22` / `D23` are no longer defined; `A4` / `A5` go back to being compatibility aliases for the gap indices 22 / 23**, as before rev.5: they exist so that Pro Micro sketches compile (SparkFun's promicro variant defines them for unrouted pins) and do nothing at run time. PF4 / PF5 keep their ADC channels (`AIN20` / `AIN21`, also reachable as `analogRead(D17)` / `analogRead(D30)`), but they are LED pins now.
- **Crystal drive range fixed at the datasheet's 24 MHz range** (`USE_XTAL_DRIVE = CLKCTRL_FRQRANGE_24M_gc`, `USE_CSUTHF = CLKCTRL_CSUTHF_4K_gc` in the variant, as on Tsurugi; DS40002548B 12.17, Table 35-13). `XOSCHFCTRLA` is written as 0x29.
- The USB bootloader is unchanged: it runs on the internal oscillator, blinks PF3 only, never touches PA0 / PA1 or PF4 / PF5 and does not need to be re-flashed.
- Documentation (`WazamonoTachi.md`): crystal, clock options and the behaviour when the crystal does not start; pin table, analog aliases and LED rows. The PWMTest example comments are brought in line.
- CI compiles Tachi with `clock=24crystal`; the 16-endpoint build keeps `clock=24internal` and the 16 MHz internal build is kept.

Compile-checked for all five clock options (core + variant + a test sketch, avr-gcc 15.2.0-wazamono2, invoked directly with the platform.txt flags); **not yet run on the crystal-equipped board**.
### Wire: `Wire.begin()` turns on the internal I2C pull-ups (all boards)

Until now the Wire library left the internal pull-ups off unless the sketch called `Wire.usePullups()` (DxCore behaviour). Sketches and shields written for the Uno R3 or the Pro Micro rely on a bare `Wire.begin()`, and Tsurugi board Rev.0.5 adds a Qwiic connector behind a two-FET level shifter (Q2 / Q3) whose +5V side has no pull-up other than the MCU's: a released SDA / SCL line has to get above the 0.7 x VDD = 3.5 V of the I2C input level (DS40002548B Table 35-6).

- **`Wire.begin()` (host and client) now turns on the internal pull-ups of SDA / SCL, and `Wire.end()` turns them off again** once neither the host nor the client is running, so the pins return to plain, analog-capable inputs. This is what the official Arduino AVR core does on the Uno R3 and the Pro Micro. It applies to Tsurugi (A4 / A5), Tachi (D2 / D3) and Kunai (D4 / D5); no board option or macro is involved. `Wire.usePullups()` is kept and no longer needed.
- **Turning them off** works the same way as on an Uno R3: after `Wire.begin()`, call `digitalWrite(SDA, LOW); digitalWrite(SCL, LOW);` (or `pinConfigure(SDA, PIN_PULLUP_OFF)`). The other Arduino cores looked at (AVR, megaAVR, Renesas / Uno R4, RP2040, ESP32, ESP8266) have no Wire function for this, so none was added.
- Kunai: the Seeeduino XIAO (SAMD21) does not enable internal pull-ups, so wiring without pull-up resistors can work on the Kunai and fail on a XIAO.
- Tachi / Kunai pull up to VCC (5V or 3.3V, JP1). At 5V on a bus that is pulled up to 3.3V, or with an I2C device that is powered down while Wire stays enabled, turn the internal pull-ups off (see the board pages).
- `libraries/Wire`: `twi_pins.c` now has one pin lookup shared by `TWIx_usePullups()` and the new `TWIx_releasePullups()`; `Wire.cpp` calls them from `begin()`, `endMaster()`, `endSlave()` and `enableDualMode()`.
- The internal pull-ups are weak (pull-up current 150 uA typ. / 200 uA max. at VDD = 3.0 V, about 20 kOhm; DS40002548B / DS40002576B Table 35-6). External pull-ups are still the right choice for long wiring, many devices or 400 kHz.
- Documentation: `WazamonoTsurugi.md`, `WazamonoTachi.md`, `WazamonoKunai.md` and their `.ja.md` versions (I2C section), `libraries/Wire/README.md`.
- Flash cost: about 170 bytes in a sketch that uses Wire.

Compile-checked on all three boards (host, client, host + client, and the turn-off sketch; register writes confirmed in the disassembly); **not yet run on hardware**.

### Tsurugi: 24 MHz crystal

The production Tsurugi board carries a 24 MHz crystal (X1, Epson TSX-3225 X1E0000210127, 11 pF load capacitors) on PA0 / PA1 in place of the two USB-CDC activity LEDs of board rev.C.

- **Clock menu: `24 MHz external` (the on-board crystal X1) added as the first entry, so it is the default** (`boards.txt`; `clock=24crystal`, `CLOCK_SOURCE=1`). The internal 24 / 20 / 16 / 12 MHz entries are unchanged and stay selectable. A build that names `clock=24internal` explicitly is not affected; a build that relied on the menu default now uses the crystal.
- **PA0 / PA1 are reserved for the crystal under every clock option** (`variants/WazamonoTsurugi/pins_arduino.h`): no Arduino pin number, `NUM_INTERNALLY_USED_PINS` fixed at 2, the USART0 default pin position (PA0 / PA1) removed so `Serial1.swap(0)` cannot route onto them. The pin tables go back from 34 to 25 entries (PF6 / PF7 = 23 / 24).
- **`LED_BUILTIN_TX` / `LED_BUILTIN_RX`, `PIN_LED_TX` / `PIN_LED_RX`, `TXLED0/1` / `RXLED0/1` and `D30` / `D31` are no longer defined on Tsurugi**, and the activity-LED driver is removed from `wazamono_tsurugi_init.cpp` (the core's weak no-op CDC hooks are used). Tachi and Kunai are unchanged.
- **Crystal drive range fixed at the datasheet's 24 MHz range** (`USE_XTAL_DRIVE = CLKCTRL_FRQRANGE_24M_gc` in the variant; DS40002548B 12.17, Table 35-13). `wiring.c` now lets a variant define `USE_XTAL_DRIVE`, in the same way as `USE_CSUTHF`; without it the core's default for 24 MHz would be the 32 MHz range.
- The USB bootloader is unchanged: it runs on the internal oscillator, never touches PA0 / PA1 and does not need to be re-flashed.
- Documentation (`WazamonoTsurugi.md` / `.ja.md`): crystal, clock options and the behaviour when the crystal does not start; the activity-LED rows and notes are removed.
- CI compiles Tsurugi with `clock=24crystal` (the 20 MHz internal build is kept).

Compile-checked for all five clock options; **not yet run on the crystal-equipped board**.

### Kunai: board Rev.0.3 - LED_BUILTIN on D13, TX / RX LEDs removed

Board Rev.0.3 replaces the two USB-CDC activity LEDs of rev0.2 (PD4 / PD5 = D11 / D12) with one user LED on PD5. PD4 is no longer connected.

- **`LED_BUILTIN` is now D13 (PD5), a user LED that lights on HIGH** (`variants/WazamonoKunai/pins_arduino.h`, `wazamono_kunai_init.cpp`). The LED is wired +3V3 -> LED -> resistor -> pin, i.e. active-LOW at the pin; `initVariant()` sets `PORTD.PIN5CTRL` INVEN (DS40002576B 18.5.16), so `digitalWrite(LED_BUILTIN, HIGH)` lights it and `digitalRead()` returns the value written. The pin is handed to the sketch as an output with the LED off. Previously `LED_BUILTIN` was D11 (PD4, shared with the TX LED) and lit on LOW - **a sketch that lit the LED with LOW must be changed**.
- **`D11` / `D12`, `A11` / `A12`, `AIN4`, `LED_BUILTIN_TX` / `LED_BUILTIN_RX` are no longer defined on Kunai**, and the activity-LED driver is removed from `wazamono_kunai_init.cpp` (the core's weak no-op CDC hooks are used). Pin numbers 11 and 12 are gaps: writing to them is ignored. PD4 keeps table index 14 as `NOT_A_PIN`, with its digital input buffer switched off.
- **`Serial1.swap(3)` is no longer offered on Kunai**: USART0 ALT3 is TX = PD4 (not connected) / RX = PD5 (the LED).
- **The USB bootloader blinks PD5 instead of PD4** (`build_wazamono.sh` / `.bat`, `bootloaders/hex/usbcdcboot_wazamonokunai.hex` rebuilt with avr-gcc 15.2.0-wazamono2; still active-LOW at the pin, as the bootloader does not use INVEN). **Re-burn the bootloader on Kunai** to get its LED indication on the new LED; the old bootloader still uploads, but blinks a pin with nothing on it. The Tachi and Tsurugi hex files are unchanged.
- On a rev0.2 board the former RX LED (PD5) becomes `LED_BUILTIN` and the former TX LED (PD4) stays dark.
- Documentation (`WazamonoKunai.md` / `.ja.md`): pin table, LED section and XIAO comparison updated.

Compile-checked (24 MHz and 12 MHz clock options); **not yet run on a Rev.0.3 board**.

### Bootloader build scripts find the manually installed toolchain

`bootloaders/usbcdcboot/build_wazamono.bat` / `.sh` predate `tools/setup_toolchain.bat` / `.sh` and never looked where that script puts the toolchain, so on a manual (sketchbook `hardware/WazamonoCore`) install they reported "no avr-gcc toolchain found".

- **New search location `<checkout>/tools/avr-gcc/<version>/bin`** (the `setup_toolchain` layout), tried right after the explicit override (`AVRGCC_ROOT` / `GCC_BIN`). The Board Manager location and the old sketchbook `Arduino/tools/avr-gcc` folder are still searched after it.
- **`build_wazamono.bat` now stops on errors.** The two error exits were written `popd ^& exit /b 1`; the escaped `&` made `exit` an argument of `popd`, so the script printed a syntax error and carried on with an empty toolchain path. It also ignored a failing `make`. It now exits with code 1 when no toolchain is found or a board fails to build, names the failed boards, and leaves `bootloaders/hex/` untouched in both cases.
- `build_wazamono.bat`: a version folder is accepted only if it contains `bin\avr-gcc.exe` (an empty folder left by an uninstalled Board Manager package is skipped). Header table corrected: Tsurugi is built with VREG = 1.
- `build_wazamono.sh`: the header listed a "legacy stock build" location that the script never searched; the line is removed.

The hex files are unchanged. `build_wazamono.sh` was run on Linux against the `setup_toolchain` layout and reproduces the three committed hex files; **`build_wazamono.bat` has not been run on Windows yet.**

### USB CDC

- **TX activity LED stayed lit after the USB cable was unplugged, and `Serial` output went to a host that was not there** (`usb_cdc.c`, `usb_core.c`, the three variant `*_init.cpp`). Two departures from the 32U4 core (ArduinoCore-avr `CDC.cpp` / `USBCore.cpp`) that the Leonardo-style activity LEDs are modelled on:
  - `usbCdcWrite()` / `usbCdcWriteByte()` accepted data regardless of the port state, so a sketch printing to an unopened or unplugged port still loaded a packet into EP3 IN; the TX LED lights when that packet is armed, and because the SOF tick that expires the ~100 ms pulse had stopped with the bus, the LED stayed on. Writes are now accepted only while the port is open - enumerated, DTR held, bus not suspended - and dropped otherwise, the `Serial_::write()` rule ("just like with a UART"). `usbCdcReady()` / `if (Serial)` apply the same test.
  - The stack did not watch the bus SUSPEND event (3 ms idle, DS40002548B 28.4.10). On the 32U4 a pulled cable takes the USB macro's supply with it and `USB_Send()` fails on its 250 ms timeout before `TXLED1`; the DU's macro runs on the internal regulator without VBUS, so nothing stopped the pump. `USB0.INTCTRLA` now enables SUSPEND and RESUME: on suspend the TX ring is discarded, an armed EP3 packet is un-armed and the new weak hook `usb_cdc_on_bus_suspend()` lets the variant end a running activity pulse (Tsurugi / Tachi / Kunai extinguish only an LED the pulse itself lit, never a pin a sketch drives); RESUME or a bus reset reopens the port. DTR is kept across a host sleep, so a serial monitor left open keeps working after the PC wakes. `usbCdcSuspended()` added for diagnostics.

### Analog

- **`init_ADC0()` now writes `CLKCTRL.MCLKTIMEBASE` on the AVR DU** (`wiring.c`). The DU ADC times its internal delays (start-up, the 40 µs internal-reference settling, temperature sensor) in units of this register, which DS40002548B 32.3.1 lists as ADC initialisation step 1 but which the Dx-family `init_clock()` never set (DA/DB/DD have no such register). It was left at its reset value 0, so no internal-reference settling ever happened and conversions against `INTERNAL1V024`…`INTERNAL4V096` returned 0 or 1023 - found through `vddRead()` on a Tachi. Value is the number of CLK_PER cycles ≥ 1 µs, 24 at 24 MHz.
- **ADC prescaler for the 16 MHz and 12 MHz clock options corrected** (`wiring.c`, `init_ADC0()`): both selected ÷4, giving CLK_ADC of 4 MHz and 3 MHz against the DU's 2 MHz maximum (DS40002548B Table 35-23). Now ÷8 and ÷6 respectively (2 MHz), with the whole chain re-derived as the smallest divisor at or below 2 MHz.

- **`vddRead()` added** (`wiring_analog.c`, `Arduino.h`, `Ref_Analog.md`): one 10-bit conversion of the ADC's VDD/10 channel against the internal 2.048 V reference, returned as VDD in units of 10 mV (5.00 V → 500, 3.30 V → 330; 20 mV step, no averaging). 2.048 V rather than 1.024 V keeps the ADC at its normal ~2 MHz clock - DS40002548B Table 35-22 restricts a sub-1.8 V reference to ≤ 500 kHz - so the call is about 55 µs, dominated by the 40 µs reference settling the ADC inserts itself (timed by `MCLKTIMEBASE`, see below; ADCBUSY is checked as well). Every ADC register touched is restored afterwards so `analogRead()` is unaffected; returns 0 if a conversion is already running. Divider ±10 % and reference ±4 % per the datasheet, so it is a supply monitor rather than a calibrated meter.
- **`tempCRead()` / `tempFRead()` added** (`wiring_analog.c`, `Arduino.h`, `Ref_Analog.md`): on-chip temperature sensor per DS40002548B 32.3.3.8 (2.048 V reference, 32 µs sample, SIGROW gain/offset calibration applied), returned as tenths of a degree (253 = 25.3 °C, 776 = 77.6 °F), integer math only. Shares the save/convert/restore helper with `vddRead()`; about 80 µs. `INT16_MIN` if a conversion is already running. Die temperature, not ambient, and absolute accuracy is only about ±10 °C across parts and supply voltages (the reading moves 6-7 K per 1 % of reference error; measurements on four boards in `Ref_Analog.md`) - use it for trends or add a one-point offset per unit.

### Manual (sketchbook) installs

- **`make_platform_local.bat` / `platform.local.txt` replaced by `tools/setup_toolchain.{sh,bat}`.** `platform.local.txt` only affects compilation: for sketch upload and *Burn Bootloader* arduino-cli falls back to `{runtime.tools.<name>.path}`, and Arduino IDE 2 does not scan the sketchbook's `Arduino/tools/` at all, so a manual install could still end up with a foreign `avrdude`. The new scripts read `docs/package_wazamono_index.json`, download the avr-gcc / avrdude versions it lists from the wazamono-toolchain releases (SHA-256 verified) and place them under `hardware/WazamonoCore/tools/<name>/<version>/` — the one location IDE 2 / arduino-cli registers as `{runtime.tools.<name>-<version>.path}`. `platform.txt` now pins those exact versions (`avr-gcc-15.2.0-wazamono2`, `avrdude-8.1-wazamono2`) for `compiler.path` and `tools.wzavrdude.path`, so Board Manager and manual installs resolve identically; the scripts warn if the pin and the index drift apart and delete a leftover `platform.local.txt`.

## v0.0.7 — Kunai bring-up, Tachi pin map rev.5, Ethernet shield support

The first release in which all three boards (Tachi rev.5, Tsurugi rev.C, Kunai rev0.2) were brought up on real hardware from a blank MCU: SerialUPDI bootloader flash, USB-CDC enumeration, sketch upload and a common GPIO/ADC/PWM loop-back check. Two bugs that blocked the Kunai were found and fixed (USB enumeration on the AVR32DU20, and the manual-install `avrdude` selection), and every board now enumerates with its own USB identity. The W5100 Ethernet library is bundled with the SPI-clock fix the AVR DU needs, and the Clock menu grew to 24/20/16/12 MHz.

### Fixes affecting all boards

- **All three boards enumerated as the Tachi (`0x1209:0x0006`, "Wazamono Tachi")** (`usb_descriptors.{h,c}`): the core's USB descriptor file only includes `<avr/io.h>` and its own header, so the `USB_PID` / `USB_PRODUCT` defaults in each variant's `pins_arduino.h` never reached it and the Tachi fallback was used everywhere. The application PID and product string are now selected by the board macro (`ARDUINO_AVR_TSURUGI` / `ARDUINO_AVR_KUNAI`, derived from `boards.txt`), the same way the bootloader already did: Tachi `0x0006` / Tsurugi `0x0008` / Kunai `0x000A`. `-DUSB_PID` still overrides.
- **Manual (sketchbook) installs used whatever `avrdude` the IDE had installed** for uploads and *Burn Bootloader* — typically `arduino:avrdude 8.0.0`, which is not the Wazamono build (`platform.txt`, `boards.txt`, `programmers.txt`, `make_platform_local.bat`): arduino-cli force-sets `tools.<name>.path` to `{runtime.tools.<name>.path}` for every tool name it knows, ignoring `platform.txt` and `platform.local.txt`, and it only scans `Arduino15/packages/*/tools` and `Arduino/hardware/*/tools` (not `Arduino/tools`). The upload tool is therefore renamed **`wzavrdude`**, which matches no installed tool and so honours the configured path. Board Manager installs are unaffected (the default is still `{runtime.tools.avrdude.path}`, resolved from `toolsDependencies`). `make_platform_local.bat` now writes `tools.wzavrdude.path`, and `Installation.md` documents the expected `Arduino/tools/avrdude/8.1-wazamonoN` layout.
- **`abs()`, `bitToggle()` and `analogReference(EXTERNAL)` restored** — three ArduinoCore-avr API items that classic Uno / Pro Micro sketches use but this core lacked (`Common.h`, `core_devices.h`): `abs()` fell through to `int abs(int)` and silently truncated `float` / `double` / `long` arguments (`abs(-100000L)` returned 31072); it is now a function template (integer calls still bind to the C function, and `std::abs()` keeps working). `bitToggle()` was missing. `EXTERNAL` was guarded by a macro nothing defined; `EXTERNAL_VREF_AVAILABLE` is now set for the DU (which has a VREFA input) after `__AVR_DU__` exists.
- **`analogReference(INTERNAL)` now builds and means 2.500 V on every board**: ArduinoCore-avr's `INTERNAL` meant 1.1 V on the Uno R3 and 2.56 V on the Pro Micro; the DU has neither. 2.500 V is within the reference's ±4 % of the Pro Micro value and needs only VDD ≥ 2.7 V. `INTERNAL1V1` / `INTERNAL2V56` stay undefined on purpose (the part cannot produce them); use `INTERNAL1V024` / `INTERNAL2V048` / `INTERNAL2V500` / `INTERNAL4V096` when the voltage matters.
- **Servo: `detach()` left the TCB in periodic-interrupt mode**, so the `analogWrite()` pin driven by that timer (D3 on Tachi, where Servo takes TCB1) stayed dead for the rest of the run. `finISR()` now restores 8-bit PWM mode, mirroring `Tone.cpp`. Applied to both bundled Servo copies. Note that the DU has only TCB0/TCB1, so with millis on TCB0 a sketch cannot use Servo and `tone()` together (both claim TCB1's vector).
- **UART synchronous / SPI-host modes**: the BAUD fraction bits are zeroed in `syncBegin()` / `mspiBegin()` as the datasheet requires.
- Wire: `masterTransmit()` / `masterReceive()` declared their length parameter as `auto *`, a C++20 extension that produced four `-Wc++20-extensions` warnings for every sketch including `Wire.h`.
- `wdt_compat.h` is included from `Arduino.h` again: the wazamono toolchain ships stock avr-libc 2.3.2, whose `wdt_enable()` / `wdt_disable()` do a read-modify-write inside the CCP window on the AVR DU (write silently dropped). The shim is correct on both stock and fixed avr-libc.

### Bootloader

- **Kunai (AVR32DU20) failed USB enumeration** — Windows reported "unknown USB device (invalid configuration descriptor)" while the device descriptor read fine (`usbcdcboot/src/usb_min.c`): the 67-byte configuration descriptor was the only IN transfer longer than one packet and was sent zero-copy by pointing `EP0.IN.DATAPTR` at the descriptor itself. The USB peripheral reads endpoint data buffers from internal SRAM only (DS40002548B / DS40002576B 28.3). On the avr64du32 the descriptor happened to live in SRAM (`-mrodata-in-ram`), so Tachi and Tsurugi worked; on the avrxmega3 avr32du20 `.rodata` is memory-mapped flash at 0x8000+, and the pointer (0x8EB1 in the shipped hex) returned garbage on the bus. EP0 IN data is now always staged through the SRAM scratch buffer (sized to the largest descriptor, +3 B .bss). All three `.hex` files rebuilt; `.text` 3636 / 3638 B, within the 4 KB budget.

### Libraries

- **Ethernet (W5100 / W5200 / W5500) bundled**, based on arduino-libraries/Ethernet 2.0.2 with 13 stock examples. On a 24 MHz AVR DU the stock `SPISettings(14000000)` rounds to **12 MHz** (the prescaler only offers /2, /4, /8 …), which a W5100 cannot follow — register reads come back shifted by one bit and `hardwareStatus()` reports no hardware. The Uno R3 never saw this because 16 MHz → 8 MHz. The bundled copy requests 8 MHz on `ARDUINO_ARCH_MEGAAVR` (6 / 8 / 5 / 6 MHz at 12 / 16 / 20 / 24 MHz) and uses atomic `OUTSET` / `OUTCLR` chip-select writes; the API is unchanged. On the Tsurugi a Uno R3 Ethernet shield plugs in directly (CS = D10, SD CS = D4). Verified on hardware with a W5100 shield.
- **SPISlave supports the Tsurugi** (SS = PD7 = the AREF header pin, ALT4 position) via the new `PIN_SPI_SS_HARDWARE` variant macro (Tachi PD7/D18, Tsurugi PD7/D20, Kunai PA7/D1). While SPISlave is active, AREF is the SS input and is exclusive with `analogReference(EXTERNAL)`, GPIO/analog use of D20/A20, and Serial2.
- Library READMEs, header comments and example sketches re-synchronised with the current pin maps of all three boards (several Tachi rev.2-era and pre-rev.3 Tsurugi numbers had survived). AnalogComp offers AINP4 (PC3) on every board.

### Clock

- **Clock menu: 24 (default) / 20 / 16 / 12 MHz internal on all three boards.** CLK_USB is generated from OSCHF's fixed 4 MHz tap through PLL48M and is independent of the main clock; CLK_PER only needs ≥ 12 MHz (DS40002548B 12.3.4.1.1 / 28.3.1.1), so USB-CDC works at every option. `usb_core.c` emits a `#warning` if F_CPU ever drops below 12 MHz. Hardware testing has been done mainly at 24 MHz.

### Tachi

- **Pin map rev.5** (crystal-less board): PC3 moves onto the header as **D4** (A6, TCB1 PWM via CCL LUT1); **A4 / A5 = PF4 / PF5 = D22 / D23** on test pads TP1 / TP2 (no header); **D17 (PF3) is now a dedicated user `LED_BUILTIN`** that the core never drives; **D30 = PA0 = TX activity LED, D31 = PA1 = RX activity LED** (all three LEDs active-LOW). PF6/PF7 are indices 32/33 (34 pins). TCB1 PWM adopts the exclusive three-outlet mux like the Tsurugi: D3 (TCB1 WO), D4 (LUT1) and D7 (LUT0), last `analogWrite()` wins, default D3.
- Analog aliases run densely **A11..A20** (A11 = D0 … A20 = D17); the former A11 gap mirrored the Leonardo's A11 = D12, which does not exist on the Pro Micro form factor, so it bought nothing.

### Kunai

- **Second TCB1 PWM outlet on D2**: Kunai now uses the same exclusive routing mechanism as Tachi and Tsurugi (`WAZAMONO_TCB1_PWMMUX`). `analogWrite()` delivers TCB1's 8-bit waveform to **D0** (PC3, CCL LUT1-OUT default position) or **D2** (PD6, CCL LUT2-OUT ALT1 position, DS40002548B 17.2.2); the pin most recently written takes the output (default D0), both share TCB1's frequency and duty, and `tone()` suspends both. D2 is also the Serial2 TX pin, so D2 PWM and Serial2 are alternatives. This matches the Kunai pin-configuration table, which had listed D2 as `TCB1+LUT2` while the core only implemented D0. The LUT2 ALT1 → PD6 route has not yet been measured on hardware; the LUT bytes are identical to the silicon-verified LUT0/LUT1 routes and only CCLROUTEA differs.
- **Bring-up notes and rev0.2 erratum** (WazamonoKunai.md / .ja.md, "Uploading"): boards ship with JP1 (5 V / 3.3 V select) open on both sides — the MCU's VDD is unpowered until it is bridged, although the power LED (on the LDO output) lights; the **silkscreen of the two back pads is swapped** — the pad marked `VCC` is UPDI (PF7) and the pad marked `UPDI` is VCC; UPDI needs only GND + UPDI with the board powered over USB. Development PIDs corrected to the real values (application `0x000A`, bootloader `0x0009`).

### Core

- **LUT-routed PWM edges are now synchronized** (`WAZAMONO_LUTPWM_FILTSEL`, default SYNCH): the CCL truth-table output is combinational, and DS40002548B §30.3.1.5 notes that it may produce short glitches when the input changes — i.e. on every PWM edge. On a scope this showed as a brief wobble on the rising edge of LUT-routed pins (Tachi D4/D7, Tsurugi D3/D4, Kunai D0/D2) that the direct TCB WO pin does not have. The LUT output is now re-clocked on CLK_PER (2-cycle delay, 83 ns at 24 MHz, applied to both edges, so the duty cycle is unchanged). `-DWAZAMONO_LUTPWM_FILTSEL=0` restores the zero-latency combinational path for comparison.
- `WAZAMONO_TCB1_PWMMUX` no longer requires a direct WO outlet: `WAZAMONO_TCB1_PWM_WO_PIN` may be left undefined (Kunai has none — TCB1's WO positions are PA3/SCL and the absent PF5), in which case the CCMPEN code paths are compiled out. Tachi and Tsurugi are unchanged.
- **Board identification macro follows the Arduino convention**: `ARDUINO_AVR_TACHI` / `ARDUINO_AVR_TSURUGI` / `ARDUINO_AVR_KUNAI` (`boards.txt` `build.board`, passed as `-DARDUINO_{build.board}`), replacing `WAZAMONO_<BOARD>_PINOUT` / `WAZAMONO_BOARD_<BOARD>` / the interim `WAZAMONO_AVR_<BOARD>`. Variants keep a guarded fallback for builds outside the IDE.

### Documentation

- English is now the primary language: `README.md`, `Installation.md`, `Libraries.md`, `ChangeLog.md`, `CODE_OF_CONDUCT.md`, the library READMEs and the three board documents are English, with Japanese versions as `*.ja.md` (README, board documents). The changelog is maintained in English only.
- Board documents cross-checked against the pin-configuration tables and variants (timer counts, ADC channel counts, Kunai SPI SS / AC0 inputs, EVOUTD on D9, LED roles); Tsurugi gains a Uno R4 (RA4M1) comparison verified against the Renesas datasheet; benchmark sections (Dhrystone / Whetstone) added.
- WazamonoKunai.md / .ja.md: D2 row, PWM section and the XIAO compatibility notes updated for the D0/D2 routing; SPI-clock note added to all three board documents (see Ethernet above); clock-options table updated to four entries.
- `Libraries.md`: Ethernet entry added.

### CI

- `compile-examples.yml` builds the Ethernet examples, and the 16 / 20 / 12 MHz clock options once each (Tachi / Tsurugi / Kunai).

### Verified on hardware

- Kunai rev0.2 ×3 (two 3.3 V, one 5 V): SerialUPDI bootloader flash, USB-CDC enumeration, sketch upload.
- Tachi rev.5 and Tsurugi: USB-CDC upload; W5100 Ethernet shield on a AVR64DU32 board.
- Not yet measured: the Kunai LUT2 → D2 PWM route on silicon; 20 / 16 / 12 MHz operation beyond compile checks.

---

## v0.0.6 — Pro Micro compatibility validation on Tachi and the fixes it produced / Tsurugi pin map rev.3

Compatibility with the Pro Micro (ATmega32U4) was validated end to end on Wazamono Tachi rev.4 hardware (3.3 V and 5 V units), and the core bugs found along the way were fixed. This release also includes support for Tsurugi hardware rev.C and the switch of SerialUPDI to avrdude 8.1.

### Fixes affecting all boards

Bugs found during validation that affect all three Wazamono boards (and other DxCore-derived targets).

- **`analogWrite(pin, 0)` / `analogWrite(pin, 255)` did not make the pin an output** (`wiring_pwm.c`): The Arduino AVR core calls `pinMode(pin, OUTPUT)` before the 0/255 branches and explicitly states that analog output pins do not need `pinMode()`, but this core returned from the end-point branches without setting the direction. On a pin without a prior `pinMode()`, `analogWrite(pin, 0)` left it Hi-Z and `analogWrite(pin, 255)` merely enabled the pull-up without driving. The normal PWM path goes through `_setOutput()` at the end, so only the two end-point values were affected — but those are exactly the places where `pinMode()` is easy to omit ("start a fade from 0", "write ON/OFF with `analogWrite()`").
- **`HardwareSerial::getPin()` always returned `NOT_A_PIN`** (`UART.cpp`): The argument order of `_getPin()` did not match its declaration, so the requested pin index went into `mux_count` and the mux count into `pin`. The `pin > 3` guard then rejected every index on parts whose USART0 has five or more mux options (including the AVR DU). Ordinary UART use never calls `getPin()`, so nothing showed, but `mspiBegin()` / `syncBegin()` use it solely to set the XCK pin's direction and inversion, so **USART SPI host mode and synchronous mode silently did nothing**.
- **TCB PWM did not resume after `noTone()`** (`timers.h`): `disableTimer()` in `Tone.cpp` contains code to return the TCB to PWM mode, but it was wrapped in `ENABLE_TCB_PWM`, a constant defined nowhere in the core. Since `init_TCBs()` puts every TCB other than the millis one into 8-bit PWM mode, this core does use TCBs for PWM, and with the restore code compiled out, **one `tone()` killed `analogWrite()` on the affected pin until reset**. On Tachi millis uses TCB0, so `tone()` takes TCB1 and the casualty is D3.

### AVR DU fixes

- **Internal ADC channels turned into real I/O pins** (`wiring_analog.c`): `analogRead()` / `_analogReadEnh()` masked the channel with `0x3F`. MUXPOS on the AVR DU is 7 bits, and the internal channels are at 0x40 (GND) / 0x42 (TEMPSENSE) / 0x44 (VDDDIV10), a different layout from tinyAVR/Dx's 0x30–0x33. After masking, `ADC_GROUND` → AIN0, `ADC_TEMPERATURE` → AIN2, `ADC_VDDDIV10` → AIN4, so **an unrelated I/O pin was read without any error** (on hardware, VDD read as 1.4 V and the internal temperature as 415 °C). The invalid-channel check also assumed 0x30–0x33, so it was changed to accept only the correct DU values.
- **`analogClockSpeed()` returned garbage** (`wiring_analog.c`): An `int16_t` PROGMEM table was read with `pgm_read_byte_near()` (low byte only), and the comparison and return value dereferenced a code-space address in data space. At 24 MHz it returned −9227 kHz instead of the correct 2000 kHz, and an explicit ADC clock request selected the wrong prescaler.

### Tachi

- **Added Pro Micro (32U4) compatibility macros**: `TX_RX_LED_INIT` / `TXLED0` / `TXLED1` / `RXLED0` / `RXLED1` (TX = PC3/D30, RX = PF3/D17, both active LOW), `SerialUSB`, and `A4` (22) / `A5` (23) / `A11` (29). A4/A5/A11 are defined by SparkFun's promicro variant for unconnected pins; they were undefined in this core, so sketches failed to compile. The same numbers are assigned, but on Tachi they are all gaps in the pin table, so they compile and become safe no-ops at run time (they never land on a different real pin).
- `SERIAL_PORT_HARDWARE_OPEN` changed from `Serial2` **to `Serial1`**. This matches SparkFun's value, and by definition Serial1 on D0/D1 is the legitimate "first free port" (Serial2 is exclusive with SPI SCK/SS).

### USB CDC

- **Added the Leonardo `Serial_` CDC accessors** (`USBSerial.h`): `dtr()` / `rts()` / `baud()` / `stopbits()` / `paritytype()` / `numbits()` / `readBreak()` and the two enums, implemented with the same names, meaning, and raw values as ArduinoCore-avr. The state was already held by `usb_cdc.c`; the missing accessors were added and the wValue of `SEND_BREAK`, previously answered with a ZLP and discarded, is now latched. The classic USB-to-serial bridge sketch that picks up the host's baud rate with `Serial.baud()` and passes it to `Serial1.begin()` did not even compile before.

### SPISlave

- **The first two bytes of a primed response could not be overwritten**: With BUFWR = 1, DATA writes while DREIF is low are silently dropped (DS40002548B Figure 26-4), so `setData()` could not replace the zeros loaded by `begin()`, and the first transaction was preceded by two zero bytes. ENABLE is now cycled before priming to flush the transmit path.
- **A lingering BUFOVF jammed the receive path**: When the host clocks faster than the interrupt handler can keep up, the client overflows, and BUFOVF is not cleared until the receive FIFO is drained — even across `end()` / `begin()`. In that state RXCIF never sets, the SPI interrupt stops refilling the response, the shift register echoes MOSI one byte late, and the SS rising-edge handler reports empty transactions. **One failure at high speed left the board unable to communicate at any speed until reset.** `begin()` / `end()` / the priming path now read DATA three times to empty the FIFO.
- Fixed the comment in `SPISlave.h` (Tachi's SS is PD7 = D18 = A0; it still said D4 from an older revision).

### Non-canonical pin numbering

- **`_getPin()` derived RX/XDIR as pin number + 1** (`UART.cpp`): That is the correct relationship for PORT bit positions, but the function returns Arduino pin numbers, so it only holds when the variant numbers pins in port bit order. Tachi has TX = PA4 = D1 / RX = PA5 = D0, so `getPin(1)` returned D2 (PA2 = Grove SDA). When `NONCANONICAL_PIN_NUMBERS` is defined, the bit position is advanced within the same port and mapped back. Canonically numbered variants behave as before.

### Behavior confirmed by validation (no change)

Items confirmed on Tachi rev.4 hardware and judged not to need a fix. See WazamonoTachi.md for details.

- The 36-entry pin map, analog aliases, and no-op behavior of reserved pins are as designed
- PWM on D3/D5/D6/D9/D10 is the same set as the Pro Micro (D14/D16 added, exclusive with SPI). All 7 channels are unified at 1470.6 Hz (the 32U4 mixes 490/980 Hz)
- Despite having no crystal, the clock measured within ±0.1% (n = 2, both 5 V and 3.3 V). Serial1's overall baud error is at most 0.08%, more than 25× inside the ±2% tolerance for 8N1. Auto-tune is effectively idle because the raw accuracy already beats its 0.4% step resolution
- The ADC is natively 10-bit and `analogRead()` returns 0–1023 (same as the 32U4). The four internal references agree with each other within 0.3%. No differential ADC (the 32U4 has one) / extendable to 13 bits by accumulation
- External interrupts work with RISING/FALLING/CHANGE/LOW on all 18 header pins (the 32U4 has only 5, with LOW limited to INT0–3). Latency is about 5–7 µs, with a linear 0.33 µs/bit difference by PORT bit position (r = 0.995, lower bits faster)
- Communication between two identical units using USART0 SPI host mode and SPI0 client mode works in all four modes. The stable ceiling is 1 MHz (limited by interrupt contention on the same CPU, not the SPI hardware)

### Known incompatibilities (by design, will not be fixed)

- The PWM pin that `tone()` steals differs (Timer1 → D9/D10 on the 32U4; TCB1 → **D3** on Tachi)
- `digitalPinToInterrupt()` is the identity mapping and never returns `NOT_AN_INTERRUPT`. Passing a gap pin is rejected on the `attachInterrupt()` side and becomes a no-op, but sketches that branch on `NOT_AN_INTERRUPT` will not take that branch
- EEPROM 1 KB → **256 B** (DS40002548B Table 8-3; fixed at 256 B on every AVR DU part). SRAM 2.5 KB → 8 KB, Flash 32 KB → 64 KB
- The `analogReference()` options differ (the 32U4's `INTERNAL` / `INTERNAL1V1` / `INTERNAL2V56` are **deliberately undefined**. Silently mapping them to a nearby value would quietly corrupt measurements, so a compile error that gets noticed was chosen instead)
- A0 (PD7) doubles as VREFA, so using the external reference takes away A0 / SPI SS / Serial2 RX at the same time
- `LED_BUILTIN` = 17 (13 on the 32U4; unconnected pins in both cases), `SS` = 18 (17 = RX LED on the 32U4), the numeric values of `A6`–`A10` are the pins' own numbers (the 32U4 uses the Leonardo duplicate numbers 24–28; the pins referred to are the same)

### Bootloader

- Tachi's bootloader hex is now generated **for avr64du32 / LED = PF3 / VREG = 0**. All compatibility validation in this release was done on rev.4 hardware flashed with this hex. The v0.0.5 note that "`usbcdcboot_wazamonotachi.hex` is still built for avr64du28/PA0" is resolved (Tachi briefly considered the AVR64DU28 but returned to the AVR64DU32 for board-area reasons).

### Tools

- **SerialUPDI now works without Python**: The three `SerialUPDI - *` programmer entries were switched from `prog.py` (pymcuprog) to avrdude 8.1's `-c serialupdi`. This fixes the manual / git installation case where `megaavr/tools/python3/` does not exist and Burn Bootloader failed with `executable file not found in %PATH%`.
- As a side effect, there is no longer a dependency on `bootloader.serupdifuse5`, which the upstream DxCore AVR DU section never defined. Fuse programming is unified on the `avrdudefuse5` path, the same as PICkit / nEDBG / Atmel-ICE.
- `megaavr/tools/prog.py` and `megaavr/tools/libs/` remain in the tree but are no longer referenced by any recipe (`bootloader.pymcuprogstring` is likewise unused).

### Tsurugi pin map rev.3 (contains breaking changes)

Changes for Tsurugi hardware rev.C. Tachi / Kunai are unaffected.

- Pin map rev.3: **D4 = PC3 (was D7) / D7 = PF4 (was D4) swapped**. D4 becomes the default position of CCL LUT1-OUT. A10/A13 follow the D numbers.
- **AREF (PD7) exposed as D20/A20**: When the external reference is not in use, it is available as GPIO / SPI0 hardware SS (ALT4) / Serial2 RX (a structural feature of modern AVRs; impossible on the Uno R3).
- **Serial2 added**: Fixed to USART1 ALT2 (TX = D13/PD6, RX = D20/PD7). Shared with D13 (SCK) and AREF, so it cannot be used while SPI or the external reference is in use.
- **Exclusive TCB1 PWM**: The `analogWrite()` output is selected from D3 (LUT0 ALT) / D4 (LUT1 default) / D7 (TCB1 WO direct). The pin most recently written takes the output (default D3). The `WAZAMONO_TCB1_PWMMUX` mechanism was added to the core (the single-path `WAZAMONO_TCB1_LUTPWM_*` on Tachi/Kunai is unchanged).
- **D7/D8 swapped (following the final board rev.C)**: D7 = PF5 (AIN21, the direct TCB1 WO PWM output) / D8 = PF4 (AIN20, no PWM). A13/A14 follow the D numbers.
- **Crystal removed**: The clock selection menu was removed from boards.txt and the clock fixed at the internal OSCHF 24 MHz (same policy as the Uno R4). USB's 48 MHz continues to come from PLL48M + SOF auto-tuning.
- **USB-CDC TX/RX LEDs**: PA0 (TX) / PA1 (RX), freed by removing the crystal, now drive activity LEDs (active LOW, 100 ms one-shot, Pro Micro convention). Directly controllable with `digitalWrite()` as **D30 (TX) / D31 (RX)** (D21–D29 are no-op gaps). In addition to `PIN_LED_TX` / `PIN_LED_RX` / `LED_BUILTIN_TX` / `LED_BUILTIN_RX`, the Leonardo-compatible `TXLED1/TXLED0/RXLED1/RXLED0` macros are defined.

### Documentation

- WazamonoTsurugi.md updated to pin map rev.3 (D4/D7, D20/AREF, Serial2, exclusive PWM, clock section, LED table, and in the power section the EN divider values 100k/100k and the start-up voltage of about 5.0 V).

---

## v0.0.5 — Pin map rev.4 (Tachi returns to the AVR64DU32)

Changes for Tachi hardware rev.4. **Tachi requires burn-bootloader to be redone** (the MCU returns from avr64du28 to avr64du32). Tsurugi / Kunai are unchanged.

### Tachi (breaking changes)

- MCU returned from **AVR64DU28 → AVR64DU32 (TQFP-32)**. The TQFP package was needed for board-area reasons, and the feature loss of the 28-pin part did not justify its cost saving (about ¥20). The crystal-less design (internal OSCHF fixed at 24 MHz) continues.
- Pin map rev.4: D4 = **PF4** (A6), D7 = **PA6** (A17/XCK), D8 = **PA7** (A8/XDIR/AC0 output/EVOUTA/CLKOUT), D17 = **PF3** (A21), D18 = PD7 (A0/SPI SS/Serial2 RX/VREFA), D19 = PF0 (A1), D20 = **PF1** (A2), D21 = **PF2** (A3/EVOUTF), **D30 = PC3 (A34) restored**. Gaps are D11–D13 and D22–D29.
- LEDs returned to the Pro Micro convention of two (both active LOW): **RX LED = D17 (PF3) = `LED_BUILTIN` = `LED_BUILTIN_RX`**, **TX LED = D30 (PC3) = `LED_BUILTIN_TX`**. No dedicated user LED (the old D13).
- **PA0 and PA1 are unconnected on the board; PF5 is hidden (reserved)**: They are hidden indices (NOT_A_PORT/NOT_A_PIN) and become no-ops if operated by mistake. AIN21 (PF5) is unavailable and the `AIN21` macro is not defined.
- EVOUTF (PF2 = D21) restored. LUT3 is fully usable (IN0/IN1/IN2 = A1/A2/A3, OUT = D17). LUT1-OUT is D30 (TX LED).
- Analog aliases: A0–A3 = D18–D21, A6–A10 Pro Micro compatible, A11 remains a deliberate gap, A12–A17 = D0–D7, A18–A21 = D14–D17, A34 = D30.

### Bootloader

- Build matrix updated: Tachi = `avr64du32` / LED **PF3**, active LOW / VREG = 0.
- **Note: `bootloaders/hex/usbcdcboot_wazamonotachi.hex` is still built for avr64du28/PA0.** Run `build_wazamono.(sh|bat)` with wazamono-toolchain to regenerate it, commit, and then burn-bootloader the rev.4 board. The Tsurugi / Kunai hex files remain valid.

### Documentation

- The pin table in WazamonoTachi.md updated to rev.4 (fixed the AVR64DU28 label in the specification heading, removed a duplicated empty I2C table). The board menu name in the README changed to "Wazamono Tachi (Pro Micro)".
- The Tachi rows in the library READMEs (EventSystem / CustomLogic / ClockOut) and example sketches (CompToPin / PinToPin / MultipleOutputs / TCA0Demo1–4) updated to rev.4 values (EVOUTA = D8 etc.).

---

## v0.0.4 — Pin map rev.3 (Tachi on the AVR64DU28 / unified VUSB supply)

Changes for hardware rev.3. **All three boards require burn-bootloader to be redone** (mandatory for Tachi because the MCU changes, and for Tsurugi because the VREG setting changes).

### Tachi (breaking changes)

- MCU changed from **AVR64DU32 (32-pin) → AVR64DU28 (28-pin)** (cost reduction). `build.mcu=avr64du28` in `boards.txt`.
- **External crystal removed**. The clock is fixed at the internal OSCHF 24 MHz and the Clock Speed menu removed (same configuration as Kunai). PA0/PA1 freed as GPIO.
- Pin map rev.3: D4 = PF1 (A6), D7 = PA1 (no ADC), D8 = PC3 (A8), D14–D16 = SPI (unchanged), D17 = PA0, D18 = PD7 (**A0**/SPI SS/Serial2 RX/VREFA), D19 = PF0 (A1), D20 = PA6 (A2/XCK), D21 = PA7 (A3/XDIR/EVOUTA/CLKOUT). **D11–D13 are gaps** (the dedicated LED on the old D13 is gone), and the old D30 (TX LED) is gone too.
- **A single LED on D17 (PA0)**: `LED_BUILTIN` = `LED_BUILTIN_RX`, active LOW, doubling as the USB-CDC receive activity indicator. `LED_BUILTIN_TX` is undefined (referencing it is a compile error).
- Analog aliases: A0–A3 = D18–D21, A6–A10 remain Pro Micro compatible, **A11 deliberately undefined** (to prevent confusion with the Leonardo's A11 = D12), A12–A16 = D0–D5, A17 a reserved gap, A18–A20 = D14–D16.
- EVOUTF removed (PF2 does not exist). Event outputs are EVOUTA (D21) / EVOUTD (D9).
- Serial2 RX moved from D4 → **D18** (TX stays on D15). The SPI SS label also moved from D4 → **D18** (same PD7).

### Tsurugi

- No pin map changes.
- **VUSB (the USB transceiver's 3.3 V) is now supplied by the on-board external 3.3 V LDO (NJM2881F33) instead of the internal USB regulator**, unifying the circuit with Tachi / Kunai (power configuration 3s). `-DUSB_VREG_INTERNAL` removed from `boards.txt`, and the bootloader is built with VREG = 0.

### Kunai

- On-board LED numbering and roles changed to follow the XIAO: **D11 = PD4 = LED_BUILTIN + TX activity LED / D12 = PD5 = RX activity LED** (renumbered from the old D13/D14, and the TX/RX roles swapped). Analog aliases A13/A14 → A11/A12.
- Indices 13/14 become gaps, so `digitalWrite(13, ...)` aimed at the XIAO's user LED "13" is a harmless no-op.

### Bootloader

- Build matrix updated: Tachi = `avr64du28` / LED **PA0**, active LOW / VREG = 0; Tsurugi = VREG = 0 (changed); Kunai = unchanged.
- **Note: the hex files in `bootloaders/hex/` have not been regenerated as of this release.** Run `build_wazamono.(sh|bat)` with wazamono-toolchain (avr-gcc 15.2.0-wazamono1) to update the hex files before burn-bootloader. The old `usbcdcboot_wazamonotachi.hex` targets avr64du32/PC3 and cannot be used on rev.3 boards.

### Documentation

- WazamonoTachi.md fully revised for rev.3 (power: RAW input + Torex XC6702D501 / XC8110 / XC6503D331; crystal removed from the BOM).
- Per-board pin tables in the library READMEs (EventSystem / CustomLogic / ClockOut / SPISlave) and example sketches (CompToPin / PinToPin / MultipleOutputs / TCA0Demo1–4 / ServoMaxTest) corrected to match the current variants (including rev.1-era values that had survived on all three boards).

---

## v0.0.3 — Pro Micro compatible watchdog support

Watchdog code written for the SparkFun Pro Micro (ATmega32U4) now builds and runs unmodified.

### Added

- `cores/dxcore/wdt_compat.h` added to the core and included automatically from `Arduino.h`. Classic AVR code using `#include <avr/wdt.h>` works as-is.
  - `wdt_enable(WDTO_*)` … Correctly converts the classic `WDTO_*` values (15 ms to 8 s) to the PERIOD encoding of the AVR DU's `WDT.CTRLA` (WDTO_2S → 2.0 s etc.). The avr-libc version does not convert, resulting in wrong periods or undefined values.
  - `wdt_disable()` … Writes `WDT_PERIOD_OFF_gc` to stop the WDT.
  - `wdt_reset()` … The `WDR` instruction (common to classic and modern; the avr-libc version is used as-is).
  - `WDTO_15MS` through `WDTO_8S` defined with the classic values (0–9).
- Per datasheet DS40002548A §21.3.6 ("do not write `WDT.CTRLA` while SYNCBUSY = 1"), SYNCBUSY is awaited before writing. Consecutive `wdt_enable()`/`wdt_disable()` calls are applied reliably (avoids the "second write is ignored" problem of naive implementations).

### Notes

- `ResetWithWDT()` and friends in the existing `DxCore` library remain usable.
- This compatibility layer applies to the whole core (both Tachi and Tsurugi).
- `MCUSR` (the classic AVR reset flags) is out of scope. Code containing `MCUSR = 0;` needs separate reset-flag compatibility.

---

## v0.0.2 — Wazamono Tsurugi (beta) added

Software support for **Wazamono Tsurugi**, the Arduino Uno R3 successor, has been added.

### Added

- **Wazamono Tsurugi** variant (`variants/WazamonoTsurugi`). AVR64DU32, Uno R3 compatible pinout (D0–D13, A0–A5, AREF).
  - Numbering follows the Uno R3 standard (D0–D19 contiguous). `LED_BUILTIN` = D13 (PD6).
  - Serial: `Serial` = USB CDC, **`Serial0`** = D0/D1 hardware UART (USART0 ALT1). USART1 exists on the chip but has no usable pins on Tsurugi.
  - SPI (D11/D12/D13 = SPI0 ALT4, SS = D10) and I2C (A4/A5 = TWI0) placed per Uno R3 convention.
  - PWM: TCA0 → PORTD (D5, D6, D9, D10, D11, D12), TCB0 ALT1 → D4. **millis on TCB1**, freeing TCB0 for D4 PWM.
- **Wazamono Tsurugi** added to `boards.txt` (VID/PID application `0x1209:0x0008` / bootloader `0x1209:0x0007`).
- Board document `extras/WazamonoTsurugi.md` (including a comparison with the ATmega328P / Uno R3) added.

### Known limitations

- Tsurugi's final BOM and schematic, and its dedicated bootloader hex (`usbcdcboot_wazamonotsurugi.hex`), are in preparation.
- The VID/PID uses the pid.codes test range for development. It must be replaced with an official VID/PID before product shipment.

---

## v0.0.1 — Initial release

The first release, restructured from DxCore as a core dedicated to the Wazamono series.

### Core structure

- Derived from DxCore (1.6 series). Definitions for MCUs and board families outside the Wazamono series (DA / DB / DD / EA / EB and generic DU boards, etc.) removed.
- `boards.txt` reduced to a single board, **Wazamono Tachi (AVR64DU32)**. Menus fixed for the product (chip selection and the various option menus removed, defaults fixed).
- Only the "Clock Speed" menu kept. Selectable between 24 MHz external crystal (default) and the internal oscillator (24/20/16 MHz).

### Supported boards

- **Wazamono Tachi (太刀)** — Pro Micro successor, AVR64DU32, USB-C. Variant `WazamonoTachi` added.
  - Serial: `Serial` = USB CDC, `Serial1` = USART1 (D0/D1, fixed ALT2), `Serial2` = USART0 (D2/D3, fixed ALT2, exclusive with I2C).
  - SPI (PA4/PA5/PA6/PA7), I2C (PA2/PA3), PWM (TCA0 → PORTF D5–D10, TCB1 D3) assigned.
  - `millis()` / `micros()` use TCB0, freeing TCB1 (D3) and TCA0 (D5–D10) for PWM.
  - `LED_BUILTIN` = D17 (PD5, RX LED).

### USB

- A clean-room USB stack based solely on the USB 2.0 specification and the datasheet (DS40002548A).
- USB CDC virtual serial, USB HID, and USB-MIDI supported.
- USB CDC bootloader (STK500v1, 1200 bps touch). A double-tap of the reset button also enters the bootloader.

### Pin definitions

- In the Wazamono Tachi variant (`pins_arduino.h`), the pin assignment of each peripheral is fixed on the variant side. No `swap()` calls are needed in sketches.
- Analog inputs **A0–A3** assigned to PD3 / PD2 / PD1 / PD0 (D18–D21) to match the board silkscreen.

### Known limitations and plans

- **Wazamono Tsurugi (剣)** (Arduino Uno R3 successor) is in circuit design. A variant will be added as soon as it is supported.
- Installation from the Board Manager (JSON URL) not yet supported (manual installation only).
- The VID/PID uses the pid.codes test range for development (`0x1209:0x0006` / `0x1209:0x0005`). It must be replaced with an official VID/PID before product shipment.
