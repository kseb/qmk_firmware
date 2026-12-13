/* Copyright 2024 @ Keychron (https://www.keychron.com)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include QMK_KEYBOARD_H
#include "keychron_common.h"
#include "print.h"
#include "deferred_exec.h"

enum custom_keycodes {
    KC_PROF1 = SAFE_RANGE, // Default
    KC_PROF2,              // Gaming
};

enum layers {
    MAC_BASE,
    MAC_FN,
    WIN_BASE,
    WIN_FN,
};

#define FN_MAC MO(MAC_FN)
#define FN_WIN MO(WIN_FN)

#define DRIVER_LED_TOTAL 82

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [MAC_BASE] = LAYOUT_iso_83(
        KC_ESC,   KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   KC_DEL,             KC_MUTE,
        KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,            KC_PGUP,
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,                      KC_PGDN,
        KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,  KC_NUHS,  KC_ENT,             KC_HOME,
        KC_LSFT,  KC_NUBS,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,            KC_RSFT,  KC_UP,
        KC_LCTL,  KC_LOPTN, KC_LCMMD,                               KC_SPC,                                 KC_RCMMD, FN_MAC,   KC_RCTL,  KC_LEFT,  KC_DOWN,  KC_RGHT),

    [MAC_FN] = LAYOUT_iso_83(
        _______,  KC_BRID,  KC_BRIU,  KC_MCTRL, KC_LNPAD, RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  _______,             _______,
        _______,  BT_HST1,  BT_HST2,  BT_HST3,  P2P4G,    _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,
        RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,  _______,  _______,                      _______,
        _______,  RGB_RMOD, RGB_VAD,  _______,  RGB_SAD,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            KC_END,
        _______,  _______,  _______,  _______,  _______,  _______,  BAT_LVL,  NK_TOGG,  _______,  _______,  _______,  _______,            _______,  _______,
        _______,  _______,  _______,                                _______,                                _______,  _______,  _______,  _______,  _______,  _______),

    [WIN_BASE] = LAYOUT_iso_83(
        KC_ESC,   KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   KC_DEL,             KC_MUTE,
        KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,            KC_PGUP,
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,                      KC_PGDN,
        KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,  KC_NUHS,  KC_ENT,             KC_HOME,
        KC_LSFT,  KC_NUBS,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,            KC_RSFT,  KC_UP,
        KC_LCTL,  KC_LGUI,  KC_LALT,                                KC_SPC,                                 KC_RALT,  FN_WIN,   KC_RCTL,  KC_LEFT,  KC_DOWN,  KC_RGHT),

    [WIN_FN] = LAYOUT_iso_83(
        _______,  KC_BRID,  KC_BRIU,  KC_TASK,  KC_FILE,  RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  _______,            RGB_TOG,
        _______,  BT_HST1,  BT_HST2,  BT_HST3,  P2P4G,    _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,
        RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,  _______,  _______,                      _______,
        _______,  RGB_RMOD, RGB_VAD,  _______,  RGB_SAD,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            KC_END,
        _______,  _______,  _______,  _______,  _______,  _______,  BAT_LVL,  NK_TOGG,  _______,  _______,  _______,  _______,            _______,  _______,
        _______,  _______,  _______,                                _______,                                _______,  _______,  _______,  _______,  _______,  _______)
};

// clang-format on
#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][2] = {
    [MAC_BASE] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [MAC_FN]   = {ENCODER_CCW_CW(RGB_VAD, RGB_VAI)},
    [WIN_BASE] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [WIN_FN]   = {ENCODER_CCW_CW(RGB_VAD, RGB_VAI)},
};
#endif // ENCODER_MAP_ENABLE

// -- oben:
static bool fn_held = false;

typedef enum { P_NONE, P_DEFAULT, P_GAMING } pending_t;
static volatile pending_t pending_profile = P_NONE;
static volatile pending_t current_profile = P_DEFAULT; // aktive Profil-Ansicht

// Down-States der drei Tasten unter Fn
static bool p_down = false, g_down = false, d_down = false;

// ---- WAKE / IDLE ----
// Wenn länger keine Taste gedrückt wurde und dann kommt ein Key: re-init ausführen
static uint32_t last_key_timer = 0;
static bool     wake_armed     = false;

// Tuning (ms)
#define WAKE_IDLE_THRESHOLD_MS  15000  // ab 15s "Idle" behandeln (kannst du auch 60s machen)
#define WAKE_REAPPLY_DELAY_1_MS  3000   // erste Reapply-Welle
#define WAKE_REAPPLY_DELAY_2_MS  4500  // zweite Reapply-Welle (Keychron ist manchmal langsam)

// ---- Helpers: Keychron-Profil senden ----
static inline void send_keychron_profile(pending_t p) {
    keyrecord_t r = (keyrecord_t){0};

    switch (p) {
        case P_GAMING:
            r.event.pressed = true;  process_record_keychron_common(0x7E11, &r);
            r.event.pressed = false; process_record_keychron_common(0x7E11, &r);
            break;
        case P_DEFAULT:
            r.event.pressed = true;  process_record_keychron_common(0x7E10, &r);
            r.event.pressed = false; process_record_keychron_common(0x7E10, &r);
            break;
        default:
            break;
    }
}

// ---- Helpers: RGB in "Manual"-Modus bringen ----
static inline void rgb_manual_mode_init(void) {
    rgb_matrix_enable_noeeprom();

    // Wichtig: Effekte global “aus” – wir zeichnen per rgb_matrix_indicators_user
    rgb_matrix_set_flags(LED_FLAG_NONE);
}

// ---- Profile + RGB “sicher anwenden” ----
static inline void apply_profile_and_rgb(pending_t p) {
    // Profil an Keychron-FW
    send_keychron_profile(p);

    // RGB wieder in unseren “Manual”-Modus
    rgb_manual_mode_init();

    // und unser State
    current_profile = p;
}

// ---- Boot: initial auf Default setzen ----
void keyboard_post_init_user(void) {
    last_key_timer = timer_read32();
    wake_armed = false;

    // Default-Profil setzen
    apply_profile_and_rgb(P_DEFAULT);
}

// ---- PROFIL AUSWAHL (nach Fn-Release) ----
static uint32_t send_profile_cb(uint32_t d, void *a) {
    pending_t p = pending_profile;
    pending_profile = P_NONE;

    if (p == P_DEFAULT || p == P_GAMING) {
        apply_profile_and_rgb(p);
    }
    return 0;
}

// ---- WAKE CALLBACKS ----
static uint32_t wake_reapply_cb(uint32_t d, void *a) {
    // nach Wake: aktuellen Profilzustand nochmal “reindrücken”
    apply_profile_and_rgb((pending_t)current_profile);

    // alles, was während Standby “hängengeblieben” sein könnte, zurücksetzen
    fn_held = false;
    p_down = g_down = d_down = false;
    pending_profile = P_NONE;

    return 0;
}

// ---- INPUT HANDLING ----
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // ---------- Wake/Idle Detection ----------
    if (record->event.pressed) {
        uint32_t now = timer_read32();
        uint32_t idle = timer_elapsed32(last_key_timer);

        // wenn wir lange idle waren und jetzt kommt ein Key -> Wake-Reinit planen
        if (idle > WAKE_IDLE_THRESHOLD_MS && !wake_armed) {
            wake_armed = true;

            // 2 Wellen, weil Keychron nach Wake oft “später” erst voll da ist
            defer_exec(WAKE_REAPPLY_DELAY_1_MS, wake_reapply_cb, NULL);
            defer_exec(WAKE_REAPPLY_DELAY_2_MS, wake_reapply_cb, NULL);
        }

        last_key_timer = now;
    }

    // Wenn wieder “normal” getippt wird, Wake-Arming wieder frei geben
    // (sonst würdest du bei jedem Key wieder reapply'n)
    if (wake_armed && record->event.pressed && timer_elapsed32(last_key_timer) < 50) {
        // kleines Fenster: direkt nach dem Wake-Key lassen wir armed noch an;
        // danach wird es automatisch wieder “normal”, weil last_key_timer aktualisiert wird.
        // -> nix tun
    }

    // ---------- Fn Tracking ----------
    if (keycode == MO(MAC_FN) || keycode == MO(WIN_FN)) {
        if (record->event.pressed) {
            fn_held = true;
        } else {
            fn_held = false;

            if (pending_profile != P_NONE) {
                defer_exec(3000, send_profile_cb, NULL);
                defer_exec(4500, send_profile_cb, NULL);
            }

            p_down = g_down = d_down = false;
        }
        // Fn nicht blockieren
    }

    // ---------- Unter Fn: P/G/D als “Shortcut-Trigger” abfangen ----------
    if (fn_held) {
        if (keycode == KC_P || keycode == KC_G || keycode == KC_D) {
            if (record->event.pressed) {
                if (keycode == KC_P) p_down = true;
                if (keycode == KC_G) g_down = true;
                if (keycode == KC_D) d_down = true;

                // Arming: Fn + P + G => Gaming, Fn + P + D => Default
                if (p_down && g_down) {
                    pending_profile = P_GAMING;
                    current_profile = P_GAMING;   // ← DAS ist die Ergänzung
                }
                else if (p_down && d_down) {
                    pending_profile = P_DEFAULT;
                    current_profile = P_DEFAULT;  // ← UND DAS
                }
            } else {
                if (keycode == KC_P) p_down = false;
                if (keycode == KC_G) g_down = false;
                if (keycode == KC_D) d_down = false;
            }
            return false; // niemals an Host senden
        }
    }

    // ---------- Keychron Common zuletzt ----------
    if (!process_record_keychron_common(keycode, record)) {
        return false;
    }

    // wake_armed zurücksetzen, sobald “der Moment” vorbei ist
    // (hier pragmatisch: nach erstem normalen Event-Flow wieder freigeben)
    if (wake_armed && record->event.pressed) {
        // nach dem ersten echten Keypress lassen wir es noch armed;
        // beim zweiten Key ist Keychron i.d.R. “da”
        static bool seen_one = false;
        if (!seen_one) {
            seen_one = true;
        } else {
            wake_armed = false;
            seen_one = false;
        }
    }

    return true;
}

// ---- DETERMINISTISCHE LED-DARSTELLUNG ----
// QMK ruft das pro Frame auf. Wir zeichnen exakt so wie wir wollen.
bool rgb_matrix_indicators_user(void) {
    if (!rgb_matrix_is_enabled()) return false;

    // Alles aus
    rgb_matrix_set_color_all(0, 0, 0);

    // Layout-Indizes (deine letzten Werte)
    const uint8_t ESC_IDX = 0;
    const uint8_t W_IDX = 45, A_IDX = 46, S_IDX = 47, D_IDX = 31;

    switch (current_profile) {
        case P_DEFAULT:
            // alles aus, nur ESC ganz leicht blau
            rgb_matrix_set_color(ESC_IDX, 0, 0, 20);
            break;

        case P_GAMING:
            // dunkles Rot überall
            for (uint8_t i = 0; i < DRIVER_LED_TOTAL; i++) {
                rgb_matrix_set_color(i, 20, 0, 0);
            }
            // WASD heller
            rgb_matrix_set_color(W_IDX, 255, 0, 0);
            rgb_matrix_set_color(A_IDX, 255, 0, 0);
            rgb_matrix_set_color(S_IDX, 255, 0, 0);
            rgb_matrix_set_color(D_IDX, 255, 0, 0);
            break;

        default:
            break;
    }

    return false;
}