#include <stdio.h>

#include "app_model.h"
#include "app_config.h"
#include "setting_row.h"
#include "ui_format.h"
#include "ui_pages.h"
#include "ui_widgets.h"

using namespace theme;

namespace {
lv_obj_t* kv_row(lv_obj_t* card, const char* key, const char* value) {
    lv_obj_t* row = ui_row_between(card, 12);
    lv_obj_set_style_pad_ver(row, 8, 0);
    lv_obj_set_style_border_side(row, LV_BORDER_SIDE_BOTTOM, 0);
    lv_obj_set_style_border_width(row, 1, 0);
    lv_obj_set_style_border_color(row, theme::c(BORDER), 0);
    ui_label(row, &font_inter_14, MUTED, key);
    return ui_label(row, &font_inter_14, INK, value);
}

void update_uptime(lv_observer_t* obs, lv_subject_t* s) {
    char buf[16];
    fmt_uptime(buf, sizeof buf, (uint32_t)lv_subject_get_int(s));
    lv_label_set_text(lv_observer_get_target_obj(obs), buf);
}

void update_sensor(lv_observer_t* obs, lv_subject_t*) {
    char buf[64];
    if (model::connected())
        snprintf(buf, sizeof buf, "%s · %d dBm", lv_subject_get_string(&model::device_name),
                 (int)lv_subject_get_int(&model::rssi));
    else
        snprintf(buf, sizeof buf, "kein Sensor");
    lv_label_set_text(lv_observer_get_target_obj(obs), buf);
}

void on_restart(lv_event_t*) { model::send(model::CommandType::Restart); }
}  // namespace

lv_obj_t* settings_system_create(lv_obj_t* parent) {
    lv_obj_t* sec = page_container(parent, &model::settings_page, (int32_t)SettingsPage::System, true);

    lv_obj_t* card = ui_card(sec);
    lv_obj_set_width(card, LV_PCT(100));
    lv_obj_set_style_pad_ver(card, 4, 0);
    lv_obj_set_style_pad_row(card, 0, 0);
    kv_row(card, "Firmware", FIRMWARE_VERSION);
    lv_label_bind_text(kv_row(card, "Bluetooth-MAC", ""), &model::ble_address, "%s");
    lv_subject_add_observer_obj(&model::uptime_s, update_uptime, kv_row(card, "Laufzeit", ""), nullptr);
    lv_obj_t* sensor = kv_row(card, "Sensor", "");
    lv_subject_add_observer_obj(&model::ble_state, update_sensor, sensor, nullptr);
    lv_subject_add_observer_obj(&model::rssi, update_sensor, sensor, nullptr);
    lv_obj_t* last = kv_row(card, "Kerne", "M7: GUI + BLE · M4: frei");
    lv_obj_set_style_border_width(lv_obj_get_parent(last), 0, 0);

    lv_obj_t* actions = ui_box(sec, LV_FLEX_FLOW_ROW, 8);
    lv_obj_set_flex_align(actions, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    ui_button(actions, "Neu starten", ButtonKind::Danger, on_restart);
    return sec;
}
