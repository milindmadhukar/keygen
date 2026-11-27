#include <math.h>

#include "kg_fx.h"

#define PI 3.14159265f
#define TAU 6.28318531f
#define UNIT 1000000ull /* phase units a second, at speed 3 */
#define TAIL_MS 4000    /* key presses older than this are gone from every effect */

const char *const kg_fx_names[KG_FX_COUNT] = {
    "SOLID", "CYCLE", "SWIRL",    "WAVE",  "RISE",    "MIRROR",  "CROSS", "BEAM",  "SWEEP",
    "SINE",  "SPIRAL", "WINDMILL", "SNAKE", "METEORS", "RIPPLES", "CHAOS", "GLOW",  "SPLASH"};

const char *const kg_fx_colour_names[KG_COL_COUNT] = {
    "SPECTRUM", "RED",  "ORANGE", "YELLOW", "LIME",    "GREEN", "TEAL",
    "CYAN",     "BLUE", "PURPLE", "MAGENTA", "PINK",   "WHITE"};

const char *const kg_fx_field_names[KG_FIELD_COUNT] = {
    "EFFECT", "COLOUR", "BRIGHTNESS", "SPEED", "DIRECTION", "LIGHTS", "ON BATTERY"};

/* each colour's hue in degrees; white has no saturation */
static const uint16_t colour_hue[KG_COL_COUNT] = {0,   0,   22,  45,  80,  120, 160,
                                                  185, 225, 270, 300, 330, 0};

/* the time scale at speeds 1 to 5, thousandths */
static const uint16_t speed_milli[KG_FX_SPEEDS] = {400, 650, 1000, 1550, 2400};

bool kg_fx_has_speed(uint8_t effect) { return effect != KG_FX_SOLID; }

bool kg_fx_has_direction(uint8_t effect) {
    switch (effect) {
    case KG_FX_SOLID:
    case KG_FX_CROSS:
    case KG_FX_RIPPLES:
    case KG_FX_CHAOS:
    case KG_FX_GLOW:
    case KG_FX_SPLASH:
        return false;
    default:
        return true;
    }
}

static int step(int v, int d, int lo, int hi) { return v + d < lo ? lo : v + d > hi ? hi : v + d; }

void kg_fx_adjust(struct kg_fx_settings *s, uint8_t field, int dir) {
    dir = dir < 0 ? -1 : 1;
    switch (field) {
    case KG_FIELD_EFFECT:
        s->effect = (s->effect + KG_FX_COUNT + dir) % KG_FX_COUNT;
        break;
    case KG_FIELD_COLOUR:
        s->colour = (s->colour + KG_COL_COUNT + dir) % KG_COL_COUNT;
        break;
    case KG_FIELD_BRIGHT:
        s->brightness = step(s->brightness, dir * KG_FX_BRT_STEP, KG_FX_BRT_STEP, 100);
        break;
    case KG_FIELD_SPEED:
        s->speed = step(s->speed, dir, 1, KG_FX_SPEEDS);
        break;
    case KG_FIELD_DIRECTION:
        s->reverse = !s->reverse;
        break;
    case KG_FIELD_POWER:
        s->on = !s->on;
        break;
    case KG_FIELD_BATTERY:
        s->battery = !s->battery;
        break;
    }
}

uint32_t kg_fx_pack(const struct kg_fx_settings *s) {
    return (uint32_t)s->on | (uint32_t)s->battery << 1 | (uint32_t)s->reverse << 2 |
           (uint32_t)(s->effect & 0x1f) << 3 | (uint32_t)(s->colour & 0xf) << 8 |
           (uint32_t)(s->speed & 0x7) << 12 | (uint32_t)(s->brightness & 0x7f) << 15;
}

struct kg_fx_settings kg_fx_unpack(uint32_t v) {
    struct kg_fx_settings s = {
        .on = v & 1,
        .battery = v >> 1 & 1,
        .reverse = v >> 2 & 1,
        .effect = v >> 3 & 0x1f,
        .colour = v >> 8 & 0xf,
        .speed = v >> 12 & 0x7,
        .brightness = v >> 15 & 0x7f,
    };
    if (s.effect >= KG_FX_COUNT) {
        s.effect = KG_FX_SOLID;
    }
    if (s.colour >= KG_COL_COUNT) {
        s.colour = KG_COL_SPECTRUM;
    }
    s.speed = step(s.speed, 0, 1, KG_FX_SPEEDS);
    s.brightness = step(s.brightness, 0, 0, 100);
    return s;
}

void kg_fx_press(struct kg_fx_presses *pr, uint8_t led, uint32_t now) {
    pr->p[pr->next].led = led + 1; /* 0 is an empty slot */
    pr->p[pr->next].at = now;
    pr->next = (pr->next + 1) % KG_FX_PRESSES;
}

