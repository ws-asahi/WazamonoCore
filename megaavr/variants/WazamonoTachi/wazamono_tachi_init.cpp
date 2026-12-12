/* wazamono_tachi_init.cpp - board-specific init, LED_BUILTIN polarity and
 * activity LEDs for Wazamono Tachi
 * ---------------------------------------------------------------------------
 * Part of WazamonoCore (a product-specific fork of SpenceKonde/DxCore).
 * (C) Workshop Asahi 2026.  DxCore is (C) Spence Konde, LGPL 2.1 (see LICENSE.md).
 *
 * The board reproduces the Arduino Pro Micro / Leonardo (ATmega32U4) RX/TX
 * activity LEDs, both active-LOW, on PF4/PF5 (rev.5 had them on PA0/PA1,
 * which now carry the 24 MHz crystal X1 - nothing here may ever drive PORTA
 * bits 0/1). Pin map rev.7 gives them the Pro Micro's numbers, RX = 17 and
 * TX = 30, and swaps the roles of the two pins against rev.6, which matches
 * the RX / TX marks on the silkscreen:
 *
 *   - RX LED on PF4 (= D17 = LED_BUILTIN_RX): lit when CDC data is RECEIVED
 *     (host -> device).
 *   - TX LED on PF5 (= D30 = LED_BUILTIN_TX): lit when CDC data is SENT
 *     (device -> host).
 *   - Each data event lights its LED and (re)arms a 100-tick one-shot; the USB
 *     Start-of-Frame (~1 ms) decrements the one-shot and turns the LED off when
 *     it expires. Continuous traffic keeps re-arming it (LED stays lit); an
 *     idle link turns the LED off ~100 ms after the last byte.
 *
 *   A sketch that drives D17/D30 as GPIO simply fights the short activity
 *   pulses; digitalWrite works normally between them. Both pins keep the
 *   Pro Micro polarity: LOW = lit.
 *
 * Unlike the real Pro Micro there IS a dedicated user LED, PF3 (= D13 =
 * LED_BUILTIN). Circuit: VCC -> LED -> 5.1 kohm -> PF3. The pin sinks the LED
 * current, so the circuit is active-LOW: a LOW level at the pin lights the
 * LED. Sketches expect the Arduino Uno polarity (HIGH = lit), which the
 * Tsurugi and the Kunai also have on D13, so initVariant() sets
 * PORTF.PIN3CTRL.INVEN - the same arrangement as on the Kunai. With INVEN = 1
 * "input and output values are inverted" for that pin (DS40002548B 18.5.16;
 * 18.3.2.3: PORTx.IN / OUT / OUTSET / OUTTGL operate inverted), which covers
 * every access path at once: digitalWrite(), digitalWriteFast(),
 * digitalRead() and direct PORTF / VPORTF register writes all see
 * HIGH = lit. 18.3.2.3 speaks of "all input and output on the respective
 * pin", so a peripheral output is inverted as well: CCL LUT3's OUT
 * (CustomLogic1) lights the LED while the LUT output is HIGH.
 *
 * LED_BUILTIN is handed to the sketch as an OUTPUT that is LOW (LED off), as
 * on the Kunai; pinMode(LED_BUILTIN, OUTPUT) in a sketch is optional, and
 * harmless. Apart from that the core leaves the LED to the sketch.
 *
 * INVEN lives in PINnCTRL, which every reset clears, and the bootloader runs
 * before this code - it drives PF3 without INVEN, as an active-LOW pin
 * (build_wazamono.sh/.bat: PORTF 3 AL). The core's clock blink codes
 * (wiring.c, _blinkCode) also work on the raw pin: they drop INVEN first
 * (WAZAMONO_BLINKCODE_LED_PREPARE in pins_arduino.h). pinMode(),
 * digitalWrite() and attachInterrupt() change only the pull-up / ISC bits of
 * PINnCTRL and keep INVEN; pinConfigure(LED_BUILTIN, PIN_INVERT_OFF) removes
 * it on request.
 *
 * This mirrors the 32U4 core's behaviour (USBCore.cpp: RXLED1/TXLED1 +
 * RxLEDPulse/TxLEDPulse = TX_RX_LED_PULSE_MS(100), decremented in the SOF ISR),
 * reimplemented for WazamonoCore's USB stack. The clean-room USB stack only
 * calls three board-agnostic weak hooks (usb_cdc_on_rx_activity /
 * usb_cdc_on_tx_activity / usb_cdc_on_led_tick); all LED/pin knowledge lives
 * here.
 */

#include <Arduino.h>

#if defined(ARDUINO_AVR_TACHI)

