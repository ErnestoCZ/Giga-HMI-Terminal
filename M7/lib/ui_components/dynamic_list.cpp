#include "dynamic_list.h"

#include "setting_row.h"
#include "ui_widgets.h"

using namespace theme;

namespace {
struct ListCtx {
    const DynamicListSource* src;
    lv_obj_t* list;
    bool pending;
};

void on_action(lv_event_t* e) {
    lv_obj_t* btn = (lv_obj_t*)lv_event_get_current_target(e);
    const DynamicListSource* src = (const DynamicListSource*)lv_event_get_user_data(e);
    src->on_action((int)(intptr_t)lv_obj_get_user_data(btn));
}

void rebuild(void* p) {
    ListCtx* c = (ListCtx*)p;
    c->pending = false;
    lv_obj_clean(c->list);
    const int n = c->src->count();
    if (n == 0) {
        lv_obj_t* row = setting_row_create(c->list, c->src->empty_text ? c->src->empty_text() : "", nullptr);
        lv_obj_set_style_text_color(setting_row_title(row), theme::c(MUTED), 0);
        lv_obj_set_style_text_font(setting_row_title(row), &font_inter_14, 0);
        return;
    }
    char title[80], detail[80];
    for (int i = 0; i < n; i++) {
        c->src->title(i, title, sizeof title);
        detail[0] = '\0';
        if (c->src->detail) c->src->detail(i, detail, sizeof detail);
        lv_obj_t* row = setting_row_create(c->list, title, detail[0] ? detail : nullptr);
        const char* act = c->src->action_text ? c->src->action_text(i) : nullptr;
        if (act) {
            bool primary = c->src->action_primary ? c->src->action_primary(i) : true;
            lv_obj_t* b = ui_button(setting_row_controls(row), act, primary ? ButtonKind::Accent : ButtonKind::Outline,
                                    on_action, (void*)c->src);
            lv_obj_set_user_data(b, (void*)(intptr_t)i);
        }
    }
}

// Neu aufbauen erst im nächsten Timer-Durchlauf: ein Klick in der Liste kann den
// Trigger auslösen, und der Button darf nicht in seinem eigenen Event gelöscht werden.
void on_trigger(lv_observer_t* obs, lv_subject_t*) {
    ListCtx* c = (ListCtx*)lv_observer_get_user_data(obs);
    if (c->pending) return;
    c->pending = true;
    lv_async_call(rebuild, c);
}

void on_delete(lv_event_t* e) {
    ListCtx* c = (ListCtx*)lv_event_get_user_data(e);
    lv_async_call_cancel(rebuild, c);
    lv_free(c);
}
}  // namespace

lv_obj_t* dynamic_list_create(lv_obj_t* parent, const DynamicListSource* src, lv_subject_t* const* triggers,
                              int trigger_count) {
    ListCtx* c = (ListCtx*)lv_malloc_zeroed(sizeof(ListCtx));
    c->src = src;
    c->list = ui_box(parent, LV_FLEX_FLOW_COLUMN, 8);
    lv_obj_add_event_cb(c->list, on_delete, LV_EVENT_DELETE, c);
    for (int i = 0; i < trigger_count; i++) lv_subject_add_observer_obj(triggers[i], on_trigger, c->list, c);
    return c->list;
}
