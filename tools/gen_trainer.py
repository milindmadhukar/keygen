#!/usr/bin/env python3
"""Build the keymap trainer, tools/trainer/keygen-trainer.html, from firmware/keygen.keymap.

The caps are blank, so the trainer drills the keys that moved from a plain keyboard: the symbols,
their Shift forms, the NAV and FN layers and the thumbs. Each target lists every way to type it on
Keygen (layer, key, layer key held, Shift); after a miss the page lights them on the layer's
picture from assets/keymap-<layer>.svg, whose keys keymap-drawer numbers keypos-0, keypos-1, ... in
the keymap's binding order. The page itself is tools/trainer/template.html; this script embeds the
pictures and the targets in it, so the output opens from disk with no server.

    python3 tools/gen_trainer.py && xdg-open tools/trainer/keygen-trainer.html
"""
import json, re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
KEYMAP = ROOT / "firmware/keygen.keymap"
ASSETS = ROOT / "assets"
TEMPLATE = ROOT / "tools/trainer/template.html"
OUT = ROOT / "tools/trainer/keygen-trainer.html"
KEYS_PER_LAYER = 68

LAYERS = {"base_layer": "Base", "nav_layer": "Nav", "fn_layer": "Fn"}
HOLDS = {"Nav": ("&mo NAV", "Nav (left 1.25u)"), "Fn": ("&mo FN", "Fn (right 1.25u)")}

# ZMK keycode: KeyboardEvent.key, label, group (when typed on Base)
KEYS = {
    "EQUAL": ("=", "=", "Symbols"), "MINUS": ("-", "-", "Symbols"), "BSLH": ("\\", "\\", "Symbols"),
    "SQT": ("'", "'", "Symbols"), "SEMI": (";", ";", "Symbols"), "COMMA": (",", ",", "Symbols"),
    "DOT": (".", ".", "Symbols"), "FSLH": ("/", "/", "Symbols"), "UNDER": ("_", "_", "Symbols"),
    "GRAVE": ("`", "`", "Symbols"), "LPAR": ("(", "(", "Symbols"), "RPAR": (")", ")", "Symbols"),
    "LBKT": ("[", "[", "Symbols"), "RBKT": ("]", "]", "Symbols"), "PLUS": ("+", "+", "Symbols"),
    "TAB": ("Tab", "Tab", "Thumbs & edges"), "ESC": ("Escape", "Esc", "Thumbs & edges"),
    "SPACE": (" ", "Space", "Thumbs & edges"), "RET": ("Enter", "Enter", "Thumbs & edges"),
    "BSPC": ("Backspace", "Bksp", "Thumbs & edges"),
    "DEL": ("Delete", "Del", "Thumbs & edges"), "INS": ("Insert", "Ins", "Thumbs & edges"),
    "HOME": ("Home", "Home", "Nav"), "END": ("End", "End", "Nav"),
    "PG_UP": ("PageUp", "PgUp", "Nav"), "PG_DN": ("PageDown", "PgDn", "Nav"),
    "LEFT": ("ArrowLeft", "←", "Nav"), "DOWN": ("ArrowDown", "↓", "Nav"),
    "UP": ("ArrowUp", "↑", "Nav"), "RIGHT": ("ArrowRight", "→", "Nav"),
    **{f"F{n}": (f"F{n}", f"F{n}", "Fn") for n in range(1, 13)},
}
# what Shift + a Base key types (US layout)
SHIFTED = {
    "N1": "!", "N2": "@", "N3": "#", "N4": "$", "N5": "%", "N6": "^", "N7": "&", "N8": "*",
    "N9": "(", "N0": ")", "EQUAL": "+", "MINUS": "_", "LBKT": "{", "RBKT": "}", "BSLH": "|",
    "SQT": '"', "SEMI": ":", "COMMA": "<", "DOT": ">", "FSLH": "?", "GRAVE": "~",
}
OFF_BY_DEFAULT = {"F11"}   # the browser's full screen; it never reaches the page


def layers():
    """Each layer's bindings, in key-position order."""
    text = re.sub(r"/\*.*?\*/", "", KEYMAP.read_text(), flags=re.S)
    text = re.sub(r"//[^\n]*", "", text)
    out = {}
    for node, name in LAYERS.items():
        m = re.search(node + r"\s*\{.*?bindings\s*=\s*<(.*?)>\s*;", text, re.S)
        if not m:
            raise SystemExit(f"{KEYMAP.name}: no {node}")
        keys = [" ".join(b.split()) for b in re.findall(r"&[^&]+", m.group(1))]
        if len(keys) != KEYS_PER_LAYER:
            raise SystemExit(f"{KEYMAP.name}: {node} has {len(keys)} keys, not {KEYS_PER_LAYER}")
        out[name] = keys
    return out


def code(binding):
    """The keycode a binding taps, or None."""
    parts = binding.split()
    if parts[0] == "&kp" and len(parts) == 2:
        return parts[1]
    if parts[0] == "&esc_ctrl":      # hold-tap: hold Ctrl, tap Esc
        return parts[2]
    return None


def label(c):
    if c in KEYS:
        return KEYS[c][1]
    if re.fullmatch(r"N\d", c):
        return c[1]
    return c


def main():
    lay = layers()
    base = lay["Base"]
    holds = {name: [base.index(b)] for name, (b, _) in HOLDS.items()}
    shifts = [i for i, b in enumerate(base) if b in ("&kp LSHFT", "&kp RSHFT")]
    base_label = [label(code(b)) if code(b) else "" for b in base]

    items = {}
    def item(key, lbl, group):
        return items.setdefault(key, {"key": key, "label": lbl, "group": group, "ways": [],
                                      "on": lbl not in OFF_BY_DEFAULT})

    for name, keys in lay.items():          # typed directly, on Base or with a layer key held
        for i, b in enumerate(keys):
            c = code(b)
            if c not in KEYS:
                continue
            key, lbl, group = KEYS[c]
            it = item(key, lbl, group if name == "Base" else name)
            hint = (f"hold {HOLDS[name][1]} + {base_label[i]}" if name != "Base"
                    else f"the {lbl} key")
            it["ways"].append({"layer": name, "keys": [i], "mods": holds.get(name, []), "hint": hint})
    for i, b in enumerate(base):            # Shift + a Base key
        c = code(b)
        if c in SHIFTED:
            ch = SHIFTED[c]
            it = item(ch, ch, "Shifted")
            it["ways"].append({"layer": "Base", "keys": [i], "mods": shifts,
                               "hint": f"Shift + {base_label[i]}"})

    svgs = {name: (ASSETS / f"keymap-{name.lower()}.svg").read_text() for name in lay}
    data = {"items": list(items.values()), "svgs": svgs}
    blob = json.dumps(data, ensure_ascii=False).replace("</", "<\\/")
    page = TEMPLATE.read_text()
    if "/*KEYGEN_DATA*/null" not in page:
        raise SystemExit(f"{TEMPLATE.name}: no /*KEYGEN_DATA*/null placeholder")
    OUT.write_text(page.replace("/*KEYGEN_DATA*/null", blob))
    print(OUT.relative_to(ROOT), f"({len(items)} targets)")


if __name__ == "__main__":
    main()
