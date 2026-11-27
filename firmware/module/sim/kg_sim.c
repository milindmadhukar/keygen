/*
 * Runs the OLED screens (../src/ui) on a PC, through scripted scenes, and writes each scene's
 * frames for tools/render_oled.py: per frame a little-endian uint16 of milliseconds, then the
 * 1024-byte framebuffer. A scene's still is its last frame.
 *
 *     kg_sim OUTDIR      # OUTDIR/<scene>.frames
 */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "kg_ui.h"

#define STEP 40
#define SEED 0x7f3a91c2u

static FILE *out;

static void emit(const kg_fb fb, unsigned ms) {
    uint8_t d[2] = {ms & 0xff, ms >> 8};
    fwrite(d, 1, 2, out);
    fwrite(fb, 1, KG_FB_SIZE, out);
}

/* the state in the renders: both halves on USB power, profile 1 connected, Base layer, idle */
static struct kg_state still(void) {
    struct kg_state s = {
        .output = KG_OUT_BLE,
        .profile = 0,
        .profiles = {KG_PROFILE_PAIRED, KG_PROFILE_PAIRED, KG_PROFILE_OPEN, KG_PROFILE_OPEN,
                     KG_PROFILE_OPEN},
        .host_connected = true,
        .battery = {87, 64},
        .usb_power = true,
        .linked = true,
        .light = {.on = true, .effect = KG_FX_WAVE, .colour = KG_COL_SPECTRUM, .speed = 3,
                  .brightness = 60},
    };
    return s;
}

typedef void (*script_fn)(struct kg_state *s, int t, uint32_t now);

/* plays a scene from t = 0 to length; warmup ms of it run before recording starts */
static void scene(const char *dir, const char *name, enum kg_side side, bool boot, int warmup,
                  int length, script_fn script) {
    char path[512];
    snprintf(path, sizeof(path), "%s/%s.frames", dir, name);
    out = fopen(path, "wb");
    if (!out) {
        perror(path);
        return;
    }
    uint32_t base = boot ? 0 : KG_BOOT_MS;
    kg_ui_init(side, SEED, 0);
    kg_fb fb;
    struct kg_state s = still();
    for (int t = -warmup; t < length; t += STEP) {
        uint32_t now = base + warmup + t;
        if (!boot && t == 0) {
            kg_ui_wake(now);
        }
        if (script) {
            script(&s, t, now);
        }
        kg_ui_render(fb, &s, now);
        if (t >= 0) {
            emit(fb, STEP);
        }
    }
    fclose(out);
}

#define AT(a, b) (t >= (a) && t < (b))

static void left_script(struct kg_state *s, int t, uint32_t now) {
    (void)now;
    s->wpm = t < 400 ? 0 : t < 3000 ? (t - 400) / 40 : 65;
    s->layer = AT(1200, 2000) ? 1 : AT(3200, 4000) ? 2 : AT(4400, 5200) ? 3 : 0;
    s->mods = AT(1300, 1900) ? 0x08 : AT(2300, 2900) ? 0x02 : AT(3400, 3900) ? 0x01 : 0;
    if (AT(4400, 5200) && t >= 4700) {
        s->profile = 1;
        s->host_connected = t >= 6000;
    }
    s->caps = AT(6400, 8000);
    s->output = AT(7200, 8800) ? KG_OUT_USB : KG_OUT_BLE;
    s->linked = !AT(9000, 10400);
}

static void right_script(struct kg_state *s, int t, uint32_t now) {
    (void)now;
    if (t < 0) {
        /* forty seconds of typing, so the graph has a history */
        float x = t / 1000.0f;
        s->wpm = (uint8_t)(52 + 14 * sinf(x * 0.45f) + 8 * sinf(x * 1.7f + 1) + 4 * sinf(x * 3.1f));
        return;
    }
    s->wpm = t < 6000 ? 60 + (t / 700) % 4 * 6 : t < 7000 ? 30 : 0;
    s->layer = AT(1000, 2000) ? 1 : AT(2600, 3400) ? 2 : AT(4000, 4800) ? 3 : 0;
    s->caps = AT(5200, 6400);
}

static void menu_script(struct kg_state *s, int t, uint32_t now) {
    (void)now;
    static const struct {
        int at;
        char op; /* o open, c close, n next, + up, - down, b battery, u usb */
    } steps[] = {
        {600, 'o'},   {1600, '+'},  {2800, '+'},  {4000, '+'},  {5600, 'n'},  {6200, '+'},
        {6600, '+'},  {7000, '+'},  {7800, 'n'},  {8400, '-'},  {8800, '-'},  {9200, '-'},
        {9800, 'n'},  {10400, '+'}, {11400, 'n'}, {12000, '+'}, {13000, 'n'}, {13600, '+'},
        {14400, '+'}, {15200, 'n'}, {15800, 'b'}, {16800, '+'}, {17600, 'u'}, {18400, 'c'},
    };
    if (t < 0) {
        s->light = (struct kg_fx_settings){.on = true, .effect = KG_FX_SWIRL,
                                           .colour = KG_COL_SPECTRUM, .speed = 3,
                                           .brightness = 60};
        s->menu_open = false;
        s->menu_field = KG_FIELD_EFFECT;
        return;
    }
    for (unsigned i = 0; i < sizeof(steps) / sizeof(steps[0]); i++) {
        if (steps[i].at < t || steps[i].at >= t + STEP) {
            continue;
        }
        switch (steps[i].op) {
        case 'o':
            s->menu_open = true;
            s->menu_field = KG_FIELD_EFFECT;
            break;
        case 'c':
            s->menu_open = false;
            break;
        case 'n':
            s->menu_field = (s->menu_field + 1) % KG_FIELD_COUNT;
            break;
        case 'b':
            s->usb_power = false;
            s->light_battery_off = !s->light.battery;
            break;
        case 'u':
            s->usb_power = true;
            s->light_battery_off = false;
            break;
        default:
            kg_fx_adjust(&s->light, s->menu_field, steps[i].op == '+' ? 1 : -1);
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s OUTDIR\n", argv[0]);
        return 2;
    }
    const char *dir = argv[1];
    scene(dir, "boot-left", KG_SIDE_LEFT, true, 0, KG_BOOT_MS + 800, NULL);
    scene(dir, "boot-right", KG_SIDE_RIGHT, true, 0, KG_BOOT_MS + 800, NULL);
    scene(dir, "left", KG_SIDE_LEFT, false, 0, 11000, left_script);
    scene(dir, "right", KG_SIDE_RIGHT, false, 40000, 17000, right_script);
    scene(dir, "light-menu", KG_SIDE_RIGHT, false, 9000, 19400, menu_script);
    scene(dir, "still-left", KG_SIDE_LEFT, false, 0, 1000, NULL);
    scene(dir, "still-right", KG_SIDE_RIGHT, false, 0, 1000, NULL);
    return 0;
}
