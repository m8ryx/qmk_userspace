#!/usr/bin/env python3
"""Draw each m8ryx keymap's layers as text diagrams in its README.

Reads keymap.c directly, so each README always describes what the firmware
builds. Rewrites the block between the layer markers in each README.

    python3 viz/layers.py           # update the READMEs
    python3 viz/layers.py --check   # exit 1 if any README is out of date (CI)
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
START, END = "<!-- layers:start -->", "<!-- layers:end -->"

U = 8  # characters per 1u of key width, border included; a 1u key is 7 wide inside

# Keys whose tap is swapped in process_record_user, so the keycode alone would mislabel them.
TAP_OVERRIDES = {"MOUSE_CW": ("CapsWd", "Mouse")}

NAMES = {
    "TAB": "Tab", "ESC": "Esc", "ENT": "Enter", "BSPC": "Bksp", "SPC": "Space", "DEL": "Del",
    "SCLN": ";", "SLSH": "/", "QUOT": "'", "COMM": ",", "DOT": ".", "GRV": "`", "LBRC": "[",
    "RBRC": "]", "MINS": "-", "EQL": "=", "BSLS": "\\", "TILD": "~", "UNDS": "_", "PLUS": "+",
    "PIPE": "|", "PGUP": "PgUp", "PGDN": "PgDn", "HOME": "Home", "END": "End", "LEFT": "←",
    "RGHT": "→", "UP": "↑", "DOWN": "↓", "LSFT": "Shift", "RSFT": "Shift", "LGUI": "Gui",
    "RGUI": "Gui", "LALT": "Alt", "RALT": "Alt", "LCTL": "Ctrl", "RCTL": "Ctrl", "CAPS": "Caps",
    "MUTE": "Mute", "VOLU": "Vol+", "VOLD": "Vol-", "PSCR": "PrtSc", "SCRL": "ScrLk",
    "PAUS": "Pause",
}
MODS = {
    "LGUI": "Gui", "RGUI": "Gui", "LALT": "Alt", "RALT": "Alt", "LCTL": "Ctrl", "RCTL": "Ctrl",
    "CTL": "Ctrl", "LSFT": "Shift", "RSFT": "Shift", "SFT": "Shift", "HYPR": "Hyper", "MEH": "Meh",
}
SPECIAL = {
    "QK_LAYER_LOCK": "LLock", "QK_BOOT": "Boot", "QK_MAKE": "Make",
    "DT_UP": "Tap+", "DT_DOWN": "Tap-", "DT_PRNT": "Tap?",
    "MS_ACL0": "Acc0", "MS_ACL1": "Acc1", "MS_ACL2": "Acc2",
    "MS_WHLU": "Wh↑", "MS_WHLD": "Wh↓", "MS_WHLL": "Wh←", "MS_WHLR": "Wh→",
    "MS_LEFT": "Ms←", "MS_RGHT": "Ms→", "MS_UP": "Ms↑", "MS_DOWN": "Ms↓",
    "MS_BTN1": "Btn1", "MS_BTN2": "Btn2", "MS_BTN3": "Btn3", "MS_BTN4": "Btn4",
}

# Physical rows as segments of key widths in units. A number between segments is a gap.
# Widths come from each board's keyboard.json in qmk_firmware, which CI does not check out.
ALTAIR_X = {
    "dir": "keyboards/ai03/altair_x/keymaps/m8ryx",
    "keys": 50,
    "rows": [[[1] * 7, 0.375, [1] * 7]] * 3 + [[3, [1] * 4, 0.375, [1] * 4]],
}
WHITEFOX = {
    "dir": "keyboards/input_club/whitefox/keymaps/m8ryx",
    "keys": 68,
    "rows": [
        [[1] * 16],
        [[1.5] + [1] * 12 + [1.5, 1]],
        [[1.75] + [1] * 11 + [2.25, 1]],
        [[2.25] + [1] * 10 + [1.75, 1, 1]],
        [[1.25, 1.25, 1.25, 6.25, 1.25, 1.25], 0.5, [1, 1, 1]],
    ],
}
BOARDS = [ALTAIR_X, WHITEFOX]


def layer_name(define):
    n = define.lstrip("_")
    return {"QWERTY": "QWERTY", "FN": "Fn", "NOHRMOD": "NoHRMod"}.get(n, n.capitalize())


def split_args(s):
    out, depth, cur = [], 0, ""
    for ch in s:
        depth += ch == "("
        depth -= ch == ")"
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def kc(code):
    name = code.removeprefix("KC_")
    return NAMES.get(name, name)


def label(code):
    if code in TAP_OVERRIDES:
        return TAP_OVERRIDES[code]
    if code == "_______":
        return ("", "")
    if code == "XXXXXXX":
        return ("✕", "")
    if m := re.fullmatch(r"LT\((?:MO\()?(\w+)\)?,\s*(\w+)\)", code):
        return (kc(m[2]), layer_name(m[1]))
    if m := re.fullmatch(r"MO\((\w+)\)", code):
        return (layer_name(m[1]), "hold")
    if m := re.fullmatch(r"TO\((\w+)\)", code):
        return (layer_name(m[1]), "switch")
    if m := re.fullmatch(r"(\w+?)_T\((\w+)\)", code):
        return (kc(m[2]), MODS.get(m[1], m[1]))
    if code in SPECIAL:
        return (SPECIAL[code], "")
    return (kc(code), "")


def parse(src, nkeys):
    src = re.sub(r"/\*.*?\*/", "", src, flags=re.S)
    src = re.sub(r"//[^\n]*", "", src)
    index = {m[1]: int(m[2]) for m in re.finditer(r"#define\s+(_\w+)\s+(\d+)", src)}
    layers = {}
    for m in re.finditer(r"\[(_\w+)\]\s*=\s*LAYOUT\w*\(", src):
        depth, i = 1, m.end()
        while depth:
            depth += {"(": 1, ")": -1}.get(src[i], 0)
            i += 1
        keys = split_args(src[m.end():i - 1])
        if len(keys) != nkeys:
            raise SystemExit(f"{m[1]}: expected {nkeys} keys, found {len(keys)}")
        layers[index[m[1]]] = (layer_name(m[1]), keys)
    return [layers[i] for i in sorted(layers)]


def box(cells, widths):
    """Draw a run of adjacent keys as one closed box; cells are (tap, hold) pairs."""
    inner = [round(w * U) - 1 for w in widths]
    return [
        "┌" + "┬".join("─" * n for n in inner) + "┐",
        "│" + "│".join(t[:n].center(n) for (t, _), n in zip(cells, inner)) + "│",
        "│" + "│".join(h[:n].center(n) for (_, h), n in zip(cells, inner)) + "│",
        "└" + "┴".join("─" * n for n in inner) + "┘",
    ]


def draw(board, keys):
    cells = iter(label(k) for k in keys)
    lines = []
    for row in board["rows"]:
        out = [""] * 4
        for part in row:
            if isinstance(part, list):
                for i, piece in enumerate(box([next(cells) for _ in part], part)):
                    out[i] += piece
            else:
                out = [o.ljust(len(o) + round(part * U)) for o in out]
        lines += out
    return "\n".join(line.rstrip() for line in lines)


def render(board, layers):
    out = [
        START,
        "<!-- Generated by viz/layers.py from keymap.c. Edit the keymap, then rerun the script. -->",
        "",
        "Top line is the tap, bottom line is the hold (a modifier or a layer). "
        "Blank keys fall through to the layer below; ✕ does nothing.",
        "",
    ]
    for i, (name, keys) in enumerate(layers):
        out += [f"### {i} · {name}", "", "```text", draw(board, keys), "```", ""]
    out.append(END)
    return "\n".join(out)


def update(board, check):
    keymap_dir = ROOT / board["dir"]
    readme_path = keymap_dir / "README.md"
    block = render(board, parse((keymap_dir / "keymap.c").read_text(), board["keys"]))
    readme = readme_path.read_text() if readme_path.exists() else ""
    if START in readme and END in readme:
        before, rest = readme.split(START, 1)
        new = before + block + rest.split(END, 1)[1]
    else:
        new = readme.rstrip() + "\n\n## Layers\n\n" + block + "\n"
    rel = readme_path.relative_to(ROOT)
    if check:
        if new != readme:
            print(f"{rel} is out of date: run python3 viz/layers.py")
            return False
        print(f"{rel} is up to date")
        return True
    readme_path.write_text(new)
    print(f"wrote {rel}")
    return True


def main():
    check = "--check" in sys.argv
    ok = all([update(board, check) for board in BOARDS])
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
