// Copyright 2025 Rick Rezinas (@m8ryx)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

// Same layer numbers and roles as the Altair X m8ryx keymap; NOHRMOD is Whitefox-only.
#define _BASE 0
#define _QWERTY 1
#define _FN 2
#define _SYM 3
#define _MOUSE 4
#define _SCROLL 5
#define _NOHRMOD 6

// Tap for Caps Word, hold for Mouse. KC_CAPS is a placeholder: see process_record_user.
#define MOUSE_CW LT(_MOUSE, KC_CAPS)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    // Colemak-DH angle-wide: the centre column holds [ ] \, Z sits right of V.
    [_BASE] = LAYOUT_65_ansi_blocker_split_bs(
        KC_ESC,        KC_1,         KC_2,         KC_3,         KC_4,         KC_5,         KC_GRV,  KC_6,         KC_7,         KC_8,         KC_9,         KC_0,         KC_MINS, KC_QUOT, KC_EQL,  TO(_NOHRMOD),
        KC_TAB,        KC_Q,         KC_W,         KC_F,         KC_P,         KC_B,         KC_LBRC, KC_J,         KC_L,         KC_U,         KC_Y,         KC_SCLN,      KC_SLSH, KC_BSPC,          KC_DEL,
        MEH_T(KC_ESC), LGUI_T(KC_A), LALT_T(KC_R), LCTL_T(KC_S), LSFT_T(KC_T), HYPR_T(KC_G), KC_RBRC, HYPR_T(KC_M), RSFT_T(KC_N), RCTL_T(KC_E), RALT_T(KC_I), RGUI_T(KC_O), MEH_T(KC_ENT),             KC_PGUP,
        MOUSE_CW,      KC_X,         KC_C,         KC_D,         KC_V,         KC_Z,         KC_BSLS, KC_K,         KC_H,         KC_COMM,      KC_DOT,       KC_RSFT,      KC_UP,                     KC_PGDN,
        MO(_FN),       KC_LALT,      KC_LGUI,                                         LT(_SYM, KC_SPC),                                         TO(_QWERTY),  KC_RALT,                   KC_LEFT, KC_DOWN, KC_RGHT
    ),

    [_QWERTY] = LAYOUT_65_ansi_blocker_split_bs(
        KC_ESC,        KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_GRV,  KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_QUOT, KC_EQL,  TO(_NOHRMOD),
        KC_TAB,        KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_LBRC, KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_SCLN, KC_BSPC,          KC_DEL,
        MEH_T(KC_ESC), KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_RBRC, KC_H,    KC_J,    KC_K,    KC_L,    KC_SLSH, KC_ENT,                    KC_PGUP,
        KC_LSFT,       KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_BSLS, KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_RSFT, KC_UP,                     KC_PGDN,
        KC_LCTL,       KC_LGUI, KC_LALT,                            KC_SPC,                    TO(_BASE), KC_RCTL,                 KC_LEFT, KC_DOWN, KC_RGHT
    ),

    // Altair's Fn on the home row (arrows on M N E I, Home/PgDn/End on R S T, PgUp on F),
    // plus the Whitefox's own F-keys on the number row and media/nav on the arrow cluster.
    [_FN] = LAYOUT_65_ansi_blocker_split_bs(
        _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   _______, KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  _______, KC_MUTE,
        _______, _______, _______, KC_PGUP, _______, _______, _______, _______, _______, _______, KC_PSCR, KC_SCRL, KC_PAUS, _______,          _______,
        _______, _______, KC_HOME, KC_PGDN, KC_END,  _______, _______, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, _______, _______,                   KC_VOLU,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, KC_PGUP,                   KC_VOLD,
        _______, _______, _______,                            _______,                   _______, _______,                   KC_HOME, KC_PGDN, KC_END
    ),

    // Same as the Altair Sym layer. Mod-taps drop Shift on tap, so hold Shift for { ( ) } < >.
    [_SYM] = LAYOUT_65_ansi_blocker_split_bs(
        _______, _______,        _______,         _______,         _______,      _______, _______, _______, _______,      _______,         _______,        _______,         _______, _______, _______, _______,
        _______, KC_1,           KC_2,            KC_3,            KC_4,         KC_5,    _______, KC_6,    KC_7,         KC_8,            KC_9,           KC_0,            _______, _______,          _______,
        _______, LGUI_T(KC_GRV), LALT_T(KC_COMM), LCTL_T(KC_LBRC), LSFT_T(KC_9), KC_MINS, _______, KC_EQL,  RSFT_T(KC_0), RCTL_T(KC_RBRC), RALT_T(KC_DOT), RGUI_T(KC_BSLS), _______,                   _______,
        _______, KC_TILD,        _______,         _______,         _______,      KC_UNDS, QK_BOOT, KC_PLUS, _______,      _______,         _______,        KC_PIPE,         _______,                   _______,
        _______, _______,        _______,                                        _______,                                  _______,        _______,                         _______, _______, _______
    ),

    [_MOUSE] = LAYOUT_65_ansi_blocker_split_bs(
        _______, _______, _______, _______, _______, _______, _______,       _______, _______, _______, _______, _______, _______, _______, _______, _______,
        MS_ACL0, MS_ACL1, MS_ACL2, _______, _______, _______, QK_LAYER_LOCK, _______, _______, _______, _______, _______, _______, _______,          _______,
        _______, KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, _______, _______,       MS_LEFT, MS_DOWN, MS_UP,   MS_RGHT, _______, _______,                   _______,
        _______, _______, _______, _______, _______, _______, _______,       _______, _______, _______, _______, _______, _______,                   _______,
        _______, MO(_SCROLL), MS_BTN3,                        MS_BTN1,                         MS_BTN2, MS_BTN4,                   _______, _______, _______
    ),

    [_SCROLL] = LAYOUT_65_ansi_blocker_split_bs(
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          _______,
        _______, _______, _______, _______, _______, _______, _______, MS_WHLL, MS_WHLD, MS_WHLU, MS_WHLR, _______, _______,                   _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,                   _______,
        _______, _______, _______,                            _______,                   _______, _______,                   _______, _______, _______
    ),

    // Colemak-DH without home-row mods, for someone else at the keyboard.
    [_NOHRMOD] = LAYOUT_65_ansi_blocker_split_bs(
        KC_ESC,        KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_GRV,  KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_QUOT, KC_EQL,  TO(_BASE),
        KC_TAB,        KC_Q,    KC_W,    KC_F,    KC_P,    KC_B,    KC_LBRC, KC_J,    KC_L,    KC_U,    KC_Y,    KC_SCLN, KC_SLSH, KC_BSPC,          KC_DEL,
        MEH_T(KC_ESC), KC_A,    KC_R,    KC_S,    KC_T,    KC_G,    KC_RBRC, KC_M,    KC_N,    KC_E,    KC_I,    KC_O,    KC_ENT,                    KC_PGUP,
        KC_LSFT,       KC_X,    KC_C,    KC_D,    KC_V,    KC_Z,    KC_BSLS, KC_K,    KC_H,    KC_COMM, KC_DOT,  KC_RSFT, KC_UP,                     KC_PGDN,
        MO(_FN),       KC_LALT, KC_LGUI,                            KC_SPC,                    KC_RGUI, KC_RALT,                   KC_LEFT, KC_DOWN, KC_RGHT
    ),
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case MOUSE_CW:
            // LT() can only tap basic keycodes, so swap the tap for Caps Word.
            if (record->tap.count && record->event.pressed) {
                caps_word_toggle();
                return false;
            }
            break;
    }
    return true;
}
