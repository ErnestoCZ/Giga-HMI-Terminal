#include "nav_rail.h"

#include "ui_widgets.h"

static void on_click(lv_event_t* e) {
    lv_obj_t* btn = (lv_obj_t*)lv_event_get_current_target(e);
    lv_subject_set_int((lv_subject_t*)lv_event_get_user_data(e), (int32_t)(intptr_t)lv_obj_get_user_data(btn));
}

lv_obj_t* nav_rail_create(lv_obj_t* parent, const char* brand, const NavItem* items, int count, lv_subject_t* selected) {
    lv_obj_t* rail = ui_box(parent, LV_FLEX_FLOW_COLUMN, 10);
    lv_obj_set_size(rail, theme::RAIL_WIDTH, LV_PCT(100));
    lv_obj_set_flex_align(rail, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_ver(rail, 16, 0);
    lv_obj_set_style_border_side(rail, LV_BORDER_SIDE_RIGHT, 0);
    lv_obj_set_style_border_width(rail, 1, 0);
    lv_obj_set_style_border_color(rail, theme::c(theme::BORDER), 0);

    lv_obj_t* b = ui_label(rail, &font_grotesk_16_b, theme::ACCENT, brand);
    lv_obj_set_style_margin_bottom(b, 8, 0);

    for (int i = 0; i < count; i++) {
        lv_obj_t* btn = lv_button_create(rail);
        lv_obj_remove_style_all(btn);
        lv_obj_add_style(btn, theme::pill(), 0);
        lv_obj_add_style(btn, theme::pill_checked(), LV_STATE_CHECKED);
        lv_obj_add_style(btn, theme::pressed(), LV_STATE_PRESSED);
        lv_obj_set_size(btn, 88, 72);
        lv_obj_set_style_radius(btn, 16, 0);
        lv_obj_set_style_border_width(btn, 0, 0);
        lv_obj_set_style_pad_all(btn, 0, 0);
        lv_obj_set_flex_flow(btn, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(btn, 4, 0);
        lv_obj_set_user_data(btn, (void*)(intptr_t)i);
        lv_obj_add_event_cb(btn, on_click, LV_EVENT_CLICKED, selected);
        lv_obj_bind_state_if_eq(btn, selected, LV_STATE_CHECKED, i);

        lv_obj_t* icon = lv_label_create(btn);
        lv_obj_set_style_text_font(icon, &lv_font_montserrat_20, 0);
        lv_label_set_text(icon, items[i].symbol);
        lv_obj_t* lbl = lv_label_create(btn);
        lv_obj_set_style_text_font(lbl, &font_inter_12, 0);
        lv_label_set_text(lbl, items[i].label);
    }
    return rail;
}