/* the board's extent, from the LED table; worked out once, and published only when complete, since
 * the LEDs and the OLED's preview may ask at the same time */
static float xmin, xmax, ymin, ymax, mid, hubx, huby;
static volatile bool known;

static void bounds(void) {
    if (known) {
        return;
    }
    float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
    for (int i = 0; i < KG_FX_LEDS; i++) {
        float x = kg_fx_leds[i].x * 0.01f, y = kg_fx_leds[i].y * 0.01f;
        x0 = fminf(x0, x);
        x1 = fmaxf(x1, x);
        y0 = fminf(y0, y);
        y1 = fmaxf(y1, y);
    }
    xmin = x0, xmax = x1, ymin = y0, ymax = y1;
    mid = kg_fx_mid_x * 0.01f;
    hubx = kg_fx_hub[0] * 0.01f;
    huby = kg_fx_hub[1] * 0.01f;
    known = true;
}

void kg_fx_begin(struct kg_fx_frame *f, const struct kg_fx_settings *s,
                 const struct kg_fx_presses *pr, uint32_t t) {
    bounds();
    uint8_t speed = s->speed < 1 ? 1 : s->speed > KG_FX_SPEEDS ? KG_FX_SPEEDS : s->speed;
    f->s = s;
    f->pr = pr;
    f->t = t;
    f->scale = speed_milli[speed - 1];
    f->ph = (uint64_t)t * f->scale;
}

static uint32_t hash(uint32_t x) {
    x ^= x >> 16;
    x *= 0x7feb352d;
    x ^= x >> 15;
    x *= 0x846ca68b;
    x ^= x >> 16;
    return x;
}

static float rnd(uint32_t x) { return (hash(x) & 0xffff) / 65536.0f; }

/* n cycles every d seconds (at speed 3): the fraction of the current one, and how many have passed.
 * Whole numbers throughout, so a phase never jumps however long the keyboard has been on. */
static float cyc(const struct kg_fx_frame *f, uint32_t n, uint32_t d) {
    uint64_t span = d * UNIT;
    return (float)((f->ph * n) % span) / (float)span;
}

static uint32_t cycles(const struct kg_fx_frame *f, uint32_t n, uint32_t d) {
    return (uint32_t)(f->ph * n / (d * UNIT));
}

/* slot j of k staggered over the cycle: its fraction, and its count in *n */
static float slot(const struct kg_fx_frame *f, uint32_t n, uint32_t d, int j, int k,
                  uint32_t *count) {
    float fr = cyc(f, n, d) + (float)j / k;
    *count = cycles(f, n, d) * k + j;
    if (fr >= 1) {
        fr -= 1;
        *count += k;
    }
    return fr;
}

static float clamp01(float v) { return v < 0 ? 0 : v > 1 ? 1 : v; }
static float sq(float v) { return v * v; }
static float wrap(float v) { return v - floorf(v); }
/* 1 at 0, falling to 0 at +-w */
static float band(float d, float w) { return clamp01(1 - fabsf(d) / w); }
/* 0 -> 1 -> 0 over a cycle */
static float tri(float v) { return 1 - fabsf(2 * v - 1); }

/* how an effect's s reads: a hue, a pattern that shades a single colour, or a drift around it */
enum kind { HUE, SHADE, DRIFT };

struct px {
    float s, v;
    enum kind kind;
};

static float dist(int a, int b) {
    float dx = (kg_fx_leds[a].x - kg_fx_leds[b].x) * 0.01f;
    float dy = (kg_fx_leds[a].y - kg_fx_leds[b].y) * 0.01f;
    return sqrtf(dx * dx + dy * dy);
}

/* seconds (at the speed) since a press */
static float age(const struct kg_fx_frame *f, uint32_t at) {
    return (float)(f->t - at) * f->scale / 1e6f;
}

static struct px eval(const struct kg_fx_frame *f, int i) {
    const struct kg_fx_settings *s = f->s;
    float dir = s->reverse && kg_fx_has_direction(s->effect) ? -1.0f : 1.0f;
    float x = kg_fx_leds[i].x * 0.01f, y = kg_fx_leds[i].y * 0.01f;
    float xn = (x - xmin) / (xmax - xmin), yn = (y - ymin) / (ymax - ymin);
    /* across one half, mirrored so both halves read outer edge -> inner */
    float lx = x < mid ? x : 2 * mid - x;
    struct px p = {.s = 0, .v = 1, .kind = HUE};

