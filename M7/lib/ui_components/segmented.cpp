#include "segmented.h"

#include "ui_widgets.h"

static void on_click(lv_event_t* e) {
    lv_obj_t* btn = (lv_obj_t*)lv_event_get_current_target(e);
    lv_subject_t* sel = (lv_subject_t*)lv_event_get_user_data(e);
    lv_subject_set_int(sel, (int32_t)(intptr_t)lv_obj_get_user_data(btn));
}

lv_obj_t* segmented_create(lv_obj_t* parent, const char* const* labels, int count, lv_subject_t* selected,
                           lv_flex_flow_t flow) {
    lv_obj_t* group = ui_box(parent, flow, 6);
    if (flow == LV_FLEX_FLOW_ROW || flow == LV_FLEX_FLOW_ROW_WRAP) lv_obj_set_width(group, LV_SIZE_CONTENT);
    for (int i = 0; i < count; i++) {
        lv_obj_t* b = ui_button(group, labels[i], ButtonKind::Pill, on_click, selected);
        lv_obj_set_user_data(b, (void*)(intptr_t)i);
        lv_obj_bind_state_if_eq(b, selected, LV_STATE_CHECKED, i);
        if (flow == LV_FLEX_FLOW_COLUMN) {
            lv_obj_set_width(b, LV_PCT(100));
            lv_obj_set_style_flex_main_place(b, LV_FLEX_ALIGN_START, 0);
        }
    }
    return group;
}
