#include "stepper.h"

#include "ui_widgets.h"

using namespace theme;

namespace {
struct StepCtx {
    lv_subject_t* value;
    int32_t step, min, max;
    StepperFormat fmt;
    lv_obj_t* label;
};

void render(StepCtx* s) {
    char buf[32];
    s->fmt(buf, sizeof buf, lv_subject_get_int(s->value));
    lv_label_set_text(s->label, buf);
}
void on_change(lv_observer_t* obs, lv_subject_t*) { render((StepCtx*)lv_observer_get_user_data(obs)); }
void on_delete(lv_event_t* e) { lv_free(lv_event_get_user_data(e)); }

void apply(StepCtx* s, int dir) {
    int32_t v = lv_subject_get_int(s->value) + dir * s->step;
    if (v < s->min) v = s->min;
    if (v > s->max) v = s->max;
    lv_subject_set_int(s->value, v);
}
void on_minus(lv_event_t* e) { apply((StepCtx*)lv_event_get_user_data(e), -1); }
void on_plus(lv_event_t* e) { apply((StepCtx*)lv_event_get_user_data(e), +1); }

lv_obj_t* square(lv_obj_t* parent, const char* txt, lv_event_cb_t cb, StepCtx* s) {
    lv_obj_t* b = ui_button(parent, txt, ButtonKind::Outline, cb, s);
    lv_obj_set_size(b, 44, 44);
    lv_obj_set_style_pad_all(b, 0, 0);
    lv_obj_set_style_text_font(ui_button_label(b), &font_inter_16_md, 0);
    return b;
}
}  // namespace

lv_obj_t* stepper_create(lv_obj_t* parent, lv_subject_t* value, int32_t step, int32_t min, int32_t max,
                         StepperFormat fmt) {
    StepCtx* s = (StepCtx*)lv_malloc_zeroed(sizeof(StepCtx));
    *s = {value, step, min, max, fmt, nullptr};
    lv_obj_t* box = ui_box(parent, LV_FLEX_FLOW_ROW, 8);
    lv_obj_set_width(box, LV_SIZE_CONTENT);
    lv_obj_set_flex_align(box, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_add_event_cb(box, on_delete, LV_EVENT_DELETE, s);
    lv_obj_set_user_data(box, s);

    square(box, "\xE2\x88\x92", on_minus, s);  // −
    s->label = ui_label(box, &font_inter_14, INK, "");
    lv_obj_set_width(s->label, 88);
    lv_obj_set_style_text_align(s->label, LV_TEXT_ALIGN_CENTER, 0);
    square(box, "+", on_plus, s);

    lv_subject_add_observer_obj(value, on_change, box, s);
    return box;
}

void stepper_watch(lv_obj_t* stepper, lv_subject_t* other) {
    lv_subject_add_observer_obj(other, on_change, stepper, lv_obj_get_user_data(stepper));
}
