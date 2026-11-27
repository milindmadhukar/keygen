/*
 * Keygen: the per-key lighting. In place of ZMK's RGB underglow, which has four effects and no
 * notion of where its LEDs sit, this drives each half's 33 SK6812MINI-E from fx/kg_fx.c, whose
 * effects follow the keys' places on the board, at 30 frames a second.
 *
 * The left half (the split central) owns the settings: &light changes them, from a key or from the
 * lighting menu on the right OLED, and the left half sends them to the right over src/link.c with
 * its clock, so both halves draw one picture. Each half saves the settings it last had.
 *
 * When each half lights is its own decision, from its own USB power and cell:
 *   - idle or asleep: off;
 *   - on USB: as set;
 *   - on battery: off unless lighting on battery is allowed (a setting); when allowed, the
 *     brightness is capped at KEYGEN_BATTERY_LIGHTING_BRT, halved below DIM_BELOW % charge and off
 *     below OFF_BELOW %, each with 5 % of hysteresis, so the cell's sag under load can't make the
 *     lighting flap.
 * Whenever the lighting is off, so is the LED supply (ZMK's ext-power on P0.08).
 *
 * The menu: &light LT_MENU turns on the menu layer, whose knob bindings step through the menu's
 * fields (LT_NEXT) and change the one shown (LT_UP, LT_DOWN). The menu is open while that layer is,
 * and closes itself after menu-timeout-ms without input.
 */

#define DT_DRV_COMPAT keygen_behavior_lighting

#include <string.h>

#include <zephyr/device.h>
#include <zephyr/drivers/led_strip.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/settings/settings.h>

#include <drivers/behavior.h>
#include <drivers/ext_power.h>

#include <dt-bindings/keygen/lighting.h>

#include <zmk/activity.h>
#include <zmk/battery.h>
#include <zmk/behavior.h>
#include <zmk/event_manager.h>
#include <zmk/events/activity_state_changed.h>
#include <zmk/events/battery_state_changed.h>
#include <zmk/events/position_state_changed.h>
#include <zmk/events/usb_conn_state_changed.h>
#include <zmk/usb.h>

#if IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL)
#include <zmk/events/layer_state_changed.h>
#include <zmk/keymap.h>
#endif

#include "keygen.h"

LOG_MODULE_REGISTER(keygen_light, CONFIG_ZMK_LOG_LEVEL);

#define CENTRAL IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL)
#define TEST IS_ENABLED(CONFIG_KEYGEN_LIGHTING_TEST)
#define STRIP DT_CHOSEN(zmk_underglow)
#define CHAIN DT_PROP(STRIP, chain_length)
#define FIRST (CENTRAL ? 0 : KG_FX_HALF) /* this half's LEDs in kg_fx_leds */
#define FRAME_MS 33
#define RESYNC_MS 10000
#define SAVE_S 5
#define HYSTERESIS 5
#define BRT_CAP CONFIG_KEYGEN_BATTERY_LIGHTING_BRT
#define DIM_BELOW CONFIG_KEYGEN_BATTERY_LIGHTING_DIM_BELOW
#define OFF_BELOW CONFIG_KEYGEN_BATTERY_LIGHTING_OFF_BELOW

BUILD_ASSERT(CHAIN == KG_FX_HALF, "the LED table in fx/kg_fx_leds.c is for 33 LEDs a half");

#define MENU DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)
#if MENU
#define MENU_LAYER DT_INST_PROP(0, menu_layer)
#define MENU_TIMEOUT_MS DT_INST_PROP(0, menu_timeout_ms)
#endif

static const struct device *const strip = DEVICE_DT_GET(STRIP);
#if DT_HAS_COMPAT_STATUS_OKAY(zmk_ext_power_generic)
static const struct device *const ext_power = DEVICE_DT_GET(DT_INST(0, zmk_ext_power_generic));
#else
static const struct device *const ext_power = NULL;
#endif

