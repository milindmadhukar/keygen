#include <string.h>

#include "kg_assets.h"
#include "kg_boot.h"
#include "kg_ui.h"

#define HISTORY 64       /* WPM samples on the right half's graph, one a second */
#define FADE_MS 400      /* boot animation into the status screen */
#define MENU_FADE_MS 160 /* status screen to and from the lighting menu */
#define SLIDE_MS 180     /* the right half's layer name changing */
#define WAKE_MS 280      /* the CRT power-on after idle */

/* layer names: short for the left half's strip, long with a hint for the right half */
static const char *const layer_short[KG_LAYERS] = {"BASE", "NAV", "FN", "LED", "SYS"};
static const char *const layer_long[KG_LAYERS] = {"BASE", "NAV", "FN", "LIGHT", "SYSTEM"};
static const char *const layer_hint[KG_LAYERS] = {
    "QWERTY", "ARROWS . HOME . END", "F-KEYS . NUMPAD . MEDIA", "TURN: SET . PRESS: NEXT",
    "BLUETOOTH . LEDS . RESET"};

static struct {
    enum kg_side side;
    uint32_t seed;
    uint32_t boot_at, wake_at;
    bool booting, woken;
    uint8_t history[HISTORY];
    uint32_t history_at;
    uint8_t layer, layer_from;
    uint32_t layer_at;
    bool menu;
    uint32_t menu_at;
    struct kg_fx_presses demo; /* key presses for the menu's preview of GLOW and SPLASH */
    uint32_t demo_at;
} ui;

static kg_fb scratch;

static const char *num(char *buf, unsigned v, const char *suffix) {
    char tmp[6];
    int n = 0;
    do {
        tmp[n++] = '0' + v % 10;
        v /= 10;
    } while (v && n < 5);
    int i = 0;
    while (n) {
        buf[i++] = tmp[--n];
    }
    while (*suffix) {
        buf[i++] = *suffix++;
    }
    buf[i] = 0;
    return buf;
}

/* a battery with its fill, a bolt before it on USB power, and its percent ending at right */
static void battery(kg_fb fb, int x, int y, int right, uint8_t pct, bool charging) {
    char buf[8];
    if (charging) {
        kg_blit(fb, &kg_icon_bolt, x, y + 1, KG_SET);
    }
    kg_box(fb, x + 7, y, 14, 9, KG_SET);
    kg_fill(fb, x + 21, y + 3, 2, 3, KG_SET);
    const char *text = "--";
    if (pct != KG_BATTERY_UNKNOWN) {
        kg_fill(fb, x + 9, y + 2, 10 * (pct > 100 ? 100 : pct) / 100, 5, KG_SET);
        text = num(buf, pct, "%");
    }
    kg_text(fb, &kg_font3, text, right - kg_text_width(&kg_font3, text, 1), y + 2, 1, KG_SET);
}

static void history_update(const struct kg_state *s, uint32_t now) {
    if (now - ui.history_at > HISTORY * 1000) {
        memset(ui.history, 0, sizeof(ui.history));
        ui.history_at = now;
    }
    while (now - ui.history_at >= 1000) {
        memmove(ui.history, ui.history + 1, HISTORY - 1);
        ui.history[HISTORY - 1] = s->wpm;
        ui.history_at += 1000;
    }
}

static bool history_idle(const struct kg_state *s) {
    if (s->wpm) {
        return false;
    }
    for (int i = HISTORY - 8; i < HISTORY; i++) {
        if (ui.history[i]) {
            return false;
        }
    }
    return true;
}

