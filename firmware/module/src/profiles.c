/*
 * Keygen: one Bluetooth host at a time. ZMK keeps every paired host connected and only changes
 * which one gets the keys, so a phone left on another profile still thinks a keyboard is attached
 * and hides its on-screen keyboard. Whenever the active profile changes, or its host connects,
 * the left half (the central, which holds the host connections) drops the hosts on every other
 * profile. A dropped host can come back only while the active profile's host is away, since ZMK
 * advertises only then; when that host connects, the others are dropped again.
 */

#include <zephyr/kernel.h>

#include <zmk/ble.h>
#include <zmk/event_manager.h>
#include <zmk/events/ble_active_profile_changed.h>

static void drop_others(struct k_work *work) {
    int active = zmk_ble_active_profile_index();
    for (int i = 0; i < ZMK_BLE_PROFILE_COUNT; i++) {
        if (i != active && zmk_ble_profile_is_connected(i)) {
            zmk_ble_prof_disconnect(i);
        }
    }
}
static K_WORK_DEFINE(drop_work, drop_others);

static int profiles_listener(const zmk_event_t *eh) {
    if (as_zmk_ble_active_profile_changed(eh)) {
        k_work_submit(&drop_work);
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(keygen_profiles, profiles_listener);
ZMK_SUBSCRIPTION(keygen_profiles, zmk_ble_active_profile_changed);
