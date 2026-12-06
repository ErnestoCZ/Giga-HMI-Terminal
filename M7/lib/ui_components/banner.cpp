#include "banner.h"

#include "ui_widgets.h"

using namespace theme;

lv_obj_t* banner_create(lv_obj_t* parent, const char* text, const char* button_text, lv_event_cb_t on_click,
                        void* user_data) {
    lv_obj_t* b = ui_row_between(parent, 12);
    lv_obj_add_style(b, theme::card(), 0);
    lv_obj_add_style(b, theme::card_warn(), 0);
    lv_obj_set_style_pad_hor(b, 16, 0);
    lv_obj_set_style_pad_ver(b, 10, 0);
    ui_label(b, &font_inter_14, INK, text);
    ui_button(b, button_text, ButtonKind::Accent, on_click, user_data);
    return b;
}
