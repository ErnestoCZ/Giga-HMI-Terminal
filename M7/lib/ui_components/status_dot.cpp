#include "status_dot.h"

struct DotCtx {
    const uint32_t* colors;
    int count;
};

static void on_state(lv_observer_t* obs, lv_subject_t* subj) {
    DotCtx* ctx = (DotCtx*)lv_observer_get_user_data(obs);
    int32_t s = lv_subject_get_int(subj);
    uint32_t col = (s >= 0 && s < ctx->count) ? ctx->colors[s] : ctx->colors[0];
    lv_obj_set_style_bg_color(lv_observer_get_target_obj(obs), lv_color_hex(col), 0);
}

static void on_delete(lv_event_t* e) { lv_free(lv_event_get_user_data(e)); }

lv_obj_t* status_dot_create(lv_obj_t* parent, lv_subject_t* state, const uint32_t* colors, int count) {
    lv_obj_t* dot = lv_obj_create(parent);
    lv_obj_remove_style_all(dot);
    lv_obj_set_size(dot, 10, 10);
    lv_obj_set_style_radius(dot, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_opa(dot, LV_OPA_COVER, 0);
    DotCtx* ctx = (DotCtx*)lv_malloc(sizeof(DotCtx));
    ctx->colors = colors;
    ctx->count = count;
    lv_obj_add_event_cb(dot, on_delete, LV_EVENT_DELETE, ctx);
    lv_subject_add_observer_obj(state, on_state, dot, ctx);
    return dot;
}
