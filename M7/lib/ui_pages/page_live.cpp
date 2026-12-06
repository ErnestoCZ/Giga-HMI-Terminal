#include <initializer_list>

#include "app_model.h"
#include "banner.h"
#include "metric_card.h"
#include "ui_pages.h"
#include "ui_widgets.h"

static void find_sensor(lv_event_t*) {
    lv_subject_set_int(&model::settings_page, (int32_t)SettingsPage::Bluetooth);
    lv_subject_set_int(&model::tab, (int32_t)Tab::Settings);
    model::send(model::CommandType::BleScan);
}

lv_obj_t* page_live_create(lv_obj_t* parent) {
    lv_obj_t* page = page_container(parent, &model::tab, (int32_t)Tab::Live, false);

    lv_obj_t* banner = banner_create(page, "Kein Sensor verbunden – Werte sind veraltet.", "Sensor suchen", find_sensor);
    lv_obj_bind_flag_if_eq(banner, &model::ble_state, LV_OBJ_FLAG_HIDDEN, (int32_t)BleState::Connected);

    lv_obj_t* row = ui_box(page, LV_FLEX_FLOW_ROW, theme::GAP);
    ui_grow(row);

    lv_obj_t* temp = metric_card_create(row, {METRIC_TEMPERATURE, MetricCardLayout::Ring, 0, 4000});
    lv_obj_set_height(temp, LV_PCT(100));
    ui_grow(temp, 12);

    lv_obj_t* side = ui_box(row, LV_FLEX_FLOW_COLUMN, theme::GAP);
    lv_obj_set_height(side, LV_PCT(100));
    ui_grow(side, 10);
    lv_obj_t* hum = metric_card_create(side, {METRIC_HUMIDITY, MetricCardLayout::Bar, 0, 10000});
    lv_obj_t* pres = metric_card_create(side, {METRIC_PRESSURE, MetricCardLayout::Bar, 98000, 104000});
    for (lv_obj_t* o : {hum, pres}) {
        lv_obj_set_width(o, LV_PCT(100));
        ui_grow(o);
    }
    return page;
}
