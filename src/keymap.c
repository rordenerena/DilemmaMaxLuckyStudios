/* Copyright 2022 LXF-YZP(yuezp)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNKCS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licensKC/>.
 */

#include QMK_KEYBOARD_H
#include "via.h"
#include "eeprom.h"

enum layer_namKC {
    _BASE,
    _LOWER,
    _RAISE,
    _ADJUST
};
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [_BASE] =	LAYOUT(
        KC_ESC,     KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                         KC_6,    KC_7,    KC_8,    KC_9,   KC_0,  KC_MINS,
    //,-----------------------------------------------------.                    ,-----------------------------------------------------.
         KC_TAB,    KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                         KC_Y,    KC_U,    KC_I,    KC_O,   KC_P,  KC_BSPC,
    //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
        KC_LCTL,    KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                         KC_H,    KC_J,    KC_K,    KC_L, KC_SCLN, KC_QUOT,
    //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
        KC_LSFT,    KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,                         KC_N,    KC_M, KC_COMM,  KC_DOT, KC_SLSH, KC_RSFT,
    //|--------+--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------+--------|
                    KC_LGUI,     KC_LCTL,   KC_LGUI,   MO(1),  KC_SPC,    KC_ENT,   MO(2),  KC_BSPC,  KC_LALT,  KC_RGUI
                                //`----------------------------------'  `------------------------------------'
	),

    [_LOWER] =	LAYOUT(
        KC_F1,     KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,                       KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,
    //,-----------------------------------------------------.                    ,-----------------------------------------------------.
        XXXXXXX,   KC_F1,   KC_F2,   KC_F3,   KC_F4, KC_MINS,                       KC_INS, KC_HOME,   KC_UP,  KC_END, KC_PGUP, KC_BSPC,
    //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
        KC_LCTL,   KC_F5,   KC_F6,   KC_F7,   KC_F8, KC_EQL,                        KC_DEL, KC_LEFT, KC_DOWN, KC_RGHT, KC_PGDN, XXXXXXX,
    //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
        KC_LSFT,   KC_F9,  KC_F10,  KC_F11,  KC_F12, KC_PAUS,                      XXXXXXX, XXXXXXX, KC_LBRC, KC_RBRC, KC_BSLS, KC_RSFT,
    //|--------+--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------+--------|
                        _______,  _______,  KC_LGUI, _______,  KC_SPC,     KC_ENT, _______, _______, KC_LALT, _______
                                //`-----------------------------------'  `----------------------------------'
	),
	[_RAISE] =	LAYOUT(
        KC_CAPS, KC_EXLM, KC_DQUO, KC_HASH, KC_CIRC, XXXXXXX,                      KC_ASTR,    KC_7,    KC_8,    KC_9, KC_MINS, KC_BSPC,
    //,-----------------------------------------------------.                    ,-----------------------------------------------------.
        KC_CAPS, KC_EXLM, KC_DQUO, KC_HASH, KC_CIRC, XXXXXXX,                      KC_ASTR,    KC_7,    KC_8,    KC_9, KC_MINS, KC_BSPC,
    //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
        KC_LCTL, KC_LCBR, KC_RCBR, KC_LPRN, KC_RPRN, XXXXXXX,                      KC_SLSH,    KC_4,    KC_5,    KC_6, KC_PLUS, KC_QUOT,
    //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
        KC_LSFT, KC_LBRC, KC_RBRC, KC_LABK, KC_RABK,  KC_EQL,                         KC_0,    KC_1,    KC_2,    KC_3,  KC_DOT, KC_RSFT,
    //|--------+--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------+--------|
                         _______,  _______,  KC_LGUI, _______,  KC_SPC,     KC_ENT, _______,  _______, _______, _______
                                //`----------------------------------'  `------------------------------------'
	),
   [_ADJUST] =	LAYOUT(
        XXXXXXX, XXXXXXX,   KC_AT, XXXXXXX,  KC_DLR, XXXXXXX,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_BSPC,
    //,-----------------------------------------------------.                    ,-----------------------------------------------------.
        XXXXXXX, XXXXXXX,   KC_AT, XXXXXXX,  KC_DLR, XXXXXXX,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_BSPC,
    //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
        KC_LCTL, XXXXXXX, KC_AMPR, KC_PIPE, KC_BSLS, XXXXXXX,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_TILD,  KC_GRV,
    //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
        KC_LSFT, XXXXXXX, XXXXXXX, XXXXXXX, KC_PERC, XXXXXXX,                      RGB_TOG, RGB_MOD, RGB_HUI, RGB_SAI, RGB_VAI, KC_RSFT,
    //|--------+--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------+--------|
                         _______,   _______, KC_LGUI, _______,  KC_SPC,     KC_ENT, _______, _______, KC_LALT, _______
                                 //`---------------------------------'  `-----------------------------------'
	)

};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE] = { ENCODER_CCW_CW(KC_MS_WH_DOWN, KC_MS_WH_UP), ENCODER_CCW_CW(KC_AUDIO_VOL_UP, KC_AUDIO_VOL_DOWN) },
    [_LOWER] = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_RAISE] = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_ADJUST] = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) }
};
#endif

