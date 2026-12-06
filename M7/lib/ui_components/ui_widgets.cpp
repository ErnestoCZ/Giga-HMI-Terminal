#include "ui_widgets.h"

lv_obj_t* ui_box(lv_obj_t* parent, lv_flex_flow_t flow, int32_t gap) {
    lv_obj_t* o = lv_obj_create(parent);
    lv_obj_remove_style_all(o);
    lv_obj_add_style(o, theme::transparent(), 0);
    lv_obj_set_flex_flow(o, flow);
    lv_obj_set_style_pad_row(o, gap, 0);
    lv_obj_set_style_pad_column(o, gap, 0);
    lv_obj_set_size(o, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE);
    return o;
}

lv_obj_t* ui_row_between(lv_obj_t* parent, int32_t gap) {
    lv_obj_t* o = ui_box(parent, LV_FLEX_FLOW_ROW, gap);
    lv_obj_set_flex_align(o, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    return o;
}

lv_obj_t* ui_card(lv_obj_t* parent) {
    lv_obj_t* o = lv_obj_create(parent);
    lv_obj_remove_style_all(o);
    lv_obj_add_style(o, theme::card(), 0);
    lv_obj_set_flex_flow(o, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(o, 8, 0);
    lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE);
    return o;
}

lv_obj_t* ui_label(lv_obj_t* parent, const lv_font_t* font, uint32_t color, const char* text) {
    lv_obj_t* l = lv_label_create(parent);
    lv_obj_set_style_text_font(l, font, 0);
    lv_obj_set_style_text_color(l, theme::c(color), 0);
    lv_label_set_text(l, text ? text : "");
    return l;
}

lv_obj_t* ui_button(lv_obj_t* parent, const char* text, ButtonKind kind, lv_event_cb_t on_click, void* user_data) {
    lv_obj_t* b = lv_button_create(parent);
    lv_obj_remove_style_all(b);
    switch (kind) {
        case ButtonKind::Accent: lv_obj_add_style(b, theme::btn_accent(), 0); break;
        case ButtonKind::Outline: lv_obj_add_style(b, theme::btn_outline(), 0); break;
        case ButtonKind::Danger: lv_obj_add_style(b, theme::btn_danger(), 0); break;
        case ButtonKind::Pill:
            lv_obj_add_style(b, theme::pill(), 0);
            lv_obj_add_style(b, theme::pill_checked(), LV_STATE_CHECKED);
            break;
    }
    lv_obj_add_style(b, theme::pressed(), LV_STATE_PRESSED);
    lv_obj_set_size(b, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_t* l = lv_label_create(b);
    lv_label_set_text(l, text ? text : "");
    if (on_click) lv_obj_add_event_cb(b, on_click, LV_EVENT_CLICKED, user_data);
    return b;
}

lv_obj_t* ui_button_label(lv_obj_t* btn) { return lv_obj_get_child(btn, 0); }

void ui_grow(lv_obj_t* obj, uint8_t grow) { lv_obj_set_flex_grow(obj, grow); }
