#include "toggle.h"

#include "ui_theme.h"

lv_obj_t* toggle_create(lv_obj_t* parent, lv_subject_t* value) {
    lv_obj_t* sw = lv_switch_create(parent);
    lv_obj_set_size(sw, 56, 32);
    lv_obj_set_style_bg_color(sw, theme::c(theme::SWITCH_OFF), LV_PART_MAIN);
    lv_obj_set_style_bg_color(sw, theme::c(theme::ACCENT), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(sw, lv_color_white(), LV_PART_KNOB);
    lv_obj_bind_checked(sw, value);
    return sw;
}
