#include "ui_theme.h"

namespace theme {
namespace {
lv_style_t s_card, s_card_warn, s_pill, s_pill_checked, s_btn_accent, s_btn_outline, s_btn_danger, s_pressed, s_transparent;
bool s_ready = false;

void base_button(lv_style_t* s) {
    lv_style_init(s);
    lv_style_set_radius(s, RADIUS);
    lv_style_set_min_height(s, TOUCH_MIN);
    lv_style_set_pad_hor(s, 18);
    lv_style_set_pad_ver(s, 10);
    lv_style_set_bg_opa(s, LV_OPA_COVER);
    lv_style_set_border_width(s, 1);
    lv_style_set_text_font(s, &font_inter_14_sb);
    lv_style_set_layout(s, LV_LAYOUT_FLEX);
    lv_style_set_flex_main_place(s, LV_FLEX_ALIGN_CENTER);
    lv_style_set_flex_cross_place(s, LV_FLEX_ALIGN_CENTER);
    lv_style_set_flex_track_place(s, LV_FLEX_ALIGN_CENTER);
}
}  // namespace

void init(lv_display_t* disp) {
    if (s_ready) return;
    s_ready = true;

    // Dunkles Standard-Theme als Basis für Tastatur, Textfeld, Slider usw.
    lv_theme_t* th = lv_theme_default_init(disp, c(ACCENT), c(WARN), true, &font_inter_14);
    lv_display_set_theme(disp, th);

    lv_style_init(&s_transparent);
    lv_style_set_bg_opa(&s_transparent, LV_OPA_TRANSP);
    lv_style_set_border_width(&s_transparent, 0);
    lv_style_set_pad_all(&s_transparent, 0);
    lv_style_set_radius(&s_transparent, 0);

    lv_style_init(&s_card);
    lv_style_set_bg_color(&s_card, c(TILE));
    lv_style_set_bg_opa(&s_card, LV_OPA_COVER);
    lv_style_set_border_color(&s_card, c(BORDER));
    lv_style_set_border_width(&s_card, 1);
    lv_style_set_radius(&s_card, RADIUS);
    lv_style_set_pad_all(&s_card, PAD);
    lv_style_set_text_color(&s_card, c(INK));

    lv_style_init(&s_card_warn);
    lv_style_set_bg_color(&s_card_warn, c(TILE_WARN));
    lv_style_set_border_color(&s_card_warn, c(WARN));

    base_button(&s_pill);
    lv_style_set_bg_color(&s_pill, c(TILE));
    lv_style_set_border_color(&s_pill, c(BORDER));
    lv_style_set_text_color(&s_pill, c(INK));

    lv_style_init(&s_pill_checked);
    lv_style_set_bg_color(&s_pill_checked, c(ACCENT));
    lv_style_set_border_color(&s_pill_checked, c(ACCENT));
    lv_style_set_text_color(&s_pill_checked, c(ACCENT_INK));

    base_button(&s_btn_accent);
    lv_style_set_pad_hor(&s_btn_accent, 20);
    lv_style_set_bg_color(&s_btn_accent, c(ACCENT));
    lv_style_set_border_color(&s_btn_accent, c(ACCENT));
    lv_style_set_text_color(&s_btn_accent, c(ACCENT_INK));

    base_button(&s_btn_outline);
    lv_style_set_bg_color(&s_btn_outline, c(TILE));
    lv_style_set_border_color(&s_btn_outline, c(BORDER));
    lv_style_set_text_color(&s_btn_outline, c(INK));

    base_button(&s_btn_danger);
    lv_style_set_bg_opa(&s_btn_danger, LV_OPA_TRANSP);
    lv_style_set_border_color(&s_btn_danger, c(WARN));
    lv_style_set_text_color(&s_btn_danger, c(WARN));

    lv_style_init(&s_pressed);
    lv_style_set_opa(&s_pressed, LV_OPA_80);
}

lv_style_t* card() { return &s_card; }
lv_style_t* card_warn() { return &s_card_warn; }
lv_style_t* pill() { return &s_pill; }
lv_style_t* pill_checked() { return &s_pill_checked; }
lv_style_t* btn_accent() { return &s_btn_accent; }
lv_style_t* btn_outline() { return &s_btn_outline; }
lv_style_t* btn_danger() { return &s_btn_danger; }
lv_style_t* pressed() { return &s_pressed; }
lv_style_t* transparent() { return &s_transparent; }

}  // namespace theme
