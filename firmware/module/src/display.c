/*
 * Keygen: the OLED screens on the keyboard. ZMK's custom status screen hook gets an empty LVGL
 * screen, and this file draws Keygen's own screens (src/ui) itself: it fills a kg_state from ZMK,
 * renders it into a 1-bit framebuffer and writes that to the SSD1306, all on ZMK's display work
 * queue, so it never runs alongside LVGL. LVGL draws its empty screen once and is idle after that.
 *
 * The left half knows the whole keyboard's state. The right half, a split peripheral, knows its
 * own battery, the link and caps lock; the left half sends it the layer, the words per minute and
 * the modifiers over src/link.c, and the lighting and its menu come from src/light.c on both.
 */

#include <zephyr/bluetooth/conn.h>
#include <zephyr/device.h>
#include <zephyr/drivers/display.h>
#include <zephyr/init.h>
#include <zephyr/kernel.h>
#include <zephyr/random/random.h>

#include <lvgl.h>

#include <zmk/battery.h>
#include <zmk/display.h>
#include <zmk/display/status_screen.h>
#include <zmk/event_manager.h>
#include <zmk/events/activity_state_changed.h>
#include <zmk/events/battery_state_changed.h>
#include <zmk/events/position_state_changed.h>
#include <zmk/events/usb_conn_state_changed.h>
#include <zmk/usb.h>

#if IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL)
#include <zmk/ble.h>
#include <zmk/endpoints.h>
#include <zmk/events/ble_active_profile_changed.h>
#include <zmk/events/endpoint_changed.h>
#include <zmk/events/keycode_state_changed.h>
#include <zmk/events/layer_state_changed.h>
#include <zmk/hid.h>
#include <zmk/keymap.h>
#else
#include <zmk/events/split_peripheral_status_changed.h>
#include <zmk/split/bluetooth/peripheral.h>
#endif

#if IS_ENABLED(CONFIG_ZMK_HID_INDICATORS)
#include <zmk/events/hid_indicators_changed.h>
#endif

#include "keygen.h"
#include "kg_ui.h"

#define CENTRAL IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL)
#define REFRESH_MS 1000 /* at least one frame a second, for the clocks and the WPM history */
#define CAPS_LOCK BIT(1) /* HID LED report: bit 0 num lock, bit 1 caps lock */
#define AWAKE_MS 5000    /* how often a key press on the left keeps the right half awake */

static const struct device *const oled = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));

static kg_fb fb;
static uint8_t tiles[KG_FB_SIZE];
static struct kg_state state;
static bool active = true;

/* written by the event listeners, read when a frame is drawn */
#if CENTRAL
static uint8_t battery_right = KG_BATTERY_UNKNOWN;
#endif
static uint8_t wpm;
static bool linked;
static bool caps;
#if !CENTRAL
static uint8_t remote_layer, remote_mods; /* from the left half */
#endif

static void render(struct k_work *work);
static K_WORK_DELAYABLE_DEFINE(render_work, render);

static void schedule(uint32_t ms) {
    k_work_reschedule_for_queue(zmk_display_work_q(), &render_work, K_MSEC(ms));
}

/* the framebuffer is rows of 16 bytes, leftmost pixel in the top bit; the SSD1306 takes pages of
 * 8 rows, one byte a column with the top row in the bottom bit */
static void to_tiles(void) {
    for (int page = 0; page < KG_H / 8; page++) {
        for (int x = 0; x < KG_W; x++) {
            uint8_t col = 0;
            for (int bit = 0; bit < 8; bit++) {
                int y = page * 8 + bit;
                if (fb[y * KG_STRIDE + x / 8] & (0x80 >> (x % 8))) {
                    col |= BIT(bit);
                }
            }
            tiles[page * KG_W + x] = col;
        }
    }
}

