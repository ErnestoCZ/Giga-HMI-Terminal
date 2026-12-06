#include <stdio.h>
#include <string.h>

#include "app_model.h"
#include "dynamic_list.h"
#include "setting_row.h"
#include "status_bar.h"
#include "toggle.h"
#include "ui_pages.h"
#include "ui_widgets.h"

namespace {
bool is_connected_device(int i) {
    return model::connected() && strcmp(model::device(i).name, lv_subject_get_string(&model::device_name)) == 0;
}

const DynamicListSource DEVICES = {
    [] { return model::device_count(); },
    [](int i, char* b, size_t n) { snprintf(b, n, "%s", model::device(i).name[0] ? model::device(i).name : "unbenannt"); },
    [](int i, char* b, size_t n) { snprintf(b, n, "ESS · %d dBm · %s", model::device(i).rssi, model::device(i).address); },
    [](int i) -> const char* { return is_connected_device(i) ? "Trennen" : "Verbinden"; },
    [](int i) { return !is_connected_device(i); },
    [](int i) {
        if (is_connected_device(i)) model::send(model::CommandType::BleDisconnect);
        else model::send(model::CommandType::BleConnect, i);
    },
    [] {
        return lv_subject_get_int(&model::ble_state) == (int32_t)BleState::Scanning
                   ? "Suche nach ESS-Geräten (0x181A) …"
                   : "Noch keine Suche. Tippe auf „Suchen“.";
    },
};

void on_scan(lv_event_t*) { model::send(model::CommandType::BleScan); }

void update_desc(lv_observer_t* obs, lv_subject_t*) {
    char buf[64];
    int32_t s = lv_subject_get_int(&model::ble_state);
    if (s == (int32_t)BleState::Connected)
        snprintf(buf, sizeof buf, "Verbunden: %s · %d dBm", lv_subject_get_string(&model::device_name),
                 (int)lv_subject_get_int(&model::rssi));
    else
        snprintf(buf, sizeof buf, "%s", ble_state_text(s));
    lv_label_set_text(lv_observer_get_target_obj(obs), buf);
}

void update_scan_btn(lv_observer_t* obs, lv_subject_t* s) {
    bool scanning = lv_subject_get_int(s) == (int32_t)BleState::Scanning;
    lv_label_set_text(ui_button_label(lv_observer_get_target_obj(obs)), scanning ? "Suche …" : "Suchen");
}
}  // namespace

lv_obj_t* settings_bluetooth_create(lv_obj_t* parent) {
    lv_obj_t* sec = page_container(parent, &model::settings_page, (int32_t)SettingsPage::Bluetooth, true);

    lv_obj_t* head = setting_header_create(sec, "Bluetooth-Sensor", "");
    lv_obj_t* desc = setting_row_desc(head);
    lv_subject_add_observer_obj(&model::ble_state, update_desc, desc, nullptr);
    lv_subject_add_observer_obj(&model::device_name, update_desc, desc, nullptr);
    lv_subject_add_observer_obj(&model::rssi, update_desc, desc, nullptr);
    lv_obj_t* scan = ui_button(setting_row_controls(head), "Suchen", ButtonKind::Accent, on_scan);
    lv_subject_add_observer_obj(&model::ble_state, update_scan_btn, scan, nullptr);

    static lv_subject_t* const TRIGGERS[] = {&model::devices_rev, &model::ble_state};
    dynamic_list_create(sec, &DEVICES, TRIGGERS, 2);

    lv_obj_t* row = setting_row_create(sec, "Automatisch neu verbinden", "Nach Abbruch oder Neustart wieder suchen");
    toggle_create(setting_row_controls(row), &model::auto_reconnect);
    return sec;
}
