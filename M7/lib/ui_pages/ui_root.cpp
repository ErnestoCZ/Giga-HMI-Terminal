#include <Arduino.h>

#include "app_model.h"
#include "nav_rail.h"
#include "status_bar.h"
#include "ui_pages.h"
#include "ui_widgets.h"

static void uptime_tick(lv_timer_t*) { lv_subject_set_int(&model::uptime_s, (int32_t)(millis() / 1000)); }

lv_obj_t* page_container(lv_obj_t* parent, lv_subject_t* subject, int32_t value, bool scrollable) {
    lv_obj_t* p = ui_box(parent, LV_FLEX_FLOW_COLUMN, theme::GAP);
    lv_obj_set_size(p, LV_PCT(100), LV_PCT(100));
    if (scrollable) {
        lv_obj_add_flag(p, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_set_scroll_dir(p, LV_DIR_VER);
        lv_obj_set_style_pad_right(p, 4, 0);
    }
    lv_obj_bind_flag_if_not_eq(p, subject, LV_OBJ_FLAG_HIDDEN, value);
    return p;
}

void ui_root_create() {
    lv_display_t* disp = lv_display_get_default();
    theme::init(disp);

    lv_obj_t* scr = lv_screen_active();
    lv_obj_remove_style_all(scr);
    lv_obj_set_style_bg_color(scr, theme::c(theme::BG), 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
    lv_obj_set_style_text_color(scr, theme::c(theme::INK), 0);
    lv_obj_set_style_text_font(scr, &font_inter_14, 0);
    lv_obj_set_flex_flow(scr, LV_FLEX_FLOW_ROW);
    lv_obj_remove_flag(scr, LV_OBJ_FLAG_SCROLLABLE);

    static const NavItem NAV[] = {
        {LV_SYMBOL_HOME, "Live"},
        {LV_SYMBOL_LIST, "Verlauf"},
        {LV_SYMBOL_SETTINGS, "Einstellungen"},
    };
    nav_rail_create(scr, "GIGA", NAV, 3, &model::tab);

    lv_obj_t* main = ui_box(scr, LV_FLEX_FLOW_COLUMN, theme::GAP);
    lv_obj_set_height(main, LV_PCT(100));
    ui_grow(main);
    lv_obj_set_style_pad_top(main, 14, 0);
    lv_obj_set_style_pad_hor(main, theme::PAD, 0);
    lv_obj_set_style_pad_bottom(main, theme::PAD, 0);

    status_bar_create(main);

    lv_obj_t* host = ui_box(main, LV_FLEX_FLOW_COLUMN, 0);
    ui_grow(host);
    page_live_create(host);
    page_history_create(host);
    page_settings_create(host);

    lv_timer_create(uptime_tick, 1000, nullptr);
}