static void collect(void) {
    struct kg_state *s = &state;

    s->usb_power = zmk_usb_is_powered();
    s->wpm = wpm;
    s->linked = linked;

#if CENTRAL
    s->output = zmk_endpoint_get_selected().transport == ZMK_TRANSPORT_USB ? KG_OUT_USB : KG_OUT_BLE;
    int profile = zmk_ble_active_profile_index();
    s->profile = profile >= 0 && profile < KG_PROFILES ? profile : 0;
    for (int i = 0; i < KG_PROFILES; i++) {
        s->profiles[i] = zmk_ble_profile_is_open(i) ? KG_PROFILE_OPEN : KG_PROFILE_PAIRED;
    }
    s->host_connected = zmk_ble_active_profile_is_connected();
    s->battery[0] = zmk_battery_state_of_charge();
    s->battery[1] = battery_right;
    int layer = zmk_keymap_highest_layer_active();
    s->layer = layer >= 0 && layer < KG_LAYERS ? layer : 0;
    s->mods = zmk_hid_get_explicit_mods();
#else
    s->battery[0] = KG_BATTERY_UNKNOWN;
    s->battery[1] = zmk_battery_state_of_charge();
    s->linked = zmk_split_bt_peripheral_is_connected();
    s->layer = remote_layer < KG_LAYERS ? remote_layer : 0;
    s->mods = remote_mods;
#endif

    s->caps = caps;

#if IS_ENABLED(CONFIG_KEYGEN_LIGHTING)
    s->light = *kg_light_settings();
    s->light_battery_off = kg_light_battery_off();
    uint8_t field;
    s->menu_open = kg_light_menu(&field);
    s->menu_field = field;
#endif
}

void kg_display_refresh(void) {
    if (active) {
        schedule(0);
    }
}

#if !CENTRAL
void kg_screen_received(uint8_t layer, uint8_t remote_wpm, uint8_t mods) {
    bool changed = layer != remote_layer || remote_wpm != wpm || mods != remote_mods;
    remote_layer = layer;
    remote_mods = mods;
    wpm = remote_wpm;
    if (changed) {
        kg_display_refresh();
    }
}
#else
/* the right half's screen: what changed, a moment later so a burst of events sends one message */
static bool awake;
static uint32_t awake_at;

static void send_screen(struct k_work *work) {
    int layer = zmk_keymap_highest_layer_active();
    kg_link_send_screen(layer >= 0 ? layer : 0, wpm, zmk_hid_get_explicit_mods(), awake);
    awake = false;
}
static K_WORK_DELAYABLE_DEFINE(screen_work, send_screen);

/* Words per minute, from typing keys only: ZMK's own count takes every key release, so the knobs'
 * volume, page and brightness keys ran it up. A key counts when released if it is on the keyboard
 * page between A and / (letters, digits, Enter, Esc, Backspace, Tab, Space and the symbols, shifted
 * or not). The rate is over the last WPM_WINDOW seconds, five keys to a word. */
#define WPM_WINDOW 5
static uint8_t wpm_keys[WPM_WINDOW]; /* keys typed in each of the last seconds, a ring */
static uint8_t wpm_slot;

static bool typing_key(const struct zmk_keycode_state_changed *ev) {
    return ev->usage_page == HID_USAGE_KEY && ev->keycode >= HID_USAGE_KEY_KEYBOARD_A &&
           ev->keycode <= HID_USAGE_KEY_KEYBOARD_SLASH_AND_QUESTION_MARK;
}

static void wpm_tick(struct k_work *work) {
    unsigned keys = 0;
    for (int i = 0; i < WPM_WINDOW; i++) {
        keys += wpm_keys[i];
    }
    unsigned now = keys * 60 / 5 / WPM_WINDOW;
    wpm_slot = (wpm_slot + 1) % WPM_WINDOW;
    wpm_keys[wpm_slot] = 0;
    if (now > 255) {
        now = 255;
    }
    if (now != wpm) {
        wpm = now;
        k_work_schedule(&screen_work, K_MSEC(20));
        kg_display_refresh();
    }
    k_work_schedule((struct k_work_delayable *)work, K_SECONDS(1));
}
static K_WORK_DELAYABLE_DEFINE(wpm_work, wpm_tick);

static int wpm_init(void) {
    k_work_schedule(&wpm_work, K_SECONDS(1));
    return 0;
}
SYS_INIT(wpm_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);
#endif

static void render(struct k_work *work) {
    if (!active || !device_is_ready(oled)) {
        return;
    }
    collect();
    uint32_t next = kg_ui_render(fb, &state, k_uptime_get_32());
    to_tiles();
    struct display_buffer_descriptor desc = {
        .buf_size = sizeof(tiles),
        .width = KG_W,
        .height = KG_H,
        .pitch = KG_W,
    };
    display_write(oled, 0, 0, &desc, tiles);
    schedule(next && next < REFRESH_MS ? next : REFRESH_MS);
}

