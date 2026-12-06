#include "setting_row.h"

#include "ui_widgets.h"

using namespace theme;

// Kinder-Reihenfolge: 0 = Textspalte (0 Titel, 1 Beschreibung), 1 = Bedienelemente
static lv_obj_t* build(lv_obj_t* row, const char* title, const char* desc) {
    lv_obj_t* text = ui_box(row, LV_FLEX_FLOW_COLUMN, 2);
    lv_obj_set_width(text, LV_SIZE_CONTENT);
    ui_grow(text);
    ui_label(text, &font_inter_16_md, INK, title);
    lv_obj_t* d = ui_label(text, &font_inter_12, MUTED, desc ? desc : "");
    if (!desc) lv_obj_add_flag(d, LV_OBJ_FLAG_HIDDEN);

    lv_obj_t* ctrl = ui_box(row, LV_FLEX_FLOW_ROW, 8);
    lv_obj_set_width(ctrl, LV_SIZE_CONTENT);
    lv_obj_set_flex_align(ctrl, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    return row;
}

lv_obj_t* setting_row_create(lv_obj_t* parent, const char* title, const char* desc) {
    lv_obj_t* row = ui_row_between(parent, 16);
    lv_obj_add_style(row, theme::card(), 0);
    lv_obj_set_style_pad_hor(row, 16, 0);
    lv_obj_set_style_pad_ver(row, 12, 0);
    return build(row, title, desc);
}

lv_obj_t* setting_header_create(lv_obj_t* parent, const char* title, const char* desc) {
    return build(ui_row_between(parent, 16), title, desc);
}

lv_obj_t* setting_row_controls(lv_obj_t* row) { return lv_obj_get_child(row, 1); }
lv_obj_t* setting_row_title(lv_obj_t* row) { return lv_obj_get_child(lv_obj_get_child(row, 0), 0); }
lv_obj_t* setting_row_desc(lv_obj_t* row) {
    lv_obj_t* d = lv_obj_get_child(lv_obj_get_child(row, 0), 1);
    lv_obj_remove_flag(d, LV_OBJ_FLAG_HIDDEN);
    return d;
}
