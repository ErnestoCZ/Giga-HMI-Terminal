#include <stdio.h>

#include "app_model.h"
#include "setting_row.h"
#include "stepper.h"
#include "toggle.h"
#include "ui_format.h"
#include "ui_pages.h"

static void fmt_temp(char* b, size_t n, int32_t x10) {
    fmt_temp_x10(b, n, x10, lv_subject_get_int(&model::unit_fahrenheit));
}
static void fmt_percent(char* b, size_t n, int32_t v) { snprintf(b, n, "%ld %%", (long)v); }

lv_obj_t* settings_alarms_create(lv_obj_t* parent) {
    lv_obj_t* sec = page_container(parent, &model::settings_page, (int32_t)SettingsPage::Alarms, true);

    lv_obj_t* row = setting_row_create(sec, "Grenzwert-Alarme", "Kachel wird markiert, wenn ein Wert außerhalb liegt");
    toggle_create(setting_row_controls(row), &model::alarm_enabled);

    row = setting_row_create(sec, "Temperatur max", "oberer Grenzwert");
    lv_obj_t* s = stepper_create(setting_row_controls(row), &model::temp_max, 5, -200, 600, fmt_temp);
    stepper_watch(s, &model::unit_fahrenheit);

    row = setting_row_create(sec, "Temperatur min", "unterer Grenzwert");
    s = stepper_create(setting_row_controls(row), &model::temp_min, 5, -200, 600, fmt_temp);
    stepper_watch(s, &model::unit_fahrenheit);

    row = setting_row_create(sec, "Feuchte max", "oberer Grenzwert");
    stepper_create(setting_row_controls(row), &model::hum_max, 5, 5, 100, fmt_percent);
    return sec;
}
