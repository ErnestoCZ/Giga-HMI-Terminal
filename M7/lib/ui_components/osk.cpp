#include "osk.h"

#include "ui_theme.h"

static lv_obj_t* s_kb = nullptr;

static void hide(lv_event_t*) {
    if (!s_kb) return;
    lv_keyboard_set_textarea(s_kb, nullptr);
    lv_obj_add_flag(s_kb, LV_OBJ_FLAG_HIDDEN);
}

static void on_ta_event(lv_event_t* e) {
    lv_obj_t* ta = (lv_obj_t*)lv_event_get_target(e);
    if (lv_event_get_code(e) == LV_EVENT_FOCUSED) {
        lv_keyboard_set_textarea(s_kb, ta);
        lv_obj_remove_flag(s_kb, LV_OBJ_FLAG_HIDDEN);
        lv_obj_scroll_to_view_recursive(ta, LV_ANIM_ON);
    } else {
        hide(e);
    }
}

static void ensure_keyboard() {
    if (s_kb) return;
    s_kb = lv_keyboard_create(lv_layer_top());
    lv_obj_set_size(s_kb, LV_PCT(100), LV_PCT(45));
    lv_obj_align(s_kb, LV_ALIGN_BOTTOM_MID, 0, 0);
    // Montserrat enthält die Tastatur-Symbole (Rücktaste, OK …).
    lv_obj_set_style_text_font(s_kb, &lv_font_montserrat_20, LV_PART_ITEMS);
    lv_obj_set_style_bg_color(s_kb, theme::c(theme::BG), 0);
    lv_obj_add_event_cb(s_kb, hide, LV_EVENT_READY, nullptr);
    lv_obj_add_event_cb(s_kb, hide, LV_EVENT_CANCEL, nullptr);
    lv_obj_add_flag(s_kb, LV_OBJ_FLAG_HIDDEN);
}

void osk_attach(lv_obj_t* ta) {
    ensure_keyboard();
    lv_obj_add_event_cb(ta, on_ta_event, LV_EVENT_FOCUSED, nullptr);
    lv_obj_add_event_cb(ta, on_ta_event, LV_EVENT_DEFOCUSED, nullptr);
}
