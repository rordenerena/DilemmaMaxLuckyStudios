#pragma once

/* Mouse wheel keys (scroll up/down on keys) were too fast.
 * Defaults: max speed 8, interval 80 ms, time to max 40. */
#define MOUSEKEY_WHEEL_DELTA 120        /* one wheel notch in high resolution units */
#define MOUSEKEY_WHEEL_MAX_SPEED 3
#define MOUSEKEY_WHEEL_INTERVAL 30      /* ms; at most one notch per report (max 127 units) */
#define MOUSEKEY_WHEEL_TIME_TO_MAX 20

/* Share input activity between both halves (used by the RGB auto-off). */
#define SPLIT_ACTIVITY_ENABLE

/* Mod-tap hold time is read at runtime by get_tapping_term() (editable from VIA).
 * TAPPING_TERM is only the fallback. */
#define TAPPING_TERM 250
#define TAPPING_TERM_PER_KEY

/* 16 bytes of EEPROM for the settings editable from VIA (see keymap.c); 4 are reserved for future settings.
 * Changing this size moves the stored keymap, so VIA resets it on first boot. */
#define VIA_EEPROM_CUSTOM_CONFIG_SIZE 16

/* Auto mouse layer: layer 3 turns on while the trackpad is touched. */
#define POINTING_DEVICE_AUTO_MOUSE_ENABLE
#define AUTO_MOUSE_DEFAULT_LAYER 3

/* High resolution scrolling: drag scroll moves in fractions of a wheel notch. */
#define POINTING_DEVICE_HIRES_SCROLL_ENABLE
#define WHEEL_EXTENDED_REPORT
