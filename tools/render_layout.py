#!/usr/bin/env python3
"""Render the keyboard layout as text and write it into README.md.

Reads:
  usevia.app/profile keys.json   saved VIA layout (layers and encoders)
  usevia.app/Layout_design.json  VIA definition (key positions and custom keycodes)

Writes the section between <!-- LAYOUT:START --> and <!-- LAYOUT:END --> in README.md.
Run it from anywhere:  python3 tools/render_layout.py
"""
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PROFILE = ROOT / "usevia.app" / "profile keys.json"
DESIGN = ROOT / "usevia.app" / "Layout_design.json"
README = ROOT / "README.md"
START, END = "<!-- LAYOUT:START -->", "<!-- LAYOUT:END -->"

# Short names of what each layer is for. Edit when the purpose of a layer changes.
LAYER_TITLES = {
    0: "Layer 0: base",
    1: "Layer 1: F keys, numbers, arrows (hold the thumb key MO1)",
    2: "Layer 2: symbols and numbers (hold MO2)",
    3: "Layer 3: mouse (switches on while touching the trackpad, or hold the Space thumb key)",
}

KEYS = {
    "KC_NO": "·", "KC_TRNS": "▽", "KC_ESC": "Esc", "KC_TAB": "Tab", "KC_SPC": "Spc",
    "KC_ENT": "Ent", "KC_BSPC": "Bksp", "KC_DEL": "Del", "KC_CAPS": "Caps", "KC_PSCR": "PrtSc",
    "KC_LSFT": "LSft", "KC_RSFT": "RSft", "KC_LCTL": "LCtl", "KC_RCTL": "RCtl",
    "KC_LALT": "LAlt", "KC_RALT": "RAlt", "KC_LGUI": "LGui", "KC_RGUI": "RGui",
    "KC_LEFT": "Left", "KC_RGHT": "Right", "KC_UP": "Up", "KC_DOWN": "Down",
    "KC_GRV": "`", "KC_MINS": "-", "KC_EQL": "=", "KC_LBRC": "[", "KC_RBRC": "]",
    "KC_BSLS": "\\", "KC_SCLN": ";", "KC_QUOT": "'", "KC_COMM": ",", "KC_DOT": ".", "KC_SLSH": "/",
    "KC_MS_BTN1": "Btn1", "KC_MS_BTN2": "Btn2", "KC_MS_BTN3": "Btn3", "KC_MS_BTN4": "Btn4",
    "KC_MS_BTN5": "Btn5", "KC_MS_WH_UP": "WhUp", "KC_MS_WH_DOWN": "WhDn",
    "RM_TOGG": "RGBtog", "RM_NEXT": "RGBnxt", "RM_PREV": "RGBprv",
    "KC_BRIU": "Bri+", "KC_BRID": "Bri-", "KC_VOLU": "Vol+", "KC_VOLD": "Vol-", "KC_MUTE": "Mute",
}
# Short labels of the eight custom keys, in the order of customKeycodes in the VIA definition.
CUSTOM = ["DPI+", "DPI-", "Snp+", "Snp-", "SnpMO", "SnpTG", "DragSc", "DragTg"]
MODS = {"CTL": "Ctl", "SFT": "Sft", "ALT": "Alt", "GUI": "Gui"}
ENCODER_TEXT = {"Bri+": "Brightness up", "Bri-": "Brightness down", "Vol+": "Volume up",
                "Vol-": "Volume down", "WhUp": "Wheel up", "WhDn": "Wheel down"}
WIDTH = 8  # characters per key unit


