/*
 * Keygen's per-key lighting effects, as plain C: every LED's colour is a function of its place on
 * the board, the settings and the time, so the two halves draw one picture when they share a clock,
 * and the right OLED's lighting menu can draw a preview of the same effect. The firmware
 * (src/light.c) drives the LEDs with it; the simulator (sim/kg_sim.c) the preview.
 *
 * Positions come from tools/gen_zmk_layout.py (kg_fx_leds.c): the left half's 33 LEDs in chain
 * order, then the right half's.
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#define KG_FX_LEDS 66
#define KG_FX_HALF 33

struct kg_fx_led {
    int16_t x, y;  /* the key's centre, hundredths of a key unit */
    uint8_t pos;   /* its key position in the keymap */
    uint8_t snake; /* its place on a path back and forth along the rows of both halves */
};

extern const struct kg_fx_led kg_fx_leds[KG_FX_LEDS];
extern const int16_t kg_fx_mid_x;  /* the line between the halves */
extern const int16_t kg_fx_hub[2]; /* the left half's middle; the right half's mirrors it */

enum kg_fx_effect {
    KG_FX_SOLID,
    KG_FX_CYCLE,
    KG_FX_SWIRL,
    KG_FX_WAVE,
    KG_FX_RISE,
    KG_FX_MIRROR,
    KG_FX_CROSS,
    KG_FX_BEAM,
    KG_FX_SWEEP,
    KG_FX_SINE,
    KG_FX_SPIRAL,
    KG_FX_WINDMILL,
    KG_FX_SNAKE,
    KG_FX_METEORS,
    KG_FX_RIPPLES,
    KG_FX_CHAOS,
    KG_FX_GLOW,
    KG_FX_SPLASH,
    KG_FX_COUNT
};

enum kg_fx_colour {
    KG_COL_SPECTRUM,
    KG_COL_RED,
    KG_COL_ORANGE,
    KG_COL_YELLOW,
    KG_COL_LIME,
    KG_COL_GREEN,
    KG_COL_TEAL,
    KG_COL_CYAN,
    KG_COL_BLUE,
    KG_COL_PURPLE,
    KG_COL_MAGENTA,
    KG_COL_PINK,
    KG_COL_WHITE,
    KG_COL_COUNT
};

#define KG_FX_SPEEDS 5   /* speed 1 (slow) to 5 */
#define KG_FX_BRT_STEP 5 /* brightness 0-100 in steps of 5 */

extern const char *const kg_fx_names[KG_FX_COUNT];
extern const char *const kg_fx_colour_names[KG_COL_COUNT];

/* the lighting as set: the same on both halves */
struct kg_fx_settings {
    bool on;
    bool battery;       /* may light on battery power */
    bool reverse;       /* the effect runs the other way */
    uint8_t effect;     /* enum kg_fx_effect */
    uint8_t colour;     /* enum kg_fx_colour */
    uint8_t speed;      /* 1-5 */
    uint8_t brightness; /* 0-100, of the brightest the LEDs are allowed */
};

/* the lighting menu's fields, in its order */
enum kg_fx_field {
    KG_FIELD_EFFECT,
    KG_FIELD_COLOUR,
    KG_FIELD_BRIGHT,
    KG_FIELD_SPEED,
    KG_FIELD_DIRECTION,
    KG_FIELD_POWER,
    KG_FIELD_BATTERY,
    KG_FIELD_COUNT
};

extern const char *const kg_fx_field_names[KG_FIELD_COUNT];

/* the defaults of a fresh build */
#define KG_FX_DEFAULTS                                                                             \
    {.on = true, .effect = KG_FX_CYCLE, .colour = KG_COL_SPECTRUM, .speed = 3, .brightness = 50}

/* one step of a field, up (+1) or down (-1): effects and colours wrap, the rest stop at their ends,
 * switches flip */
void kg_fx_adjust(struct kg_fx_settings *s, uint8_t field, int dir);
/* the settings in 32 bits (bits 0-26), for the split link and the saved settings, and back */
uint32_t kg_fx_pack(const struct kg_fx_settings *s);
struct kg_fx_settings kg_fx_unpack(uint32_t v);

/* whether an effect moves (has a speed) and has a direction to reverse */
bool kg_fx_has_speed(uint8_t effect);
bool kg_fx_has_direction(uint8_t effect);

/* key presses, for the effects that answer them: the latest few, by LED */
#define KG_FX_PRESSES 12
struct kg_fx_presses {
    struct {
        uint8_t led;
        uint32_t at; /* ms, on the shared clock */
    } p[KG_FX_PRESSES];
    uint8_t next;
};

void kg_fx_press(struct kg_fx_presses *pr, uint8_t led, uint32_t now);

/* one frame: the settings and the time (ms on the clock the halves share) */
struct kg_fx_frame {
    const struct kg_fx_settings *s;
    const struct kg_fx_presses *pr;
    uint32_t t;
    uint64_t ph;    /* the time scaled by the speed */
    uint16_t scale; /* that scale, thousandths */
};

void kg_fx_begin(struct kg_fx_frame *f, const struct kg_fx_settings *s,
                 const struct kg_fx_presses *pr, uint32_t t);

struct kg_rgb {
    uint8_t r, g, b;
};

/* LED i's colour at full brightness (scale it to the brightness and limits outside), gamma applied */
struct kg_rgb kg_fx_colour(const struct kg_fx_frame *f, int i);
/* LED i as a level 0-16 for a 1-bit preview: how lit it is, with the colour's pattern as shade */
int kg_fx_level(const struct kg_fx_frame *f, int i);
