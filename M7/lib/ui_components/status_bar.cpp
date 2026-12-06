#include "status_bar.h"

#include <stdio.h>

#include "app_model.h"
#include "status_dot.h"
#include "ui_format.h"
#include "ui_widgets.h"

using namespace theme;

// Index = BleState bzw. WifiState
static const uint32_t BLE_COLORS[] = {WARN, ACCENT, ACCENT, OK};
static const uint32_t WIFI_COLORS[] = {DOT_OFF, ACCENT, ACCENT, OK, WARN};

const char* ble_state_text(int32_t s) {
    switch ((BleState)s) {
        case BleState::Scanning: return "Suche …";
        case BleState::Connecting: return "Verbinde …";
        case BleState::Connected: return "Verbunden";
        default: return "Getrennt";
    }
}

const char* wifi_state_text(int32_t s) {
    switch ((WifiState)s) {
        case WifiState::Searching: return "Suche Netze …";
        case WifiState::Connecting: return "Verbinde …";
        case WifiState::Connected: return "Verbunden";
        case WifiState::Error: return "Fehler – Passwort prüfen";
        default: return "aus";
    }
}

static void update_ble(lv_observer_t* obs, lv_subject_t*) {
    char buf[64];
    int32_t s = lv_subject_get_int(&model::ble_state);
    if (s == (int32_t)BleState::Connected)
        snprintf(buf, sizeof buf, "Verbunden: %s", lv_subject_get_string(&model::device_name));
    else
        snprintf(buf, sizeof buf, "%s", ble_state_text(s));
    lv_label_set_text(lv_observer_get_target_obj(obs), buf);
}

static void update_wifi(lv_observer_t* obs, lv_subject_t*) {
    char buf[96];
    int32_t s = lv_subject_get_int(&model::wifi_state);
    snprintf(buf, sizeof buf, "WLAN: %s",
             s == (int32_t)WifiState::Connected ? lv_subject_get_string(&model::wifi_ssid) : "aus");
    lv_label_set_text(lv_observer_get_target_obj(obs), buf);
}

static void update_uptime(lv_observer_t* obs, lv_subject_t* subj) {
    char buf[16];
    fmt_uptime(buf, sizeof buf, (uint32_t)lv_subject_get_int(subj));
    lv_label_set_text(lv_observer_get_target_obj(obs), buf);
}

static lv_obj_t* item(lv_obj_t* parent) {
    lv_obj_t* box = ui_box(parent, LV_FLEX_FLOW_ROW, 6);
    lv_obj_set_width(box, LV_SIZE_CONTENT);
    lv_obj_set_flex_align(box, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    return box;
}

lv_obj_t* status_bar_create(lv_obj_t* parent) {
    lv_obj_t* bar = ui_box(parent, LV_FLEX_FLOW_ROW, 18);
    lv_obj_set_height(bar, 24);
    lv_obj_set_flex_align(bar, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t* ble = item(bar);
    status_dot_create(ble, &model::ble_state, BLE_COLORS, 4);
    lv_obj_t* ble_lbl = ui_label(ble, &font_inter_12, MUTED, "");
    lv_subject_add_observer_obj(&model::ble_state, update_ble, ble_lbl, nullptr);
    lv_subject_add_observer_obj(&model::device_name, update_ble, ble_lbl, nullptr);

    lv_obj_t* wifi = item(bar);
    status_dot_create(wifi, &model::wifi_state, WIFI_COLORS, 5);
    lv_obj_t* wifi_lbl = ui_label(wifi, &font_inter_12, MUTED, "");
    lv_subject_add_observer_obj(&model::wifi_state, update_wifi, wifi_lbl, nullptr);
    lv_subject_add_observer_obj(&model::wifi_ssid, update_wifi, wifi_lbl, nullptr);

    lv_obj_t* spacer = ui_box(bar, LV_FLEX_FLOW_ROW, 0);
    lv_obj_set_size(spacer, 1, 1);
    ui_grow(spacer);
    lv_obj_t* up = ui_label(bar, &font_grotesk_14, MUTED, "00:00:00");
    lv_subject_add_observer_obj(&model::uptime_s, update_uptime, up, nullptr);
    return bar;
}