    switch (s->effect) {
    case KG_FX_SOLID: /* one colour; the spectrum laid across the board */
        p.s = xn * 0.85f;
        break;

    case KG_FX_CYCLE: /* the whole board through the spectrum */
        p.s = dir * cyc(f, 1, 12);
        p.kind = DRIFT;
        break;

    case KG_FX_SWIRL: /* the spectrum along each half's chain, turning */
        p.s = (float)(i % KG_FX_HALF) / KG_FX_HALF - dir * cyc(f, 1, 3);
        p.kind = SHADE;
        break;

    case KG_FX_WAVE: /* across the board, left to right */
        p.s = xn - dir * cyc(f, 1, 4);
        p.kind = SHADE;
        break;

    case KG_FX_RISE: /* up the board */
        p.s = yn * 0.8f + dir * cyc(f, 1, 3);
        p.kind = SHADE;
        break;

    case KG_FX_MIRROR: /* out from the middle to both edges */
        p.s = fabsf(x - mid) / (mid - xmin) - dir * cyc(f, 1, 3);
        p.kind = SHADE;
        break;

    case KG_FX_CROSS: { /* a column and a row of light crossing each half */
        float a = xmin + (mid - 1.2f - xmin) * tri(cyc(f, 1, 3));
        float b = ymin + (ymax - ymin) * tri(cyc(f, 5, 11));
        p.v = fmaxf(band(lx - a, 0.9f), band(y - b, 0.8f));
        p.s = cyc(f, 1, 12) + xn * 0.3f;
        break;
    }

    case KG_FX_BEAM: { /* a bar of light across the board, a fading trail behind */
        float xr = dir > 0 ? xn : 1 - xn;
        float behind = cyc(f, 1, 2) * 1.5f - 0.2f - xr;
        p.v = behind >= 0 ? (behind < 0.4f ? 1 - behind / 0.4f : 0) : behind > -0.05f;
        p.s = cyc(f, 1, 15) + xr * 0.15f;
        break;
    }

    case KG_FX_SWEEP: { /* row after row, top to bottom */
        float yr = dir > 0 ? yn : 1 - yn;
        float behind = cyc(f, 1, 2) * 1.6f - 0.25f - yr;
        p.v = behind >= 0 ? (behind < 0.45f ? 1 - behind / 0.45f : 0) : behind > -0.1f;
        p.s = cyc(f, 1, 12) + yr * 0.25f;
        break;
    }

    case KG_FX_SINE: { /* a sine wave travelling along the rows */
        float yc = (ymin + ymax) / 2, amp = (ymax - ymin) * 0.42f;
        float y0 = yc + amp * sinf(TAU * (x / 7 - dir * cyc(f, 1, 3)));
        p.v = band(y - y0, 1.5f);
        p.s = xn * 0.6f + cyc(f, 1, 10);
        break;
    }

    case KG_FX_SPIRAL: { /* a spiral turning about each half's middle */
        float dx = lx - hubx, dy = y - huby;
        p.s = atan2f(dy, dx) / TAU + sqrtf(dx * dx + dy * dy) * 0.12f - dir * cyc(f, 1, 4);
        p.kind = SHADE;
        break;
    }

    case KG_FX_WINDMILL: { /* three blades turning about each half's middle */
        float dx = lx - hubx, dy = y - huby, th = atan2f(dy, dx) / TAU;
        float w = 0.5f + 0.5f * cosf(TAU * 3 * (th - dir * cyc(f, 1, 6)));
        p.v = sqrtf(dx * dx + dy * dy) < 0.6f ? 1 : sq(sq(w));
        p.s = th + cyc(f, 1, 20);
        break;
    }

    case KG_FX_SNAKE: { /* a snake back and forth along the rows of both halves */
        float head = cyc(f, 1, 8) * KG_FX_LEDS, len = 10;
        float d = dir > 0 ? head - kg_fx_leds[i].snake : kg_fx_leds[i].snake - (KG_FX_LEDS - head);
        d = d - floorf(d / KG_FX_LEDS) * KG_FX_LEDS;
        p.v = d < len ? 1 - d / len : 0;
        p.s = d / len * 0.35f + cyc(f, 1, 20);
        break;
    }

    case KG_FX_METEORS: { /* meteors falling across the board, tails behind them */
        float ux = 0.447f * dir, uy = 0.894f, travel = (ymax - ymin + 4.5f) / uy;
        p.v = 0;
        for (int j = 0; j < 9; j++) {
            uint32_t n;
            float fr = slot(f, 1, 2, j, 9, &n);
            if (rnd(n * 3 + 1) < 0.25f) {
                continue; /* a gap now and then */
            }
            float hx = xmin - 3 + rnd(n) * (xmax - xmin + 4), hy = ymin - 1.5f;
            if (dir < 0) {
                hx = xmax + xmin - hx;
            }
            hx += ux * travel * fr;
            hy += uy * travel * fr;
            float rx = x - hx, ry = y - hy;
            float along = -(rx * ux + ry * uy), perp = fabsf(rx * uy - ry * ux);
            if (along > -0.35f && along < 3.2f && perp < 0.9f) {
                float v = (1 - fmaxf(along, 0) / 3.2f) * sqrtf(1 - perp / 0.9f);
                if (v > p.v) {
                    p.v = v;
                    p.s = rnd(n + 99);
                }
            }
        }
        break;
    }

    case KG_FX_RIPPLES: { /* rings spreading from keys at random */
        p.v = 0;
        for (int j = 0; j < 4; j++) {
            uint32_t n;
            float fr = slot(f, 5, 14, j, 4, &n);
            if (rnd(n * 5 + 2) < 0.2f) {
                continue;
            }
            float v = band(dist(i, hash(n) % KG_FX_LEDS) - fr * 7.5f, 1.3f) * sqrtf(1 - fr);
            if (v > p.v) {
                p.v = v;
                p.s = rnd(n + 7);
            }
        }
        break;
    }

    case KG_FX_CHAOS: { /* every key twinkling in a colour of its own */
        uint32_t rate = 3 + hash(i) % 5; /* 0.3 to 0.7 twinkles a second */
        float fr = cyc(f, rate, 10) + rnd(i + 500);
        uint32_t n = cycles(f, rate, 10) + (fr >= 1);
        fr = wrap(fr);
        float sn = sinf(PI * fr);
        p.v = sn * sn * sn;
        p.s = rnd(n * 67 + i);
        break;
    }

    case KG_FX_GLOW: /* a pressed key lights, then fades */
    case KG_FX_SPLASH: /* a ring spreads from a pressed key */
        p.v = 0;
        for (int k = 0; k < KG_FX_PRESSES; k++) {
            if (!f->pr || !f->pr->p[k].led || f->t - f->pr->p[k].at > TAIL_MS) {
                continue;
            }
            int led = f->pr->p[k].led - 1;
            float a = age(f, f->pr->p[k].at), v, d = 0;
            if (s->effect == KG_FX_GLOW) {
                v = led == i && a < 1.5f ? 1 - a / 1.5f : 0;
            } else {
                d = dist(i, led);
                v = a < 1.6f ? band(d - a * 7, 1.3f) * sqrtf(1 - a / 1.6f) : 0;
                if (led == i && a < 0.25f) {
                    v = 1;
                }
            }
            if (v > p.v) {
                p.v = v;
                p.s = rnd(f->pr->p[k].at) + d * 0.05f;
            }
        }
        break;
    }
    return p;
}