/* left half: output, profiles, batteries, link and caps, layers, modifiers, WPM */
static uint32_t draw_left(kg_fb fb, const struct kg_state *s, uint32_t now) {
    char buf[8];
    uint32_t next = 0;
    bool blink = (now / 500) % 2;

    if (s->output == KG_OUT_USB) {
        kg_fill(fb, 0, 0, 21, 9, KG_SET);
        kg_text(fb, &kg_font5, "USB", 2, 1, 1, KG_CLEAR);
    } else {
        kg_blit(fb, &kg_icon_bt, 0, 0, KG_SET);
        kg_text(fb, &kg_font5, num(buf, s->profile + 1, ""), 8, 1, 1, KG_SET);
        if (s->host_connected) {
            kg_blit(fb, &kg_icon_check, 16, 1, KG_SET);
        } else if (blink) {
            kg_blit(fb, &kg_icon_cross, 17, 2, KG_SET);
        }
        if (!s->host_connected) {
            next = 500;
        }
    }

    if (s->linked) {
        kg_blit(fb, &kg_icon_link, 88, 1, KG_SET);
    } else {
        if (blink) {
            kg_blit(fb, &kg_icon_link, 88, 1, KG_SET);
        }
        next = 500;
    }
    if (s->caps) {
        kg_fill(fb, 101, 0, 27, 9, KG_SET);
        kg_text(fb, &kg_font5, "CAPS", 103, 1, 1, KG_CLEAR);
    }
    kg_dotted_hline(fb, 0, 11, KG_W);

    /* the five Bluetooth profiles: lit when active, outlined when paired, dotted when open */
    for (int i = 0; i < KG_PROFILES; i++) {
        int x = i * 15;
        bool active = s->profile == i;
        if (active) {
            kg_fill(fb, x, 14, 13, 11, KG_SET);
        } else if (s->profiles[i] == KG_PROFILE_PAIRED) {
            kg_box(fb, x, 14, 13, 11, KG_SET);
        } else {
            kg_dotted_box(fb, x, 14, 13, 11);
        }
        kg_text(fb, &kg_font5, num(buf, i + 1, ""), x + 4, 16, 1, active ? KG_CLEAR : KG_SET);
    }
    const char *what;
    if (s->output == KG_OUT_USB) {
        what = "USB . BT STANDBY";
    } else if (s->host_connected) {
        what = "CONNECTED";
    } else if (s->profiles[s->profile] == KG_PROFILE_OPEN) {
        what = "PAIRING...";
    } else {
        what = "SEARCHING...";
    }
    kg_text(fb, &kg_font3, what, 0, 29, 1, KG_SET);

    /* both batteries; the bolt for this half on USB power */
    kg_text(fb, &kg_font5, "L", 82, 15, 1, KG_SET);
    kg_text(fb, &kg_font5, "R", 82, 27, 1, KG_SET);
    battery(fb, 88, 14, KG_W, s->battery[0], s->usb_power);
    battery(fb, 88, 26, KG_W, s->linked ? s->battery[1] : KG_BATTERY_UNKNOWN, false);
    kg_dotted_hline(fb, 0, 39, KG_W);

    /* the layers, the active one lit */
    int widths[KG_LAYERS], total = 0;
    for (int i = 0; i < KG_LAYERS; i++) {
        widths[i] = kg_text_width(&kg_font5, layer_short[i], 1) + 5;
        total += widths[i];
    }
    int gap = (KG_W - total) / (KG_LAYERS - 1), x = (KG_W - total - gap * (KG_LAYERS - 1)) / 2;
    for (int i = 0; i < KG_LAYERS; i++) {
        bool active = s->layer == i;
        if (active) {
            kg_fill(fb, x, 42, widths[i], 11, KG_SET);
        }
        kg_text(fb, &kg_font5, layer_short[i], x + 3, 44, 1, active ? KG_CLEAR : KG_SET);
        x += widths[i] + gap;
    }

    /* modifiers held, lit */
    static const struct kg_bitmap *const mod_icons[4] = {&kg_icon_shift, &kg_icon_ctrl,
                                                         &kg_icon_alt, &kg_icon_super};
    static const uint8_t mod_bits[4] = {0x22, 0x11, 0x44, 0x88};
    for (int i = 0; i < 4; i++) {
        int mx = i * 16;
        bool held = s->mods & mod_bits[i];
        if (held) {
            kg_fill(fb, mx, 55, 14, 9, KG_SET);
        } else {
            kg_dotted_box(fb, mx, 55, 14, 9);
        }
        kg_blit(fb, mod_icons[i], mx + 4, 56, held ? KG_CLEAR : KG_SET);
    }
    kg_text(fb, &kg_font3, "WPM", 92, 57, 1, KG_SET);
    const char *wpm = num(buf, s->wpm, "");
    kg_text(fb, &kg_font5, wpm, KG_W - kg_text_width(&kg_font5, wpm, 1), 56, 1, KG_SET);
    return next;
}

static void append(char *buf, const char *text) {
    while (*buf) {
        buf++;
    }
    while ((*buf++ = *text++)) {
    }
}

