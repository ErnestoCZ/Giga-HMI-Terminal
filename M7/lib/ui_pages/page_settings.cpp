#include "app_model.h"
#include "segmented.h"
#include "ui_pages.h"
#include "ui_widgets.h"

lv_obj_t* page_settings_create(lv_obj_t* parent) {
    lv_obj_t* page = page_container(parent, &model::tab, (int32_t)Tab::Settings, false);
    static const char* const SECTIONS[] = {"Bluetooth", "WLAN", "Anzeige", "Alarme", "System"};
    segmented_create(page, SECTIONS, 5, &model::settings_page, LV_FLEX_FLOW_ROW_WRAP);

    lv_obj_t* host = ui_box(page, LV_FLEX_FLOW_COLUMN, 0);
    ui_grow(host);
    settings_bluetooth_create(host);
    settings_wifi_create(host);
    settings_display_create(host);
    settings_alarms_create(host);
    settings_system_create(host);
    return page;
}
