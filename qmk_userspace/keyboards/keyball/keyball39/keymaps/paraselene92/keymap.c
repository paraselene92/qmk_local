/*
Copyright 2022 @Yowkees
Copyright 2022 MURAOKA Taro (aka KoRoN, @kaoriya)

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include QMK_KEYBOARD_H

#include "quantum.h"
#include "keymap_japanese.h"

enum custom_keycodes {
    JP_IME_TOG = SAFE_RANGE,
    JP_BSLS_ANY,
};

static os_variant_t current_os = OS_UNSURE;

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  // keymap for default
  [0] = LAYOUT_universal(
    LALT_T(KC_Q), KC_W     , KC_E     , KC_R     , KC_T     ,                            KC_Y     , KC_U     , KC_I     , KC_O     , KC_P     ,
    KC_A        , KC_S     , KC_D     , KC_F     , KC_G     ,                            KC_H     , KC_J     , LSFT_T(KC_K), KC_L  , LT(3,JP_COLN),
    LSFT_T(KC_Z), KC_X     , KC_C     , KC_V     , KC_B     ,                            KC_N     , KC_M     , KC_COMM  , KC_DOT   , KC_SLSH  ,
    KC_LCTL , JP_IME_TOG, LT(3,KC_ESC), KC_TAB, LT(1,KC_DEL), KC_SPC, MT(MOD_LGUI,KC_ENT), LT(2,KC_BSPC),_______ ,_______ , _______, KC_BTN1
  ),

  [1] = LAYOUT_universal(
    KC_F4    , JP_EXLM  , JP_DQUO  , JP_HASH  , JP_LBRC  ,                             JP_RBRC , JP_BSLS_ANY, JP_SCLN  , _______  , KC_ESC   ,
    KC_F7    , JP_DLR   , JP_PERC  , JP_AMPR  , S(JP_AT) ,                             JP_QUOT , JP_LPRN  , JP_RPRN  , JP_EQL   , JP_PIPE  ,
    KC_F10   , JP_YEN   , S(JP_CIRC),JP_CIRC  , JP_AT    ,                             JP_LABK , JP_RABK  , JP_PLUS  , JP_MINS  , JP_QUES  ,
    KC_BTN2  , _______  , _______  , _______  , _______  , _______  ,      TO(2)    , TO(0)    , _______  , _______  , _______  , JP_UNDS
  ),

  [2] = LAYOUT_universal(
    KC_TAB   , KC_7     , KC_8     , KC_9     , KC_MINS  ,                             JP_YEN  , JP_RCBR  , JP_RPRN  , KC_9     , KC_0     ,
    JP_ASTR  , KC_4     , KC_5     , KC_6     ,S(KC_SCLN),                             KC_LEFT , KC_DOWN  , KC_UP    , KC_RGHT  , JP_COLN  ,
    KC_SLSH  , KC_1     , KC_2     , KC_3     ,S(KC_MINS),                             KC_HOME , KC_PGDN  , KC_PGUP  , KC_END   , KC_BTN2  ,
    KC_ESC   , KC_0     , KC_DOT   , KC_DEL   , KC_ENT   , KC_BSPC  ,      _______  , _______  , _______  , _______  , _______  , KC_BTN3
  ),

  [3] = LAYOUT_universal(
    RGB_TOG  , AML_TO   , AML_I50  , AML_D50  , _______  ,                            RGB_M_P  , RGB_M_B  , RGB_M_R  , RGB_M_SW , RGB_M_SN ,
    RGB_MOD  , RGB_HUI  , RGB_SAI  , RGB_VAI  , SCRL_DVI ,                            RGB_M_K  , KC_BTN4  , KC_BTN5  , KC_BTN6  , RGB_M_T  ,
    RGB_RMOD , RGB_HUD  , RGB_SAD  , RGB_VAD  , SCRL_DVD ,                            CPI_D1K  , CPI_D100 , CPI_I100 , CPI_I1K  , KBC_SAVE ,
    QK_BOOT  , KBC_RST  , _______  , _______  , _______  , _______  ,      _______  , _______  , _______  , _______  , KBC_RST  , QK_BOOT
  ),
};
// clang-format on

layer_state_t layer_state_set_user(layer_state_t state) {
    // Auto enable scroll mode when the highest layer is 3
    keyball_set_scroll_mode(get_highest_layer(state) == 3);
    return state;
}

bool process_detected_host_os_kb(os_variant_t detected_os) {
    current_os = detected_os;
    return true;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case JP_IME_TOG:
            if (record->event.pressed) {
                if (current_os == OS_MACOS) {
                    // macOS: Ctrl+Space は高速入力だと取りこぼすため、
                    // かな(LNG1) / 英数(LNG2) を交互に送る。初回はかな。
                    static bool mac_kana = false;
                    mac_kana = !mac_kana;
                    tap_code(mac_kana ? KC_LNG1 : KC_LNG2);
                } else {
                    tap_code(JP_ZKHK);
                }
            }
            return false;
        case JP_BSLS_ANY:
            if (record->event.pressed) {
                if (current_os == OS_MACOS) {
                    tap_code16(LALT(KC_INT3)); // macOS JIS: Option+Yen -> backslash
                } else {
                    tap_code(JP_BSLS);
                }
            }
            return false;
    }
    return true;
}

#ifdef OLED_ENABLE

#    include "lib/oledkit/oledkit.h"

void oledkit_render_info_user(void) {
    keyball_oled_render_keyinfo();
    keyball_oled_render_ballinfo();
    keyball_oled_render_layerinfo();
}
#endif
