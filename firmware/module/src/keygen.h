/*
 * Keygen's module: what its parts tell each other.
 *
 *   link.c     the left half (the split central) to the right: the lighting, a clock both halves
 *              share, and what the right OLED can't learn by itself
 *   light.c    the per-key lighting (fx/kg_fx.c) and the &light behaviour
 *   display.c  the OLED screens (ui/)
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "kg_fx.h"

/* ms on a clock both halves share: the left half's uptime, which the right half follows */
uint32_t kg_link_now(void);

/* left half: send the right half the lighting (kg_fx_pack, the menu in bits 22-25) or the screen */
void kg_link_send_light(uint32_t light);
void kg_link_send_screen(uint8_t layer, uint8_t wpm, uint8_t mods, bool awake);

/* right half: what arrived */
void kg_light_received(uint32_t light);
void kg_screen_received(uint8_t layer, uint8_t wpm, uint8_t mods);

/* the lighting as set (on the right half, as last received), and the menu: open, and its field */
const struct kg_fx_settings *kg_light_settings(void);
bool kg_light_menu(uint8_t *field);
/* whether this half's LEDs are lit, and if not because of the battery */
bool kg_light_battery_off(void);

/* the screen draws a new frame soon */
void kg_display_refresh(void);