/* the hint under the layer's name; on BASE, what the LEDs show */
static const char *layer_hint_text(const struct kg_state *s, uint8_t layer, char *buf) {
    if (layer != 0) {
        return layer_hint[layer];
    }
    buf[0] = 0;
    append(buf, "QWERTY . LEDS ");
    append(buf, !s->light.on               ? "OFF"
                : s->light_battery_off     ? "OFF ON BATTERY"
                : s->light.effect < KG_FX_COUNT ? kg_fx_names[s->light.effect]
                                                : "");
    return buf;
}

/* right half: link and battery, the layer large, the WPM graph or, idle, a starfield */
static uint32_t draw_right(kg_fb fb, const struct kg_state *s, uint32_t now) {
    uint32_t next = 0;

    if (s->layer != ui.layer) {
        ui.layer_from = ui.layer;
        ui.layer = s->layer;
        ui.layer_at = now;
    }
    uint32_t dt = now - ui.layer_at;
    if (dt < SLIDE_MS) {
        int off = 22 * (int)dt / SLIDE_MS;
        kg_text_center(fb, &kg_font5, layer_long[ui.layer_from], 64, 16 - off, 2, KG_SET);
        kg_text_center(fb, &kg_font5, layer_long[ui.layer], 64, 38 - off, 2, KG_SET);
        next = 30;
    } else {
        const char *name = layer_long[ui.layer];
        int w = kg_text_width(&kg_font5, name, 2);
        kg_text_center(fb, &kg_font5, name, 64, 16, 2, KG_SET);
        kg_hline(fb, 2, 22, 64 - w / 2 - 8, KG_SET);
        kg_hline(fb, 64 + w / 2 + 6, 22, 64 - w / 2 - 8, KG_SET);
        char hint[40];
        kg_text_center(fb, &kg_font3, layer_hint_text(s, ui.layer, hint), 64, 33, 1, KG_SET);
    }
    kg_fill(fb, 0, 0, KG_W, 12, KG_CLEAR);
    kg_fill(fb, 0, 39, KG_W, KG_H - 39, KG_CLEAR);

    if (s->linked) {
        kg_blit(fb, &kg_icon_link, 0, 1, KG_SET);
        kg_text(fb, &kg_font5, "LINKED", 12, 1, 1, KG_SET);
    } else {
        if ((now / 500) % 2) {
            kg_blit(fb, &kg_icon_link, 0, 1, KG_SET);
        }
        kg_text(fb, &kg_font5, "SEARCH", 12, 1, 1, KG_SET);
        next = 500;
    }
    if (s->caps) {
        kg_fill(fb, 53, 0, 27, 9, KG_SET);
        kg_text(fb, &kg_font5, "CAPS", 55, 1, 1, KG_CLEAR);
    }
    battery(fb, 87, 0, KG_W, s->battery[1], s->usb_power);
    kg_dotted_hline(fb, 0, 11, KG_W);
    kg_dotted_hline(fb, 0, 40, KG_W);

    if (history_idle(s)) {
        /* parallax stars drifting left */
        for (int i = 0; i < 28; i++) {
            uint32_t h = (uint32_t)i * 2654435761u;
            int speed = 1 + (h >> 8) % 3;
            int y = 43 + (h >> 12) % 20;
            int x = KG_W - 1 - (int)(((h >> 4) + now / 125 * speed) % KG_W);
            kg_hline(fb, x, y, speed == 3 ? 2 : 1, KG_SET);
        }
        if (next == 0 || next > 125) {
            next = 125;
        }
    } else {
        for (int i = 0; i < HISTORY; i++) {
            int v = ui.history[i] > 120 ? 120 : ui.history[i];
            int h = v * 20 / 120;
            if (h) {
                kg_fill(fb, i * 2, 64 - h, 1, h, KG_SET);
            }
        }
        char buf[8];
        const char *wpm = num(buf, s->wpm, "");
        int w = kg_text_width(&kg_font5, wpm, 1);
        kg_fill(fb, 0, 42, 16 + w, 9, KG_CLEAR);
        kg_text(fb, &kg_font3, "WPM", 0, 44, 1, KG_SET);
        kg_text(fb, &kg_font5, wpm, 14, 43, 1, KG_SET);
        if (next == 0 || next > 1000) {
            next = 1000;
        }
    }
    return next;
}