lv_obj_t *zmk_display_status_screen(void) {
    kg_ui_init(CENTRAL ? KG_SIDE_LEFT : KG_SIDE_RIGHT, sys_rand32_get(), k_uptime_get_32());
    schedule(0);
    return lv_obj_create(NULL);
}

static int display_listener(const zmk_event_t *eh) {
    const struct zmk_activity_state_changed *act = as_zmk_activity_state_changed(eh);
    if (act) {
        bool now_active = act->state == ZMK_ACTIVITY_ACTIVE;
        if (now_active && !active) {
            kg_ui_wake(k_uptime_get_32());
        }
        active = now_active;
        if (!active) {
            k_work_cancel_delayable(&render_work);
            return ZMK_EV_EVENT_BUBBLE;
        }
    }

    const struct zmk_position_state_changed *pos = as_zmk_position_state_changed(eh);
    if (pos && pos->state) {
        kg_ui_skip_boot(k_uptime_get_32());
    }

#if CENTRAL
    /* the layer, modifiers or typing speed may have changed: tell the right half; and on a key
     * press now and then, that the keyboard is in use, so it doesn't go idle while the left is typed on */
    const struct zmk_keycode_state_changed *kc = as_zmk_keycode_state_changed(eh);
    if (kc && !kc->state && typing_key(kc) && wpm_keys[wpm_slot] < UINT8_MAX) {
        wpm_keys[wpm_slot]++;
    }
    bool send = as_zmk_layer_state_changed(eh) || kc;
    if (pos && pos->state && k_uptime_get_32() - awake_at > AWAKE_MS) {
        awake = true;
        awake_at = k_uptime_get_32();
        send = true;
    }
    if (send) {
        k_work_schedule(&screen_work, K_MSEC(20));
    }
#endif

#if CENTRAL
    const struct zmk_peripheral_battery_state_changed *pb =
        as_zmk_peripheral_battery_state_changed(eh);
    if (pb) {
        battery_right = pb->state_of_charge;
    }
#else
    const struct zmk_split_peripheral_status_changed *link =
        as_zmk_split_peripheral_status_changed(eh);
    if (link) {
        linked = link->connected;
    }
#endif

#if IS_ENABLED(CONFIG_ZMK_HID_INDICATORS)
    const struct zmk_hid_indicators_changed *ind = as_zmk_hid_indicators_changed(eh);
    if (ind) {
        caps = ind->indicators & CAPS_LOCK;
    }
#endif

    if (active) {
        schedule(0);
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(keygen_display, display_listener);
ZMK_SUBSCRIPTION(keygen_display, zmk_activity_state_changed);
ZMK_SUBSCRIPTION(keygen_display, zmk_position_state_changed);
ZMK_SUBSCRIPTION(keygen_display, zmk_battery_state_changed);
ZMK_SUBSCRIPTION(keygen_display, zmk_usb_conn_state_changed);
#if CENTRAL
ZMK_SUBSCRIPTION(keygen_display, zmk_peripheral_battery_state_changed);
ZMK_SUBSCRIPTION(keygen_display, zmk_ble_active_profile_changed);
ZMK_SUBSCRIPTION(keygen_display, zmk_endpoint_changed);
ZMK_SUBSCRIPTION(keygen_display, zmk_layer_state_changed);
ZMK_SUBSCRIPTION(keygen_display, zmk_keycode_state_changed);
#else
ZMK_SUBSCRIPTION(keygen_display, zmk_split_peripheral_status_changed);
#endif
#if IS_ENABLED(CONFIG_ZMK_HID_INDICATORS)
ZMK_SUBSCRIPTION(keygen_display, zmk_hid_indicators_changed);
#endif

#if CENTRAL
/* the link to the right half: the left is the Bluetooth central of that connection only */
static void link_update(struct bt_conn *conn, bool up) {
    struct bt_conn_info info;
    if (bt_conn_get_info(conn, &info) == 0 && info.role == BT_CONN_ROLE_CENTRAL) {
        linked = up;
        if (active) {
            schedule(0);
        }
    }
}

static void connected(struct bt_conn *conn, uint8_t err) {
    if (!err) {
        link_update(conn, true);
    }
}

static void disconnected(struct bt_conn *conn, uint8_t reason) { link_update(conn, false); }

BT_CONN_CB_DEFINE(keygen_display_conn) = {
    .connected = connected,
    .disconnected = disconnected,
};
#endif