static struct kg_fx_settings set = KG_FX_DEFAULTS;
static bool loaded;              /* the saved settings are read (or there are none) */
static bool menu_open;
static uint8_t menu_field;
static struct kg_fx_presses presses;

static bool have_soc, low, dim;  /* a battery reading has come; latched charge thresholds */
static bool lit;                 /* the LEDs are being driven */
static float level;              /* the brightness now, 0-1 of full PWM */
static struct led_rgb px[CHAIN];

K_THREAD_STACK_DEFINE(light_stack, 2048);
static struct k_work_q light_q;

static void frame(struct k_work *work);
static K_WORK_DEFINE(frame_work, frame);
static void enforce(struct k_work *work);
static K_WORK_DELAYABLE_DEFINE(enforce_work, enforce);
static void save(struct k_work *work);
static K_WORK_DELAYABLE_DEFINE(save_work, save);

static void tick(struct k_timer *timer) { k_work_submit_to_queue(&light_q, &frame_work); }
static K_TIMER_DEFINE(frame_timer, tick, NULL);

static void schedule(int ms) { k_work_reschedule_for_queue(&light_q, &enforce_work, K_MSEC(ms)); }

const struct kg_fx_settings *kg_light_settings(void) { return &set; }

bool kg_light_menu(uint8_t *field) {
    *field = menu_field;
    return menu_open;
}

bool kg_light_battery_off(void) { return !TEST && !zmk_usb_is_powered() && (!set.battery || low); }

static void save(struct k_work *work) {
    uint32_t v = kg_fx_pack(&set);
    settings_save_one("kg/light/set", &v, sizeof(v));
}

static void frame(struct k_work *work) {
    if (!lit || !device_is_ready(strip)) {
        return;
    }
    struct kg_fx_frame f;
    kg_fx_begin(&f, &set, &presses, kg_link_now());
    for (int i = 0; i < CHAIN; i++) {
        struct kg_rgb c = kg_fx_colour(&f, FIRST + i);
        px[i].r = (uint8_t)(c.r * level + 0.5f);
        px[i].g = (uint8_t)(c.g * level + 0.5f);
        px[i].b = (uint8_t)(c.b * level + 0.5f);
    }
    led_strip_update_rgb(strip, px, CHAIN);
}

static void supply(bool on) {
    if (!ext_power || !device_is_ready(ext_power)) {
        return;
    }
    if (on && ext_power_get(ext_power) <= 0) {
        ext_power_enable(ext_power);
    } else if (!on && ext_power_get(ext_power) > 0) {
        ext_power_disable(ext_power);
    }
}

static void enforce(struct k_work *work) {
    if (!loaded && k_uptime_get() < 5000) {
        return; /* the saved settings come first; the init's fallback runs at 6 s */
    }
    bool usb = zmk_usb_is_powered();
    /* the bring-up build stays lit when idle: it runs before any key can be pressed to wake it */
    bool active = TEST || zmk_activity_get_state() == ZMK_ACTIVITY_ACTIVE;
    int brt = set.brightness;
    bool powered = usb || TEST;
    if (!powered) {
        if (!have_soc && set.battery) {
            return; /* wait for the first battery reading before deciding */
        }
        uint8_t soc = zmk_battery_state_of_charge();
        low = soc < OFF_BELOW || (low && soc < OFF_BELOW + HYSTERESIS);
        dim = soc < DIM_BELOW || (dim && soc < DIM_BELOW + HYSTERESIS);
        powered = set.battery && !low;
        int cap = dim ? BRT_CAP / 2 : BRT_CAP;
        brt = MIN(brt, cap);
    } else {
        low = dim = false;
    }

    bool on = set.on && active && powered;
    level = brt * CONFIG_KEYGEN_LIGHTING_BRT_MAX / 10000.0f;
    if (on && !lit) {
        supply(true);
        lit = true;
        k_timer_start(&frame_timer, K_NO_WAIT, K_MSEC(FRAME_MS));
    } else if (!on && lit) {
        lit = false;
        k_timer_stop(&frame_timer);
        memset(px, 0, sizeof(px));
        if (device_is_ready(strip)) {
            led_strip_update_rgb(strip, px, CHAIN);
        }
    }
    if (!on) {
        supply(false); /* dark SK6812s still draw about 1 mA each */
    }
    kg_display_refresh();
}