/* ------------------------------------------------------------------------
 * Pointing device custom keycodes (DPI, sniping, drag scroll).
 *
 * The values and their order MUST match "customKeycodes" in the VIA JSON
 * (dilemma_4x6_4.json): QK_KB_0 is the first entry, QK_KB_1 the second, etc.
 * The Cirque trackpad sits on the right half, but these keys are handled on
 * the half that is connected over USB, so the speed scaling and drag scroll
 * are applied to the already received report instead of the sensor driver.
 * ---------------------------------------------------------------------- */
enum pointing_keycodes {
    DPI_FWD    = QK_KB_0, // Default DPI Forward
    DPI_REV    = QK_KB_1, // Default DPI Reverse
    SNIPE_FWD  = QK_KB_2, // Sniping DPI Forward
    SNIPE_REV  = QK_KB_3, // Sniping DPI Reverse
    SNIPE_MODE = QK_KB_4, // Sniping Mode (active while held)
    SNIPE_TOG  = QK_KB_5, // Sniping Toggle
    DRAG_MODE  = QK_KB_6, // Dragscroll Mode (active while held)
    DRAG_TOG   = QK_KB_7  // Dragscroll Toggle
};

// Cursor speed levels in percent of the sensor speed (DPI+ / DPI- keys step through these).
static const uint16_t default_levels[] = {50, 60, 70, 80, 90, 100, 125, 150, 200, 250, 300};
static const uint16_t sniping_levels[] = {10, 15, 20, 25, 30, 35, 40, 50};
#define LEVEL_COUNT(list) ((uint8_t)(sizeof(list) / sizeof((list)[0])))

static uint8_t default_level = 5; // index in default_levels, set from the stored default
static uint8_t sniping_level = 5; // index in sniping_levels, set from the stored default
static bool    snipe_held    = false;
static bool    snipe_toggled = false;
static bool    drag_held     = false;
static bool    drag_toggled  = false;

/* ------------------------------------------------------------------------
 * Settings editable from VIA (custom menu), stored in EEPROM.
 *
 * VIA value IDs (channel id_custom_channel) are the field position + 1 and
 * must match the "menus" section of the VIA JSON:
 *    1 RGB auto-off enabled (0/1)
 *    2 RGB auto-off time in minutes
 *    3 Drag scroll divisor (raw trackpad counts per wheel notch, higher = slower)
 *    4 Hold time of mod-tap keys in units of 10 ms
 *    5 Default sniping speed in percent
 *    6 Drag scroll acceleration: counts per report that are not accelerated
 *    7 Drag scroll acceleration: extra gain in percent per count above that
 *    8 Drag scroll acceleration: maximum extra gain in units of 10 %
 *    9 Default cursor speed in units of 10 %
 *   10 Auto mouse layer enabled (0/1)
 *   11 Auto mouse layer time in units of 10 ms
 *   12 Circular scroll gesture enabled (0/1)
 *   13 Auto mouse layer: index of the layer that is switched on (1 to 3)
 * The structure is padded to 16 bytes (VIA_EEPROM_CUSTOM_CONFIG_SIZE) so that
 * new settings can be added later without moving the stored keymap.
 * ---------------------------------------------------------------------- */
#define CONFIG_FIELDS 13

typedef struct {
    uint8_t rgb_timeout_enable;
    uint8_t rgb_timeout_min;
    uint8_t drag_divisor;
    uint8_t tapping_term_x10;
    uint8_t sniping_percent;
    uint8_t drag_accel_free;
    uint8_t drag_accel_gain;
    uint8_t drag_accel_max_x10;
    uint8_t cursor_percent_x10;
    uint8_t auto_mouse_enable;
    uint8_t auto_mouse_time_x10;
    uint8_t circular_scroll;
    uint8_t auto_mouse_layer;
    uint8_t reserved[3];
} dilemma_config_t;

_Static_assert(sizeof(dilemma_config_t) == VIA_EEPROM_CUSTOM_CONFIG_SIZE, "update VIA_EEPROM_CUSTOM_CONFIG_SIZE in config.h");