/* the lighting menu's preview: every key of both halves where it sits, lit as the effect lights it */
static void preview(kg_fb fb, const struct kg_state *s, uint32_t now, int top) {
    if (s->light.effect == KG_FX_GLOW || s->light.effect == KG_FX_SPLASH) {
        if (now - ui.demo_at > 450) {
            ui.demo_at = now;
            kg_fx_press(&ui.demo, (now / 450 * 2654435761u >> 8) % KG_FX_LEDS, now);
        }
    }
    struct kg_fx_frame f;
    kg_fx_begin(&f, &s->light, &ui.demo, now);
    for (int i = 0; i < KG_FX_LEDS; i++) {
        int x = 3 + (kg_fx_leds[i].x - 60) * 120 / 1890 - 2;
        int y = top + (kg_fx_leds[i].y - 40) * 22 / 500 - 2;
        int level = s->light.on ? kg_fx_level(&f, i) : 0;
        kg_dither(fb, x, y, 5, 4, level);
        if (level < 4) {
            kg_pixel(fb, x + 2, y + 2, KG_SET); /* the key's place, when it is dark */
        }
    }
}

static void bar(kg_fb fb, int x, int y, int w, int v, int max) {
    kg_box(fb, x, y, w, 9, KG_SET);
    kg_fill(fb, x + 2, y + 2, (w - 4) * v / (max ? max : 1), 5, KG_SET);
}

/* right half: the lighting menu. A live preview of the effect across both halves, then one field
 * at a time, large: turning the knob changes it, pressing it moves to the next. */
static uint32_t draw_menu(kg_fb fb, const struct kg_state *s, uint32_t now) {
    char buf[12];
    const struct kg_fx_settings *l = &s->light;
    uint8_t field = s->menu_field < KG_FIELD_COUNT ? s->menu_field : 0;

    kg_fill(fb, 0, 0, KG_W, 9, KG_SET);
    kg_text(fb, &kg_font5, "LIGHTING", 2, 1, 1, KG_CLEAR);
    num(buf, field + 1, "/");
    num(buf + strlen(buf), KG_FIELD_COUNT, "");
    kg_text(fb, &kg_font3, buf, KG_W - 2 - kg_text_width(&kg_font3, buf, 1), 2, 1, KG_CLEAR);

    preview(fb, s, now, 13);

    /* the field's name, or a blinking note when the LEDs stay off on battery */
    const char *name = kg_fx_field_names[field];
    if (s->light_battery_off && field != KG_FIELD_BATTERY && (now / 700) % 2) {
        name = "OFF ON BATTERY";
    }
    int w = kg_text_width(&kg_font3, name, 1);
    kg_text_center(fb, &kg_font3, name, 64, 39, 1, KG_SET);
    kg_dotted_hline(fb, 2, 41, 60 - w / 2);
    kg_dotted_hline(fb, 66 + w / 2, 41, 60 - w / 2);

    /* the value, between the knob's arrows */
    const char *value = NULL;
    switch (field) {
    case KG_FIELD_EFFECT:
        value = kg_fx_names[l->effect % KG_FX_COUNT];
        break;
    case KG_FIELD_COLOUR:
        value = kg_fx_colour_names[l->colour % KG_COL_COUNT];
        break;
    case KG_FIELD_BRIGHT:
        bar(fb, 14, 47, 74, l->brightness, 100);
        kg_text(fb, &kg_font5, num(buf, l->brightness, "%"), 92, 48, 1, KG_SET);
        break;
    case KG_FIELD_SPEED:
        if (!kg_fx_has_speed(l->effect)) {
            value = "STILL";
            break;
        }
        for (int i = 0; i < KG_FX_SPEEDS; i++) {
            int h = 3 + i * 2, x = 34 + i * 12;
            if (i < l->speed) {
                kg_fill(fb, x, 57 - h, 8, h, KG_SET);
            } else {
                kg_box(fb, x, 57 - h, 8, h, KG_SET);
            }
        }
        break;
    case KG_FIELD_DIRECTION:
        value = !kg_fx_has_direction(l->effect) ? "ANY" : l->reverse ? "REVERSE" : "FORWARD";
        break;
    case KG_FIELD_POWER:
        value = l->on ? "ON" : "OFF";
        break;
    case KG_FIELD_BATTERY:
        value = l->battery ? "ALLOWED" : "USB ONLY";
        break;
    }
    if (value) {
        int scale = kg_text_width(&kg_font5, value, 2) <= 104 ? 2 : 1;
        kg_text_center(fb, &kg_font5, value, 64, scale == 2 ? 45 : 49, scale, KG_SET);
    }
    kg_blit(fb, &kg_icon_left, 2, 49, KG_SET);
    kg_blit(fb, &kg_icon_right, KG_W - 5, 49, KG_SET);

    /* where the field is in the menu */
    for (int i = 0; i < KG_FIELD_COUNT; i++) {
        int x = 64 - KG_FIELD_COUNT * 4 + i * 8;
        if (i == field) {
            kg_fill(fb, x, 61, 5, 3, KG_SET);
        } else {
            kg_pixel(fb, x + 2, 62, KG_SET);
        }
    }
    return 40;
}

