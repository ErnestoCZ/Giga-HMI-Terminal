#include "app_model.h"
#include "segmented.h"
#include "setting_row.h"
#include "ui_pages.h"
#include "ui_widgets.h"

lv_obj_t* settings_display_create(lv_obj_t* parent) {
    lv_obj_t* sec = page_container(parent, &model::settings_page, (int32_t)SettingsPage::Display, true);

    lv_obj_t* row = setting_row_create(sec, "Helligkeit", nullptr);
    lv_label_bind_text(setting_row_title(row), &model::brightness, "Helligkeit %d %%");
    lv_obj_t* ctrl = setting_row_controls(row);
    lv_obj_set_width(ctrl, LV_PCT(55));
    lv_obj_t* slider = lv_slider_create(ctrl);
    lv_obj_set_width(slider, LV_PCT(100));
    lv_slider_set_range(slider, 20, 100);
    lv_obj_set_style_bg_color(slider, theme::c(theme::ACCENT), LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(slider, theme::c(theme::ACCENT), LV_PART_KNOB);
    lv_slider_bind_value(slider, &model::brightness);

    static const char* const DIMS[] = {"30 s", "1 min", "5 min", "nie"};
    row = setting_row_create(sec, "Dimmen nach", "Ohne Berührung wird der Bildschirm dunkler");
    segmented_create(setting_row_controls(row), DIMS, model::DIM_OPTION_COUNT, &model::dim_index);

    static const char* const UNITS[] = {"°C", "°F"};
    row = setting_row_create(sec, "Temperatur-Einheit", "Gilt für Live, Verlauf und Alarme");
    segmented_create(setting_row_controls(row), UNITS, 2, &model::unit_fahrenheit);
    return sec;
}