def key_label(name):
    if name in KEYS:
        return KEYS[name]
    m = re.fullmatch(r"KC_([A-Z])", name)
    if m:
        return m.group(1)
    m = re.fullmatch(r"KC_(\d)", name)
    if m:
        return m.group(1)
    m = re.fullmatch(r"KC_F(\d+)", name)
    if m:
        return "F" + m.group(1)
    m = re.fullmatch(r"MO\((\d+)\)", name)
    if m:
        return "MO" + m.group(1)
    m = re.fullmatch(r"CUSTOM\((\d+)\)", name)
    if m:
        i = int(m.group(1))
        return CUSTOM[i] if i < len(CUSTOM) else "C" + m.group(1)
    m = re.fullmatch(r"LT\((\d+),\s*(\w+)\)", name)
    if m:
        return f"{key_label(m.group(2))}/L{m.group(1)}"
    m = re.fullmatch(r"MT\(([^,]+),\s*(\w+)\)", name)
    if m:
        mod = re.search(r"MOD_[LR](CTL|SFT|ALT|GUI)", m.group(1))
        return f"{key_label(m.group(2))}/{MODS[mod.group(1)] if mod else '?'}"
    m = re.fullmatch(r"S\((\w+)\)", name)
    if m:
        return "S+" + key_label(m.group(1))
    m = re.fullmatch(r"RALT\((\w+)\)", name)
    if m:
        return "AG+" + key_label(m.group(1))
    return name.replace("KC_", "")[:6]


def positions(design):
    """Return rows of (x, row, col, encoder_index or None) from the VIA key map."""
    rows = []
    for line in design["layouts"]["keymap"]:
        x, cells = 0.0, []
        for item in line:
            if isinstance(item, dict):
                x += item.get("x", 0)
            else:
                parts = item.split("\n")
                r, c = (int(v) for v in parts[0].split(","))
                enc = int(parts[-1][1:]) if len(parts) > 1 and re.fullmatch(r"e\d", parts[-1]) else None
                cells.append((x, r, c, enc))
                x += 1
        rows.append(cells)
    return rows


def render_layer(layer, rows):
    out = []
    for cells in rows:
        line = ""
        for x, r, c, enc in cells:
            label = key_label(layer[r * 6 + c])[:6].center(6)
            cell = f"({label})" if enc is not None else f"│{label}│"
            col = int(round(x * WIDTH))
            line = line.ljust(col) + cell
        out.append(line.rstrip())
    return "\n".join(out)


def encoder_lines(profile, layer_index):
    lines = []
    for e, name in enumerate(("Left encoder", "Right encoder")):
        ccw, cw = profile["encoders"][e][layer_index]
        if ccw == "KC_TRNS" and cw == "KC_TRNS":
            continue
        l, r = key_label(ccw), key_label(cw)
        lines.append(f"- {name}: turn left = {ENCODER_TEXT.get(l, l)}, turn right = {ENCODER_TEXT.get(r, r)}")
    return lines


def build():
    profile = json.loads(PROFILE.read_text())
    design = json.loads(DESIGN.read_text())
    rows = positions(design)
    out = ["## Layout", "",
           f"Generated by `tools/render_layout.py` from `usevia.app/profile keys.json` (profile \"{profile['name']}\"). "
           "Labels are QMK keycodes, so the character you get depends on the operating system keyboard layout "
           "(for example `;` is the key that types `ñ` on a Spanish layout). Do not edit this section by hand.", ""]
    for i, layer in enumerate(profile["layers"]):
        out += [f"### {LAYER_TITLES.get(i, f'Layer {i}')}", "", "```", render_layer(layer, rows), "```", ""]
        enc = encoder_lines(profile, i)
        if enc:
            out += enc + [""]
    out += ["Legend:", "",
            "- `│ A │` normal key, `( x )` encoder push button.",
            "- `·` no action (`KC_NO`), `▽` transparent (uses the key of the layer below).",
            "- `A/Ctl` hold-tap: tap for the key, hold for the modifier (Ctl, Sft, Alt, Gui). `Spc/L3` taps Space and holds layer 3.",
            "- `MO1` momentary layer. `S+1` Shift + 1. `AG+[` AltGr + `[`.",
            "- `DPI+ DPI- Snp+ Snp- SnpMO SnpTG DragSc DragTg`: custom keys (cursor speed, sniping, drag scroll), see Changes.",
            "- `RGBtog RGBnxt`: RGB on/off and next effect. `Bri` brightness, `Vol` volume, `Wh` mouse wheel, `Btn` mouse button."]
    return "\n".join(out)


def main():
    text = README.read_text()
    if START not in text or END not in text:
        sys.exit(f"README.md needs the markers {START} and {END}")
    head, rest = text.split(START, 1)
    _, tail = rest.split(END, 1)
    README.write_text(f"{head}{START}\n{build()}\n{END}{tail}")
    print("README.md layout section updated")


if __name__ == "__main__":
    main()
