/*
 * Keygen: the left half's link to the right. ZMK sends a split peripheral its key presses' results
 * only for the behaviours that run there, so the left half (the central) invokes a behaviour of
 * Keygen's own, &kg_link, on the right half with two 32-bit words:
 *
 *   param1  the message: its type in bits 28-31
 *           LIGHT   the lighting settings and the menu (src/light.c), on a change and every 10 s
 *           SCREEN  the layer, the words per minute and the modifiers for the right OLED, and
 *                   whether a key was pressed (so the right half stays awake while the left is typed on)
 *   param2  the left half's uptime in ms: the clock the lighting effects run on, so a wave crosses
 *           from one half to the other unbroken
 */

#define DT_DRV_COMPAT keygen_behavior_link

#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <drivers/behavior.h>

#include <zmk/behavior.h>

#if IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL)
#include <zmk/split/central.h>
#elif IS_ENABLED(CONFIG_ZMK_POINTING)
#include <zephyr/input/input.h>
#endif

#include "keygen.h"

LOG_MODULE_REGISTER(keygen_link, CONFIG_ZMK_LOG_LEVEL);

#define TYPE_LIGHT 1
#define TYPE_SCREEN 2

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

#if IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL)

uint32_t kg_link_now(void) { return k_uptime_get_32(); }

static void send(uint32_t message) {
    struct zmk_behavior_binding binding = {
        .behavior_dev = DEVICE_DT_NAME(DT_DRV_INST(0)),
        .param1 = message,
        .param2 = k_uptime_get_32(),
    };
    struct zmk_behavior_binding_event event = {.timestamp = k_uptime_get()};
    for (int i = 0; i < ZMK_SPLIT_CENTRAL_PERIPHERAL_COUNT; i++) {
        zmk_split_central_invoke_behavior(i, &binding, event, true);
    }
}

void kg_link_send_light(uint32_t light) { send(TYPE_LIGHT << 28 | (light & 0x0fffffff)); }

void kg_link_send_screen(uint8_t layer, uint8_t wpm, uint8_t mods, bool awake) {
    send(TYPE_SCREEN << 28 | (uint32_t)awake << 20 | (uint32_t)mods << 12 | (uint32_t)wpm << 4 |
         (layer & 0xf));
}

#else

/* the left half's clock, as the right half sees it: the message's time less however long it took
 * to arrive. The largest offset seen is the one closest to the truth; it eases back down so the
 * two crystals' drift can't add up, and jumps when the left half has restarted. */
static int32_t offset;
static bool synced;

uint32_t kg_link_now(void) { return k_uptime_get_32() + offset; }

static void sync(uint32_t central) {
    int32_t seen = (int32_t)(central - k_uptime_get_32());
    if (!synced || seen > offset || offset - seen > 500) {
        offset = seen;
    } else {
        offset -= (offset - seen) / 16;
    }
    synced = true;
}

static void keep_awake(void) {
#if IS_ENABLED(CONFIG_ZMK_POINTING)
    /* ZMK counts any input event as activity; this one has no device, so nothing else reads it */
    input_report(NULL, INPUT_EV_MSC, INPUT_MSC_SCAN, 0, true, K_NO_WAIT);
#endif
}

#endif

static int link_pressed(struct zmk_behavior_binding *binding,
                        struct zmk_behavior_binding_event event) {
#if !IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL)
    uint32_t m = binding->param1;
    sync(binding->param2);
    switch (m >> 28) {
    case TYPE_LIGHT:
        kg_light_received(m & 0x0fffffff);
        break;
    case TYPE_SCREEN:
        kg_screen_received(m & 0xf, m >> 4 & 0xff, m >> 12 & 0xff);
        if (m >> 20 & 1) {
            keep_awake();
        }
        break;
    }
#endif
    return ZMK_BEHAVIOR_OPAQUE;
}

static int link_released(struct zmk_behavior_binding *binding,
                         struct zmk_behavior_binding_event event) {
    return ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api link_api = {
    .binding_pressed = link_pressed,
    .binding_released = link_released,
    .locality = BEHAVIOR_LOCALITY_CENTRAL,
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
    .get_parameter_metadata = zmk_behavior_get_empty_param_metadata,
#endif
};

BEHAVIOR_DT_INST_DEFINE(0, NULL, NULL, NULL, NULL, POST_KERNEL, CONFIG_KERNEL_INIT_PRIORITY_DEFAULT,
                        &link_api);

#else

uint32_t kg_link_now(void) { return k_uptime_get_32(); }
void kg_link_send_light(uint32_t light) {}
void kg_link_send_screen(uint8_t layer, uint8_t wpm, uint8_t mods, bool awake) {}

#endif

/* the other parts, when the build leaves them out */
__weak void kg_light_received(uint32_t light) {}
__weak void kg_screen_received(uint8_t layer, uint8_t wpm, uint8_t mods) {}
__weak void kg_display_refresh(void) {}