typedef struct {
    uint8_t def, lo, hi;
} field_info_t;

// Default, minimum and maximum of every setting, in the order of the structure above.
static const field_info_t field_info[CONFIG_FIELDS] = {
    {1, 0, 1},    // rgb_timeout_enable
    {5, 1, 60},   // rgb_timeout_min
    {100, 5, 250}, // drag_divisor
    {25, 10, 50}, // tapping_term_x10
    {35, 10, 50}, // sniping_percent
    {3, 0, 20},   // drag_accel_free
    {10, 0, 50},  // drag_accel_gain
    {30, 0, 100}, // drag_accel_max_x10
    {10, 5, 30},  // cursor_percent_x10
    {1, 0, 1},    // auto_mouse_enable
    {65, 10, 150}, // auto_mouse_time_x10
    {1, 0, 1},    // circular_scroll
    {3, 1, 3},    // auto_mouse_layer
};

static dilemma_config_t cfg;

static uint8_t *cfg_bytes(void) {
    return (uint8_t *)&cfg;
}

static void load_defaults(void) {
    memset(&cfg, 0, sizeof(cfg));
    for (uint8_t i = 0; i < CONFIG_FIELDS; i++) {
        cfg_bytes()[i] = field_info[i].def;
    }
}

static void sanitize_config(void) {
    for (uint8_t i = 0; i < CONFIG_FIELDS; i++) {
        uint8_t v = cfg_bytes()[i];
        cfg_bytes()[i] = v < field_info[i].lo ? field_info[i].lo : (v > field_info[i].hi ? field_info[i].hi : v);
    }
}

static uint8_t nearest_level(const uint16_t *list, uint8_t count, uint16_t target) {
    uint8_t best = 0;
    for (uint8_t i = 1; i < count; i++) {
        int16_t d_new  = (int16_t)list[i] - (int16_t)target;
        int16_t d_best = (int16_t)list[best] - (int16_t)target;
        if ((d_new < 0 ? -d_new : d_new) < (d_best < 0 ? -d_best : d_best)) best = i;
    }
    return best;
}

// Apply the stored settings to the running features.
static void apply_config(void) {
    default_level = nearest_level(default_levels, LEVEL_COUNT(default_levels), (uint16_t)cfg.cursor_percent_x10 * 10);
    sniping_level = nearest_level(sniping_levels, LEVEL_COUNT(sniping_levels), cfg.sniping_percent);
    set_auto_mouse_layer(cfg.auto_mouse_layer);
    set_auto_mouse_enable(cfg.auto_mouse_enable);
    set_auto_mouse_timeout((uint16_t)cfg.auto_mouse_time_x10 * 10);
}

static void save_config(void) {
    via_update_custom_config(&cfg, 0, sizeof(cfg));
}

// Called by VIA before it checks the EEPROM. Load settings or write defaults.
void via_init_kb(void) {
    if (via_eeprom_is_valid()) {
        via_read_custom_config(&cfg, 0, sizeof(cfg));
        sanitize_config();
    } else {
        load_defaults();
        save_config();
    }
}

void via_custom_value_command_kb(uint8_t *data, uint8_t length) {
    uint8_t *command = &data[0];
    uint8_t *channel = &data[1];
    uint8_t *id      = &data[2];
    uint8_t *value   = &data[3];

    if (*channel != id_custom_channel || *id < 1 || *id > CONFIG_FIELDS) {
        if (*command != id_custom_save) {
            *command = id_unhandled;
            return;
        }
    }
    switch (*command) {
        case id_custom_set_value:
            cfg_bytes()[*id - 1] = value[0];
            sanitize_config();
            apply_config();
            break;
        case id_custom_get_value:
            value[0] = cfg_bytes()[*id - 1];
            break;
        case id_custom_save:
            save_config();
            break;
        default:
            *command = id_unhandled;
            break;
    }
}

// Hold time for mod-tap keys, editable from VIA.
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    return (uint16_t)cfg.tapping_term_x10 * 10;
}

// RGB auto-off after inactivity. Only the half connected over USB decides;
// the RGB suspend state is synced to the other half.
void housekeeping_task_user(void) {
    static bool off_by_timeout = false;
    if (!is_keyboard_master()) {
        return;
    }
    const bool idle = cfg.rgb_timeout_enable && last_input_activity_elapsed() > (uint32_t)cfg.rgb_timeout_min * 60000UL;
    if (idle && !off_by_timeout) {
        rgb_matrix_set_suspend_state(true);
        off_by_timeout = true;
    } else if (!idle && off_by_timeout) {
        rgb_matrix_set_suspend_state(false);
        off_by_timeout = false;
    }
}