/* ---- Force-link marker ----------------------------------------------------
 * Arduino archives variant-folder objects into core.a, and the core's main.cpp
 * supplies a *weak* initVariant(). An archived strong symbol does NOT override
 * a weak one already provided by a linked object, so without help this entire
 * translation unit (initVariant + the activity-LED hooks below) is silently
 * dropped at link time. boards.txt passes
 *     -Wl,-u,wazamono_tachi_variant_keep
 * which forces the linker to pull this member; once pulled, the strong defs
 * here override the weak defaults. (Confirmed necessary, including under -flto.) */
extern "C" { __attribute__((used)) char wazamono_tachi_variant_keep = 0; }

/* On-board activity LEDs (Pro Micro convention), both active-LOW, both in PORTF:
 *   RX LED = PF4 (= D17 / LED_BUILTIN_RX)
 *   TX LED = PF5 (= D30 / LED_BUILTIN_TX)
 *   ON  = drive pin LOW  (OUTCLR);  OFF = drive pin HIGH (OUTSET). */
#define TACHI_LED_PORT    PORTF
#define TACHI_RXLED_bm    PIN4_bm    /* in PORTF */
#define TACHI_TXLED_bm    PIN5_bm    /* in PORTF */
#define TACHI_LED_PULSE   100        /* one-shot length in SOF ticks (~ms), = 32U4 TX_RX_LED_PULSE_MS */
#define TACHI_USERLED_bm  PIN3_bm    /* PF3 = D13 = LED_BUILTIN */

static volatile uint8_t s_rx_pulse = 0;   /* ticks remaining for RX LED one-shot */
static volatile uint8_t s_tx_pulse = 0;   /* ticks remaining for TX LED one-shot */

/* initVariant(): runs once after init(), before the USB stack starts. Park both
 * activity-LED pins OFF (driven HIGH, since active-LOW) and as outputs. Setting
 * OUTSET before DIRSET avoids a momentary lit flash when the pins become outputs.
 *
 * LED_BUILTIN (PF3) arrives here as an input: either straight from reset, or
 * released by the bootloader, which leaves OUT = 1 behind (its active-LOW
 * "off"). Invert first, then load a logical LOW, then enable the driver - the
 * pin goes from high-impedance straight to a driven HIGH level, so the LED
 * never flashes. */
void initVariant(void) {
    TACHI_LED_PORT.OUTSET = TACHI_TXLED_bm | TACHI_RXLED_bm;   /* OFF first */
    TACHI_LED_PORT.DIRSET = TACHI_TXLED_bm | TACHI_RXLED_bm;   /* then output */

    PORTF.PIN3CTRL        = PORT_INVEN_bm;                     /* LED_BUILTIN: HIGH = lit from here on */
    TACHI_LED_PORT.OUTCLR = TACHI_USERLED_bm;                  /* logical LOW = LED off */
    TACHI_LED_PORT.DIRSET = TACHI_USERLED_bm;                  /* then output */
}

extern "C" {

/* CDC OUT data received (host -> device): light RX LED, (re)arm its one-shot. */
void usb_cdc_on_rx_activity(void) {
    TACHI_LED_PORT.OUTCLR = TACHI_RXLED_bm;        /* ON (active-LOW) */
    s_rx_pulse   = TACHI_LED_PULSE;
}

/* CDC IN data sent (device -> host): light TX LED, (re)arm its one-shot. */
void usb_cdc_on_tx_activity(void) {
    TACHI_LED_PORT.OUTCLR = TACHI_TXLED_bm;        /* ON (active-LOW) */
    s_tx_pulse   = TACHI_LED_PULSE;
}

/* USB SOF (~1 ms): tick each one-shot; when it expires, turn that LED off. */
void usb_cdc_on_led_tick(void) {
    if (s_rx_pulse && !--s_rx_pulse) TACHI_LED_PORT.OUTSET = TACHI_RXLED_bm;  /* OFF */
    if (s_tx_pulse && !--s_tx_pulse) TACHI_LED_PORT.OUTSET = TACHI_TXLED_bm;  /* OFF */
}

/* Bus suspended (cable pulled or host asleep - DS40002548B 28.4.10): SOFs stop,
 * so a one-shot that is still running would never expire. Put out only an LED
 * that the activity pulse itself lit; a pin a sketch drives as GPIO is left
 * alone. Same visible result as the 32U4, whose USB_Send() fails before it
 * reaches TXLED1 once the bus is gone. */
void usb_cdc_on_bus_suspend(void) {
    if (s_tx_pulse) { s_tx_pulse = 0; TACHI_LED_PORT.OUTSET = TACHI_TXLED_bm; }  /* OFF */
    if (s_rx_pulse) { s_rx_pulse = 0; TACHI_LED_PORT.OUTSET = TACHI_RXLED_bm; }  /* OFF */
}

} /* extern "C" */

#endif /* ARDUINO_AVR_TACHI */