static uint32_t light_message(void) {
    return kg_fx_pack(&set) | (uint32_t)menu_open << 22 | (uint32_t)(menu_field & 7) << 23;
}

/* left half: the settings, to the right half now and every 10 s, in case a message was lost */
static void resync(struct k_work *work);
static K_WORK_DELAYABLE_DEFINE(resync_work, resync);

static void resync(struct k_work *work) {
    if (CENTRAL) {
        kg_link_send_light(light_message());
        k_work_reschedule_for_queue(&light_q, &resync_work, K_MSEC(RESYNC_MS));
    }
}

static void changed(const struct kg_fx_settings *s) {
    bool differ = kg_fx_pack(s) != kg_fx_pack(&set);
    set = *s;
    if (differ && !TEST) {
        k_work_reschedule_for_queue(&light_q, &save_work, K_SECONDS(SAVE_S));
    }
    schedule(0);
    if (CENTRAL) {
        k_work_reschedule_for_queue(&light_q, &resync_work, K_NO_WAIT);
    }
}

void kg_light_received(uint32_t m) {
    struct kg_fx_settings s = kg_fx_unpack(m & 0x3fffff);
    menu_open = m >> 22 & 1;
    menu_field = (m >> 23 & 7) % KG_FIELD_COUNT;
    if (TEST) {
        return;
    }
    if (kg_fx_pack(&s) != kg_fx_pack(&set)) {
        changed(&s);
    }
    kg_display_refresh();
}

/* key presses, for the effects that answer them: this half's own keys only, so both halves behave
 * alike (the right half never hears of the left's) */
static int8_t led_at[256];

static void map_keys(void) {
    memset(led_at, -1, sizeof(led_at));
    for (int i = 0; i < KG_FX_HALF; i++) {
        led_at[kg_fx_leds[FIRST + i].pos] = FIRST + i;
    }
}

#if CENTRAL && MENU
static void menu_close(struct k_work *work) { zmk_keymap_layer_deactivate(MENU_LAYER, true); }
static K_WORK_DELAYABLE_DEFINE(menu_close_work, menu_close);

static void menu_touch(void) { k_work_reschedule(&menu_close_work, K_MSEC(MENU_TIMEOUT_MS)); }
#endif