static void step_level(uint8_t *level, uint8_t count, int8_t dir) {
    if (dir > 0 && *level < count - 1) {
        (*level)++;
    } else if (dir < 0 && *level > 0) {
        (*level)--;
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    const bool pressed = record->event.pressed;
    switch (keycode) {
        case DPI_FWD:
            if (pressed) step_level(&default_level, LEVEL_COUNT(default_levels), 1);
            return false;
        case DPI_REV:
            if (pressed) step_level(&default_level, LEVEL_COUNT(default_levels), -1);
            return false;
        case SNIPE_FWD:
            if (pressed) step_level(&sniping_level, LEVEL_COUNT(sniping_levels), 1);
            return false;
        case SNIPE_REV:
            if (pressed) step_level(&sniping_level, LEVEL_COUNT(sniping_levels), -1);
            return false;
        case SNIPE_MODE:
            snipe_held = pressed;
            return false;
        case SNIPE_TOG:
            if (pressed) snipe_toggled = !snipe_toggled;
            return false;
        case DRAG_MODE:
            drag_held = pressed;
            return false;
        case DRAG_TOG:
            if (pressed) drag_toggled = !drag_toggled;
            return false;
    }
    return true;
}

// Scale a movement delta by a percentage, keeping the remainder so slow
// speeds do not lose small movements.
static int16_t scale_delta(int16_t delta, uint16_t percent, int16_t *remainder) {
    int32_t total = (int32_t)delta * percent + *remainder;
    int16_t out   = (int16_t)(total / 100);
    *remainder    = (int16_t)(total - (int32_t)out * 100);
    return out;
}

// Convert raw trackpad movement to high resolution wheel units (120 = one wheel notch).
// One notch per cfg.drag_divisor raw counts at slow speed. Movement above
// cfg.drag_accel_free counts per report gets extra gain, up to the maximum.
static int16_t drag_scroll_units(int16_t delta, int32_t *remainder) {
    const int32_t speed = delta < 0 ? -(int32_t)delta : delta;
    int32_t       extra = speed > cfg.drag_accel_free ? (speed - cfg.drag_accel_free) * cfg.drag_accel_gain : 0;
    const int32_t max   = (int32_t)cfg.drag_accel_max_x10 * 10;
    if (extra > max) extra = max;
    const int32_t gain    = 100 + extra;
    const int32_t divisor = (int32_t)cfg.drag_divisor * 100;
    int32_t       total   = (int32_t)delta * 120 * gain + *remainder;
    int32_t       out     = total / divisor;
    *remainder            = total - out * divisor;
    return (int16_t)out;
}

report_mouse_t pointing_device_task_user(report_mouse_t mouse_report) {
    static int16_t rem_x = 0, rem_y = 0;
    static int32_t drag_rem_x = 0, drag_rem_y = 0;

    if (drag_held || drag_toggled) {
        // Turn cursor movement into smooth, accelerated scrolling.
        mouse_report.h = drag_scroll_units(mouse_report.x, &drag_rem_x);
        mouse_report.v = -drag_scroll_units(mouse_report.y, &drag_rem_y);
        mouse_report.x = 0;
        mouse_report.y = 0;
        return mouse_report;
    }
    drag_rem_x = drag_rem_y = 0;

    // Wheel movement produced by the trackpad itself (circular scroll) is in whole
    // notches. High resolution scrolling expects 1/120 of a notch per unit.
    if (cfg.circular_scroll) {
        mouse_report.h *= 120;
        mouse_report.v *= 120;
    } else {
        mouse_report.h = 0;
        mouse_report.v = 0;
    }

    const bool     sniping = snipe_held || snipe_toggled;
    const uint16_t percent = sniping ? sniping_levels[sniping_level] : default_levels[default_level];
    if (percent != 100 || rem_x || rem_y) {
        mouse_report.x = CONSTRAIN_HID(scale_delta(mouse_report.x, percent, &rem_x));
        mouse_report.y = CONSTRAIN_HID(scale_delta(mouse_report.y, percent, &rem_y));
    }
    return mouse_report;
}

/* ------------------------------------------------------------------------
 * Auto mouse layer: the layer chosen in the VIA settings (3 by default) is
 * activated while the trackpad is used.
 * ---------------------------------------------------------------------- */
void pointing_device_init_user(void) {
    apply_config(); // levels, auto mouse on/off and time from the stored settings
}

// Count the pointing keys (DPI, sniping, drag scroll) as mouse keys, so
// pressing them keeps the mouse layer active instead of closing it.
bool is_mouse_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case DPI_FWD ... DRAG_TOG:
            return true;
    }
    return false;
}