/* a pattern s as a shade of one colour: bright to nearly dark */
static float shade(float s) { return 0.08f + 0.92f * (0.5f + 0.5f * cosf(TAU * s)); }

static struct kg_rgb hsv(float h, float s, float v) {
    h = wrap(h) * 6;
    int sector = (int)h;
    float fr = h - sector, p = v * (1 - s), q = v * (1 - fr * s), t = v * (1 - (1 - fr) * s);
    float r, g, b;
    switch (sector) {
    case 0: r = v, g = t, b = p; break;
    case 1: r = q, g = v, b = p; break;
    case 2: r = p, g = v, b = t; break;
    case 3: r = p, g = q, b = v; break;
    case 4: r = t, g = p, b = v; break;
    default: r = v, g = p, b = q; break;
    }
    return (struct kg_rgb){(uint8_t)(r * 255 + 0.5f), (uint8_t)(g * 255 + 0.5f),
                           (uint8_t)(b * 255 + 0.5f)};
}

struct kg_rgb kg_fx_colour(const struct kg_fx_frame *f, int i) {
    struct px p = eval(f, i);
    uint8_t c = f->s->colour < KG_COL_COUNT ? f->s->colour : KG_COL_SPECTRUM;
    float h = p.s, sat = 1, v = clamp01(p.v);
    if (c != KG_COL_SPECTRUM) {
        h = colour_hue[c] / 360.0f;
        sat = c == KG_COL_WHITE ? 0 : 1;
        if (p.kind == SHADE) {
            v *= shade(p.s);
        } else if (p.kind == DRIFT) {
            h += 0.1f * sinf(TAU * p.s);
        }
    }
    return hsv(h, sat, v * v); /* the eye sees v squared as an even fade */
}

int kg_fx_level(const struct kg_fx_frame *f, int i) {
    struct px p = eval(f, i);
    float v = clamp01(p.v) * (p.kind == SHADE ? shade(p.s) : 1);
    return (int)(v * 16 + 0.5f);
}
