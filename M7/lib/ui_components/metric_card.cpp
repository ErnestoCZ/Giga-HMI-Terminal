#include "metric_card.h"

#include <stdio.h>
#include <string.h>

#include "ui_format.h"
#include "ui_widgets.h"

using namespace theme;

namespace {
struct CardCtx {
    MetricCardConfig cfg;
    lv_obj_t* card;
    lv_obj_t* header;   // "Temperatur · stabil"
    lv_obj_t* trend;    // nur Balken-Layout (rechts im Kopf)
    lv_obj_t* value;
    lv_obj_t* unit;
    lv_obj_t* scale;    // lv_arc oder lv_bar
    lv_obj_t* footer;   // min/max (+ Alarmgrenze)
    lv_obj_t* badge;
};

void refresh(CardCtx* c) {
    const Metric m = c->cfg.metric;
    const bool f = lv_subject_get_int(&model::unit_fahrenheit);
    const bool live = model::connected() && model::history_count(m) > 0;
    const int32_t v = lv_subject_get_int(&model::value[m]);
    char buf[96], a[16], b[16];

    if (live) fmt_metric(buf, sizeof buf, m, v, f);
    else snprintf(buf, sizeof buf, "--");
    lv_label_set_text(c->value, buf);
    lv_label_set_text(c->unit, metric_unit(m, f));

    const char* tr = live ? trend_text(model::trend(m)) : "--";
    if (c->trend) {
        lv_label_set_text(c->trend, tr);
    } else {
        snprintf(buf, sizeof buf, "%s · %s", metric_title(m), tr);
        lv_label_set_text(c->header, buf);
    }

    int32_t mn, mx;
    if (live && model::history_minmax(m, mn, mx)) {
        fmt_metric(a, sizeof a, m, mn, f);
        fmt_metric(b, sizeof b, m, mx, f);
        snprintf(buf, sizeof buf, "min %s · max %s", a, b);
    } else {
        snprintf(buf, sizeof buf, "--");
    }
    if (m == METRIC_TEMPERATURE && c->cfg.layout == MetricCardLayout::Ring) {
        size_t len = strlen(buf);
        if (lv_subject_get_int(&model::alarm_enabled)) {
            fmt_temp_x10(a, sizeof a, lv_subject_get_int(&model::temp_min), f);
            fmt_temp_x10(b, sizeof b, lv_subject_get_int(&model::temp_max), f);
            snprintf(buf + len, sizeof buf - len, " · Alarm %s – %s", a, b);
        } else {
            snprintf(buf + len, sizeof buf - len, " · Alarm aus");
        }
    }
    lv_label_set_text(c->footer, buf);

    int32_t clamped = v < c->cfg.scale_min ? c->cfg.scale_min : (v > c->cfg.scale_max ? c->cfg.scale_max : v);
    if (!live) clamped = c->cfg.scale_min;
    if (c->cfg.layout == MetricCardLayout::Ring) lv_arc_set_value(c->scale, clamped);
    else lv_bar_set_value(c->scale, clamped, LV_ANIM_OFF);

    const bool alarm = model::is_alarm(m);
    if (alarm) lv_obj_add_state(c->card, LV_STATE_USER_1);
    else lv_obj_remove_state(c->card, LV_STATE_USER_1);
    lv_obj_set_style_text_color(c->value, theme::c(alarm ? WARN : INK), 0);
    if (alarm) lv_obj_remove_flag(c->badge, LV_OBJ_FLAG_HIDDEN);
    else lv_obj_add_flag(c->badge, LV_OBJ_FLAG_HIDDEN);
}

void on_change(lv_observer_t* obs, lv_subject_t*) { refresh((CardCtx*)lv_observer_get_user_data(obs)); }
void on_delete(lv_event_t* e) { lv_free(lv_event_get_user_data(e)); }

lv_obj_t* make_badge(lv_obj_t* card) {
    lv_obj_t* badge = ui_label(card, &font_inter_12, WARN_INK, "Alarm");
    lv_obj_add_flag(badge, LV_OBJ_FLAG_IGNORE_LAYOUT);
    lv_obj_align(badge, LV_ALIGN_TOP_RIGHT, 0, 0);
    lv_obj_set_style_bg_color(badge, theme::c(WARN), 0);
    lv_obj_set_style_bg_opa(badge, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(badge, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_pad_hor(badge, 8, 0);
    lv_obj_set_style_pad_ver(badge, 3, 0);
    lv_obj_add_flag(badge, LV_OBJ_FLAG_HIDDEN);
    return badge;
}

void build_ring(CardCtx* c) {
    lv_obj_set_flex_align(c->card, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    c->header = ui_label(c->card, &font_inter_12, MUTED, "");

    lv_obj_t* arc = lv_arc_create(c->card);
    lv_obj_set_size(arc, 200, 200);
    lv_arc_set_rotation(arc, 270);
    lv_arc_set_bg_angles(arc, 0, 360);
    lv_arc_set_range(arc, c->cfg.scale_min, c->cfg.scale_max);
    lv_obj_remove_flag(arc, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_width(arc, 14, LV_PART_MAIN);
    lv_obj_set_style_arc_color(arc, theme::c(BORDER), LV_PART_MAIN);
    lv_obj_set_style_arc_width(arc, 14, LV_PART_INDICATOR);
    lv_obj_set_style_arc_color(arc, theme::c(ACCENT), LV_PART_INDICATOR);
    lv_obj_set_style_arc_rounded(arc, true, LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(arc, LV_OPA_TRANSP, LV_PART_KNOB);
    lv_obj_set_style_pad_all(arc, 0, LV_PART_KNOB);
    c->scale = arc;

    lv_obj_t* center = ui_box(arc, LV_FLEX_FLOW_COLUMN, 0);
    lv_obj_set_width(center, LV_SIZE_CONTENT);
    lv_obj_set_flex_align(center, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_center(center);
    c->value = ui_label(center, &font_grotesk_48_b, INK, "--");
    c->unit = ui_label(center, &font_inter_16_md, MUTED, "");

    c->footer = ui_label(c->card, &font_inter_12, MUTED, "");
    c->trend = nullptr;
}

void build_bar(CardCtx* c) {
    lv_obj_set_flex_align(c->card, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
    lv_obj_set_style_pad_hor(c->card, 18, 0);
    lv_obj_t* head = ui_row_between(c->card, 8);
    c->header = ui_label(head, &font_inter_12, MUTED, metric_title(c->cfg.metric));
    c->trend = ui_label(head, &font_inter_12, MUTED, "");

    lv_obj_t* row = ui_box(c->card, LV_FLEX_FLOW_ROW, 6);
    lv_obj_set_flex_align(row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_END);
    c->value = ui_label(row, &font_grotesk_40_b, INK, "--");
    c->unit = ui_label(row, &font_inter_16_md, MUTED, "");
    lv_obj_set_style_pad_bottom(c->unit, 6, 0);

    lv_obj_t* bar = lv_bar_create(c->card);
    lv_obj_set_size(bar, LV_PCT(100), 6);
    lv_bar_set_range(bar, c->cfg.scale_min, c->cfg.scale_max);
    lv_obj_set_style_bg_color(bar, theme::c(BORDER), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(bar, theme::c(ACCENT), LV_PART_INDICATOR);
    lv_obj_set_style_radius(bar, 3, LV_PART_MAIN);
    lv_obj_set_style_radius(bar, 3, LV_PART_INDICATOR);
    c->scale = bar;

    c->footer = ui_label(c->card, &font_inter_12, MUTED, "");
}
}  // namespace

lv_obj_t* metric_card_create(lv_obj_t* parent, const MetricCardConfig& cfg) {
    CardCtx* c = (CardCtx*)lv_malloc_zeroed(sizeof(CardCtx));
    c->cfg = cfg;
    c->card = ui_card(parent);
    lv_obj_add_style(c->card, theme::card_warn(), LV_STATE_USER_1);
    lv_obj_add_event_cb(c->card, on_delete, LV_EVENT_DELETE, c);

    if (cfg.layout == MetricCardLayout::Ring) build_ring(c);
    else build_bar(c);
    c->badge = make_badge(c->card);

    lv_subject_t* deps[] = {&model::sample_tick, &model::ble_state, &model::unit_fahrenheit, &model::alarm_enabled,
                            &model::temp_max, &model::temp_min, &model::hum_max};
    for (lv_subject_t* s : deps) lv_subject_add_observer_obj(s, on_change, c->card, c);
    return c->card;
}