static int light_listener(const zmk_event_t *eh) {
    if (as_zmk_battery_state_changed(eh)) {
        have_soc = true;
    }
    const struct zmk_position_state_changed *pos = as_zmk_position_state_changed(eh);
    if (pos) {
        if (pos->state && pos->position < 256 && led_at[pos->position] >= 0) {
            kg_fx_press(&presses, led_at[pos->position], kg_link_now());
        }
        return ZMK_EV_EVENT_BUBBLE;
    }
#if CENTRAL && MENU
    const struct zmk_layer_state_changed *layer = as_zmk_layer_state_changed(eh);
    if (layer) {
        bool open = zmk_keymap_layer_active(MENU_LAYER);
        if (open != menu_open) {
            menu_open = open;
            menu_field = KG_FIELD_EFFECT;
            if (open) {
                menu_touch();
            } else {
                k_work_cancel_delayable(&menu_close_work);
            }
            k_work_reschedule_for_queue(&light_q, &resync_work, K_NO_WAIT);
            kg_display_refresh();
        }
        return ZMK_EV_EVENT_BUBBLE;
    }
#endif
    schedule(100);
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(keygen_light, light_listener);
ZMK_SUBSCRIPTION(keygen_light, zmk_usb_conn_state_changed);
ZMK_SUBSCRIPTION(keygen_light, zmk_battery_state_changed);
ZMK_SUBSCRIPTION(keygen_light, zmk_activity_state_changed);
ZMK_SUBSCRIPTION(keygen_light, zmk_position_state_changed);
#if CENTRAL && MENU
ZMK_SUBSCRIPTION(keygen_light, zmk_layer_state_changed);
#endif

/* the saved settings, and before them the old battery-lighting module's wishes */
static bool have_saved, have_old;
static struct {
    bool allow, want_on;
    int8_t brt;
} old;

static int light_settings_set(const char *name, size_t len, settings_read_cb read_cb, void *cb_arg) {
    if (settings_name_steq(name, "set", NULL) && len == sizeof(uint32_t)) {
        uint32_t v;
        int rc = read_cb(cb_arg, &v, sizeof(v));
        if (rc >= 0) {
            set = kg_fx_unpack(v);
            have_saved = true;
        }
        return MIN(rc, 0);
    }
    return -ENOENT;
}

static int light_settings_commit(void) {
    if (!have_saved && have_old) {
        set.on = old.want_on;
        set.battery = old.allow;
        if (old.brt >= 0) {
            set.brightness = CLAMP(old.brt / KG_FX_BRT_STEP * KG_FX_BRT_STEP, KG_FX_BRT_STEP, 100);
        }
    }
    if (TEST) {
        set = (struct kg_fx_settings)KG_FX_DEFAULTS;
        set.effect = CONFIG_KEYGEN_LIGHTING_TEST_EFFECT;
        set.battery = true;
    }
    loaded = true;
    schedule(500);
    return 0;
}

SETTINGS_STATIC_HANDLER_DEFINE(keygen_light, "kg/light", NULL, light_settings_set,
                               light_settings_commit, NULL);

static int old_settings_set(const char *name, size_t len, settings_read_cb read_cb, void *cb_arg) {
    if (settings_name_steq(name, "user", NULL) && len == sizeof(old)) {
        int rc = read_cb(cb_arg, &old, sizeof(old));
        have_old = rc >= 0;
        return MIN(rc, 0);
    }
    return -ENOENT;
}

SETTINGS_STATIC_HANDLER_DEFINE(keygen_light_old, "kg/batlight", NULL, old_settings_set, NULL, NULL);

static int light_init(void) {
    map_keys();
    k_work_queue_start(&light_q, light_stack, K_THREAD_STACK_SIZEOF(light_stack),
                       K_LOWEST_APPLICATION_THREAD_PRIO, NULL);
    k_thread_name_set(&light_q.thread, "keygen_light");
    if (TEST) {
        light_settings_commit();
    }
    /* a fallback in case no settings commit arrives */
    k_work_reschedule_for_queue(&light_q, &enforce_work, K_SECONDS(6));
    if (CENTRAL) {
        k_work_reschedule_for_queue(&light_q, &resync_work, K_SECONDS(3));
    }
    return 0;
}

SYS_INIT(light_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);

/* &light: runs on the left half, which then sends the result to the right */
#if MENU

#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
#define VALUE(name, cmd) {.display_name = name, .type = BEHAVIOR_PARAMETER_VALUE_TYPE_VALUE, .value = cmd}
static const struct behavior_parameter_value_metadata commands[] = {
    VALUE("Toggle On/Off", LT_TOG),
    VALUE("Turn On", LT_ON),
    VALUE("Turn Off", LT_OFF),
    VALUE("Next Effect", LT_EFF),
    VALUE("Previous Effect", LT_EFR),
    VALUE("Next Colour", LT_COL),
    VALUE("Previous Colour", LT_COR),
    VALUE("Brightness Up", LT_BRI),
    VALUE("Brightness Down", LT_BRD),
    VALUE("Speed Up", LT_SPI),
    VALUE("Speed Down", LT_SPD),
    VALUE("Reverse Direction", LT_DIR),
    VALUE("Toggle Lighting on Battery", LT_BAT),
    VALUE("Lighting Menu", LT_MENU),
    VALUE("Menu: Next Field", LT_NEXT),
    VALUE("Menu: Previous Field", LT_PREV),
    VALUE("Menu: Up", LT_UP),
    VALUE("Menu: Down", LT_DOWN),
    VALUE("Menu: Close", LT_CLOSE),
};
static const struct behavior_parameter_metadata_set command_set = {
    .param1_values = commands,
    .param1_values_len = ARRAY_SIZE(commands),
};
static const struct behavior_parameter_metadata metadata = {.sets_len = 1, .sets = &command_set};
#endif

static int light_pressed(struct zmk_behavior_binding *binding,
                         struct zmk_behavior_binding_event event) {
#if CENTRAL
    struct kg_fx_settings s = set;
    switch (binding->param1) {
    case LT_TOG: s.on = !s.on; break;
    case LT_ON: s.on = true; break;
    case LT_OFF: s.on = false; break;
    case LT_EFF: kg_fx_adjust(&s, KG_FIELD_EFFECT, 1); break;
    case LT_EFR: kg_fx_adjust(&s, KG_FIELD_EFFECT, -1); break;
    case LT_COL: kg_fx_adjust(&s, KG_FIELD_COLOUR, 1); break;
    case LT_COR: kg_fx_adjust(&s, KG_FIELD_COLOUR, -1); break;
    case LT_BRI: /* two of the menu's steps */
        kg_fx_adjust(&s, KG_FIELD_BRIGHT, 1);
        kg_fx_adjust(&s, KG_FIELD_BRIGHT, 1);
        break;
    case LT_BRD:
        kg_fx_adjust(&s, KG_FIELD_BRIGHT, -1);
        kg_fx_adjust(&s, KG_FIELD_BRIGHT, -1);
        break;
    case LT_SPI: kg_fx_adjust(&s, KG_FIELD_SPEED, 1); break;
    case LT_SPD: kg_fx_adjust(&s, KG_FIELD_SPEED, -1); break;
    case LT_DIR: s.reverse = !s.reverse; break;
    case LT_BAT: s.battery = !s.battery; break;
    case LT_MENU:
        zmk_keymap_layer_toggle(MENU_LAYER, true);
        return ZMK_BEHAVIOR_OPAQUE;
    case LT_CLOSE:
        zmk_keymap_layer_deactivate(MENU_LAYER, true);
        return ZMK_BEHAVIOR_OPAQUE;
    case LT_NEXT:
    case LT_PREV:
        menu_field = (menu_field + KG_FIELD_COUNT + (binding->param1 == LT_NEXT ? 1 : -1)) %
                     KG_FIELD_COUNT;
        menu_touch();
        k_work_reschedule_for_queue(&light_q, &resync_work, K_NO_WAIT);
        kg_display_refresh();
        return ZMK_BEHAVIOR_OPAQUE;
    case LT_UP:
    case LT_DOWN:
        kg_fx_adjust(&s, menu_field, binding->param1 == LT_UP ? 1 : -1);
        menu_touch();
        break;
    default:
        return -ENOTSUP;
    }
    changed(&s);
    LOG_INF("lighting %s, %s in %s, speed %d, brightness %d%%%s", s.on ? "on" : "off",
            kg_fx_names[s.effect], kg_fx_colour_names[s.colour], s.speed, s.brightness,
            s.battery ? ", on battery too" : "");
#endif
    return ZMK_BEHAVIOR_OPAQUE;
}

static int light_released(struct zmk_behavior_binding *binding,
                          struct zmk_behavior_binding_event event) {
    return ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api light_api = {
    .binding_pressed = light_pressed,
    .binding_released = light_released,
    .locality = BEHAVIOR_LOCALITY_CENTRAL,
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
    .parameter_metadata = &metadata,
#endif
};

BEHAVIOR_DT_INST_DEFINE(0, NULL, NULL, NULL, NULL, POST_KERNEL, CONFIG_KERNEL_INIT_PRIORITY_DEFAULT,
                        &light_api);

#endif