static uint32_t draw_status(kg_fb fb, const struct kg_state *s, uint32_t now, bool menu) {
    kg_clear(fb);
    if (ui.side == KG_SIDE_LEFT) {
        return draw_left(fb, s, now);
    }
    return menu ? draw_menu(fb, s, now) : draw_right(fb, s, now);
}

void kg_ui_init(enum kg_side side, uint32_t seed, uint32_t now) {
    memset(&ui, 0, sizeof(ui));
    ui.side = side;
    ui.seed = seed;
    ui.boot_at = now;
    ui.booting = true;
    ui.history_at = now;
}

void kg_ui_skip_boot(uint32_t now) {
    if (ui.booting && now - ui.boot_at < KG_BOOT_MS - FADE_MS) {
        ui.boot_at = now - (KG_BOOT_MS - FADE_MS);
    }
}

void kg_ui_wake(uint32_t now) {
    ui.wake_at = now;
    ui.woken = true;
}

/* the CRT power-on: a line across the middle that opens up into the picture */
static void crt(kg_fb fb, uint32_t t) {
    int half = (int)t * 40 / WAKE_MS - 6;
    if (half < 1) {
        int w = (int)t * KG_W / (WAKE_MS * 6 / 40);
        kg_clear(fb);
        kg_hline(fb, 64 - w / 2, 32, w, KG_SET);
        return;
    }
    for (int y = 0; y < KG_H; y++) {
        if (y < 32 - half || y > 31 + half) {
            kg_hline(fb, 0, y, KG_W, KG_CLEAR);
        }
    }
}

uint32_t kg_ui_render(kg_fb fb, const struct kg_state *s, uint32_t now) {
    history_update(s, now);

    if (ui.booting) {
        uint32_t t = now - ui.boot_at;
        if (t < KG_BOOT_MS) {
            kg_clear(fb);
            if (ui.side == KG_SIDE_LEFT) {
                kg_boot_left(fb, t, ui.seed);
            } else {
                kg_boot_right(fb, t, ui.seed);
            }
            if (t > KG_BOOT_MS - FADE_MS) {
                draw_status(scratch, s, now, s->menu_open);
                kg_dissolve(fb, scratch, (t - (KG_BOOT_MS - FADE_MS)) * 17 / FADE_MS);
            }
            ui.menu = s->menu_open;
            ui.layer = s->layer;
            return 40;
        }
        ui.booting = false;
        ui.layer = s->layer;
        ui.menu = s->menu_open;
    }

    if (s->menu_open != ui.menu) {
        ui.menu = s->menu_open;
        ui.menu_at = now;
    }
    uint32_t next;
    if (ui.side == KG_SIDE_RIGHT && ui.menu_at && now - ui.menu_at < MENU_FADE_MS) {
        draw_status(fb, s, now, !ui.menu);
        draw_status(scratch, s, now, ui.menu);
        kg_dissolve(fb, scratch, (now - ui.menu_at) * 17 / MENU_FADE_MS);
        next = 30;
    } else {
        next = draw_status(fb, s, now, ui.menu);
    }

    if (ui.woken) {
        uint32_t t = now - ui.wake_at;
        if (t < WAKE_MS) {
            crt(fb, t);
            next = 20;
        } else {
            ui.woken = false;
        }
    }
    return next;
}
