#include "app_model.h"
#include "history_chart.h"
#include "segmented.h"
#include "ui_pages.h"
#include "ui_widgets.h"

lv_obj_t* page_history_create(lv_obj_t* parent) {
    lv_obj_t* page = page_container(parent, &model::tab, (int32_t)Tab::History, false);
    static const char* const METRICS[] = {"Temperatur", "Feuchte", "Druck"};
    segmented_create(page, METRICS, 3, &model::history_metric);
    lv_obj_t* chart = history_chart_create(page);
    ui_grow(chart);
    return page;
}
