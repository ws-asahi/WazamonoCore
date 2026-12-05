/* wazamono_kunai_init.cpp - board-level initialization for the Wazamono Kunai
 * ---------------------------------------------------------------------------
 * Part of WazamonoCore (a product-specific fork of SpenceKonde/DxCore).
 * (C) Workshop Asahi 2026.  DxCore is (C) Spence Konde, LGPL 2.1 (see License.md).
 *
 * The Kunai's rev.2 pin map needs NO PORTMUX changes at startup: I2C sits on
 * TWI0's DEFAULT position (PA2/PA3 = D4/D5), SPI on SPI0's DEFAULT position
 * (PA4..PA7), USART0 on its DEFAULT position (PA0/PA1 = D6/D7, crystal-less
 * chip) and USART1 on ALT2 (set by Serial2.begin() through the normal mux
 * machinery). TCB1's WO parking and TCA0's PORTA routing are handled by the
 * core's init_TCBs()/init_TCA0() from TCB1_PINS/TCA0_PINS in pins_arduino.h.
 *
 * What remains here:
 *   1. The force-link marker. Arduino archives variant sources into core.a;
 *      without a referenced symbol the archive member would be silently
 *      dropped at link time. boards.txt passes -Wl,-u,wazamono_kunai_variant_keep,
 *      which forces this translation unit in.
 *   2. LED_BUILTIN = PD5 = D13, the user LED of board Rev.0.3.
 *      Circuit: +3V3 -> LED -> 5.1 kohm -> PD5. The pin sinks the LED current,
 *      so the circuit is active-LOW: a LOW level at the pin lights the LED.
 *      Sketches expect the Arduino Uno polarity (HIGH = lit), so initVariant()
 *      sets PORTD.PIN5CTRL.INVEN. With INVEN = 1 "input and output values are
 *      inverted" for that pin (DS40002576B 18.5.16; 18.3.2.3: PORTx.IN / OUT /
 *      OUTSET / OUTTGL operate inverted), which covers every access path at
 *      once: digitalWrite(), digitalWriteFast(), digitalRead() and direct
 *      PORTD / VPORTD register writes all see HIGH = lit.
 *      The LED is a plain user LED. The USB-CDC TX/RX activity LEDs that board
 *      rev0.2 had on PD4/PD5 are gone, so this file no longer overrides the
 *      usb_cdc_on_* hooks (the weak no-ops in usb_cdc.c apply).
 *   3. PD4, which is not connected on the board: its digital input buffer is
 *      switched off so the floating pad cannot draw input-stage current
 *      (DS40002576B 18.3.2.3, ISC = INPUT_DISABLE).
 *
 * LED_BUILTIN is handed to the sketch as an OUTPUT that is LOW (LED off):
 * left as an input, the pin would hang on the 3.3 V rail through the dark
 * LED at an undefined level. pinMode(LED_BUILTIN, OUTPUT) in a sketch is
 * therefore optional, and harmless.
 *
 * INVEN lives in PINnCTRL, which every reset clears, and the bootloader runs
 * before this code - it drives PD5 without INVEN, as an active-LOW pin
 * (build_wazamono.sh/.bat: PORTD 5 AL). pinMode(), digitalWrite() and
 * attachInterrupt() change only the pull-up / ISC bits of PINnCTRL and keep
 * INVEN; pinConfigure(LED_BUILTIN, PIN_INVERT_OFF) removes it on request.
 */

#include <Arduino.h>

#if defined(ARDUINO_AVR_KUNAI)

extern "C" { __attribute__((used)) char wazamono_kunai_variant_keep = 0; }

#define KUNAI_LED_bm  PIN5_bm   /* PD5 = D13 = LED_BUILTIN */

void initVariant(void) {
  /* PD5 arrives here as an input: either straight from reset, or released by
   * the bootloader, which leaves OUT = 1 behind (its active-LOW "off"). Invert
   * first, then load a logical LOW, then enable the driver - the pin goes from
   * high-impedance straight to a driven HIGH level, so the LED never flashes. */
  PORTD.PIN5CTRL = PORT_INVEN_bm;               /* HIGH = lit from here on */
  PORTD.OUTCLR   = KUNAI_LED_bm;                /* logical LOW = LED off   */
  PORTD.DIRSET   = KUNAI_LED_bm;                /* then output             */

  PORTD.PIN4CTRL = PORT_ISC_INPUT_DISABLE_gc;   /* PD4: not connected      */
}

#endif /* ARDUINO_AVR_KUNAI */
