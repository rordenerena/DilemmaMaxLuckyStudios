# AGENTS.md

Instructions for AI agents working in this repository.

## What this repository is

Custom QMK firmware and VIA configuration for a Dilemma 4x6 split keyboard (RP2040, Cirque trackpad). See [README.md](README.md) for the full description.

| Path | Content |
|---|---|
| `src/keymap.c`, `src/config.h` | Firmware source files that go into the manufacturer's QMK keyboard folder. |
| `img/dilemma_dragscroll_dpi.uf2` | Compiled firmware built from `src/`. |
| `usevia.app/Layout_design.json` | VIA definition (key positions, custom keys, **Dilemma settings** menu). |
| `usevia.app/profile keys.json` | Saved VIA layout (layers and encoders). |
| `tools/render_layout.py` | Generates the Layout section of the README. |

## Keep the layout image up to date (required)

The README has a text drawing of every layer between the markers `<!-- LAYOUT:START -->` and `<!-- LAYOUT:END -->`. It is generated, never edited by hand.

Every time the layout or the design changes, that is, when `usevia.app/profile keys.json` or `usevia.app/Layout_design.json` is created, replaced or edited:

1. Run `python3 tools/render_layout.py` from the repository root.
2. Read the diff of `README.md` and check that it matches the change.
3. If a key is drawn with a cut-off or unknown label, add its label to `KEYS` in `tools/render_layout.py` and run it again.
4. If the purpose of a layer changed, update `LAYER_TITLES` in `tools/render_layout.py` and run it again.
5. If the custom keys changed (`customKeycodes` in `Layout_design.json`), update `CUSTOM` in the script and the custom keys table in the README.
6. Commit the JSON change and the README change together.

## Keep the rest of the README accurate

- When a setting in `src/keymap.c` or `src/config.h` changes, update the README tables (settings, defaults, meaning) and the **Dilemma settings** menu in `usevia.app/Layout_design.json`. The VIA value IDs must match the field order in `keymap.c`.
- When `src/` changes, rebuild the firmware (see Build in the README) and replace `img/dilemma_dragscroll_dpi.uf2` in the same commit.
- Links between files are relative. In links, write spaces as `%20` (for example `usevia.app/profile%20keys.json`). After moving or renaming a file, check every link in `README.md` and in this file.

## Firmware notes

- Build with QMK tag `0.29.12`. Newer master renames keycodes and rejects the original `keyboard.json`.
- VIA marks its EEPROM data as valid with the build date. Flashing a build made on another day, or changing `VIA_EEPROM_CUSTOM_CONFIG_SIZE`, resets the stored keymap. Tell the user to keep their saved layout before flashing.
- Flashing the keyboard, and any change on the user's connected keyboard, needs the user's go-ahead for each action.

## Conventions

- Files, code comments and documentation are in English.
- Commits use Conventional Commits. Do not add Co-Authored-By lines or any AI attribution.
- Never commit tokens, passwords or credentials.
