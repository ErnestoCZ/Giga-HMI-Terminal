#include <stdio.h>
#include <string.h>

#include "app_model.h"
#include "dynamic_list.h"
#include "osk.h"
#include "setting_row.h"
#include "status_bar.h"
#include "ui_pages.h"
#include "ui_widgets.h"

namespace {
lv_obj_t* s_password = nullptr;

bool is_selected(int i) { return strcmp(model::network(i), lv_subject_get_string(&model::wifi_ssid)) == 0; }

const DynamicListSource NETWORKS = {
    [] { return model::network_count(); },
    [](int i, char* b, size_t n) { snprintf(b, n, "%s", model::network(i)); },
    nullptr,
    [](int i) -> const char* { return is_selected(i) ? "Gewählt" : "Wählen"; },
    [](int i) { return !is_selected(i); },
    [](int i) { lv_subject_copy_string(&model::wifi_ssid, model::network(i)); },
    [] {
        return lv_subject_get_int(&model::wifi_state) == (int32_t)WifiState::Searching ? "Suche Netze …"
                                                                                        : "Keine Netze geladen.";
    },
};

void on_search(lv_event_t*) { model::send(model::CommandType::WifiScan); }

void on_connect(lv_event_t*) {
    if (lv_subject_get_int(&model::wifi_state) == (int32_t)WifiState::Connected) {
        model::send(model::CommandType::WifiDisconnect);
        return;
    }
    const char* ssid = lv_subject_get_string(&model::wifi_ssid);
    if (!ssid[0]) return;
    model::send(model::CommandType::WifiConnect, 0, ssid, lv_textarea_get_text(s_password));
}

void update_desc(lv_observer_t* obs, lv_subject_t*) {
    char buf[96];
    int32_t s = lv_subject_get_int(&model::wifi_state);
    if (s == (int32_t)WifiState::Connected)
        snprintf(buf, sizeof buf, "Verbunden: %s", lv_subject_get_string(&model::wifi_ssid));
    else
        snprintf(buf, sizeof buf, "%s", s == (int32_t)WifiState::Off ? "Nicht verbunden" : wifi_state_text(s));
    lv_label_set_text(lv_observer_get_target_obj(obs), buf);
}

void update_pw_title(lv_observer_t* obs, lv_subject_t*) {
    char buf[96];
    const char* ssid = lv_subject_get_string(&model::wifi_ssid);
    snprintf(buf, sizeof buf, "Passwort für %s", ssid[0] ? ssid : "kein Netz gewählt");
    lv_label_set_text(lv_observer_get_target_obj(obs), buf);
}

void update_connect_btn(lv_observer_t* obs, lv_subject_t* s) {
    bool on = lv_subject_get_int(s) == (int32_t)WifiState::Connected;
    lv_label_set_text(ui_button_label(lv_observer_get_target_obj(obs)), on ? "Trennen" : "Verbinden");
}

void update_search_btn(lv_observer_t* obs, lv_subject_t* s) {
    bool busy = lv_subject_get_int(s) == (int32_t)WifiState::Searching;
    lv_label_set_text(ui_button_label(lv_observer_get_target_obj(obs)), busy ? "Suche …" : "Netze suchen");
}
}  // namespace

lv_obj_t* settings_wifi_create(lv_obj_t* parent) {
    lv_obj_t* sec = page_container(parent, &model::settings_page, (int32_t)SettingsPage::Wifi, true);

    lv_obj_t* head = setting_header_create(sec, "WLAN", "");
    lv_obj_t* desc = setting_row_desc(head);
    lv_subject_add_observer_obj(&model::wifi_state, update_desc, desc, nullptr);
    lv_subject_add_observer_obj(&model::wifi_ssid, update_desc, desc, nullptr);
    lv_obj_t* search = ui_button(setting_row_controls(head), "Netze suchen", ButtonKind::Accent, on_search);
    lv_subject_add_observer_obj(&model::wifi_state, update_search_btn, search, nullptr);

    static lv_subject_t* const TRIGGERS[] = {&model::networks_rev, &model::wifi_ssid, &model::wifi_state};
    dynamic_list_create(sec, &NETWORKS, TRIGGERS, 3);

    lv_obj_t* pw_row = setting_row_create(sec, "Passwort", nullptr);
    lv_subject_add_observer_obj(&model::wifi_ssid, update_pw_title, setting_row_title(pw_row), nullptr);
    lv_obj_t* ctrl = setting_row_controls(pw_row);
    s_password = lv_textarea_create(ctrl);
    lv_textarea_set_one_line(s_password, true);
    lv_textarea_set_password_mode(s_password, true);
    lv_textarea_set_placeholder_text(s_password, "mind. 8 Zeichen");
    lv_textarea_set_max_length(s_password, model::TEXT_LEN - 1);
    lv_obj_set_width(s_password, 220);
    lv_obj_set_style_radius(s_password, theme::RADIUS, 0);
    osk_attach(s_password);
    lv_obj_t* btn = ui_button(ctrl, "Verbinden", ButtonKind::Accent, on_connect);
    lv_subject_add_observer_obj(&model::wifi_state, update_connect_btn, btn, nullptr);
    return sec;
}
