/* wazamono_tsurugi_init.cpp - board-specific init for Wazamono Tsurugi
 * ---------------------------------------------------------------------------
 * Part of WazamonoCore (a product-specific fork of SpenceKonde/DxCore).
 * (C) Workshop Asahi 2026.  DxCore is (C) Spence Konde, LGPL 2.1 (see LICENSE.md).
 *
 * The current board needs no variant-level start-up code:
 *
 *   - PA0/PA1 carry the 24 MHz crystal X1 (XTALHF1/XTALHF2). The core's
 *     init_clock() starts it when the Clock menu selects the crystal (the
 *     default); with an internal-oscillator entry the pins are simply left
 *     alone (reset state: inputs, no pull-up). Nothing here may ever drive
 *     PORTA bits 0/1.
 *   - The on-board LED follows D13 in hardware; no firmware is involved.
 *   - There are no USB-CDC activity LEDs, so the weak no-op defaults of the
 *     core's CDC hooks (usb_cdc_on_rx_activity / usb_cdc_on_tx_activity /
 *     usb_cdc_on_led_tick / usb_cdc_on_bus_suspend) are left in place.
 *
 * The file is kept because boards.txt force-links it (see the marker below)
 * and it is the place for board-level overrides of the core's weak hooks.
 *
 * History
 *   Until board rev. B this file configured a CCL/EVSYS hardware mirror that
 *   reproduced D13 (PD6) on PC3 to drive the on-board LED; measurement showed
 *   PC3's driver is VDD-powered, the LED moved to a buffered D13, and PC3
 *   became a GPIO (now D4, the LUT1 PWM outlet). Rev. C removed the crystal
 *   and drove two USB-CDC activity LEDs on PA0/PA1 from here (Pro Micro
 *   convention, D30/D31). The production board puts the 24 MHz crystal back
 *   on PA0/PA1 for industrial use (clock accuracy over temperature without a
 *   USB host to tune against) and drops those two LEDs.
 */

#include <Arduino.h>

#if defined(ARDUINO_AVR_TSURUGI)

/* ---- Force-link marker ----------------------------------------------------
 * Arduino archives variant-folder objects into core.a, and the core supplies
 * *weak* defaults for its hooks. An archived strong symbol does NOT override
 * a weak one already provided by a linked object, so without help this entire
 * translation unit is silently dropped at link time. boards.txt passes
 *     -Wl,-u,wazamono_tsurugi_variant_keep
 * which forces the linker to pull this member; once pulled, any strong
 * definition placed here overrides the weak default. (Confirmed necessary,
 * including under -flto.) */
extern "C" { __attribute__((used)) char wazamono_tsurugi_variant_keep = 0; }

#endif /* ARDUINO_AVR_TSURUGI */
