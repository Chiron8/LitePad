// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        KC_A,    KC_B,
        KC_C,    KC_D,
        KC_E,    KC_F
    )
};

static bool encoder_button_pressed = false;

#ifndef CONFIG_H
#define CONFIG_H

/* USB Device descriptor parameters */
#define VENDOR_ID       0xFEED
#define PRODUCT_ID      0x6060
#define DEVICE_VER      0x0001
#define DESCRIPTION     "TMK keyboard firmware"

#endif


void keyboard_post_init_user(void) {
    gpio_set_pin_input_high(ENCODER_BUTTON_PIN);
}

void matrix_scan_user(void) {
    bool current_state = !gpio_read_pin(ENCODER_BUTTON_PIN);

    if (current_state != encoder_button_pressed) {
        encoder_button_pressed = current_state;
        if (encoder_button_pressed) {
            // do something
        } else {
            // do another thing
        }
    }
}

bool encoder_update_user(uint8_t index, bool clockwise) {
    if (index == 0) {
        if (clockwise) {
            tap_code(KC_VOLU);
        } else {
            tap_code(KC_VOLD);
        }
    }
    return true;
}

#ifdef OLED_ENABLE
bool oled_task_user(void) {
    oled_write_P(PSTR("Layer: Default\n"), false);
    if (encoder_button_pressed) {
        oled_write_P(PSTR("Toggle ON"), false);
    } else {
        oled_write_P(PSTR("Toggle OFF"), false);
    }
    return false;
}
#endif


