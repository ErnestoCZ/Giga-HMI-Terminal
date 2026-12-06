#include "display_service.h"

#include <Arduino_GigaDisplay.h>
#include <lvgl.h>

#include "app_model.h"

namespace display_service {
namespace {
GigaDisplayBacklight s_backlight;
constexpr int32_t DIMMED_PERCENT = 15;
int32_t s_applied = -1;

void apply() {
    int32_t target = lv_subject_get_int(&model::brightness);
    uint32_t timeout_s = model::DIM_TIMEOUTS_S[lv_subject_get_int(&model::dim_index)];
    if (timeout_s && lv_display_get_inactive_time(nullptr) > timeout_s * 1000 && target > DIMMED_PERCENT)
        target = DIMMED_PERCENT;
    if (target != s_applied) {
        s_backlight.set(target);
        s_applied = target;
    }
}

void on_change(lv_observer_t*, lv_subject_t*) { apply(); }
void on_timer(lv_timer_t*) { apply(); }
}  // namespace

void init() {
    s_backlight.begin();
    lv_subject_add_observer(&model::brightness, on_change, nullptr);
    lv_subject_add_observer(&model::dim_index, on_change, nullptr);
    lv_timer_create(on_timer, 250, nullptr);
}
}  // namespace display_service
