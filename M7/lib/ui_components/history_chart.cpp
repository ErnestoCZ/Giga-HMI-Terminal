#include "history_chart.h"

#include <stdio.h>

#include "app_model.h"
#include "ui_format.h"
#include "ui_widgets.h"

using namespace theme;

namespace {
struct ChartCtx {
    lv_obj_t* chart;
    lv_chart_series_t* series;
    lv_obj_t* max_lbl;
    lv_obj_t* min_lbl;
    lv_obj_t* now_lbl;
};

void refresh(ChartCtx* c) {
    const Metric m = (Metric)lv_subject_get_int(&model::history_metric);
    const bool f = lv_subject_get_int(&model::unit_fahrenheit);
    const int n = model::history_count(m);
    const char* u = metric_unit(m, f);
    char a[16], b[16], buf[64];

    lv_chart_set_point_count(c->chart, model::HISTORY_LEN);
    int32_t* ys = lv_chart_get_series_y_array(c->chart, c->series);
    const int offset = model::HISTORY_LEN - n;  // ältere Plätze leer lassen
    for (int i = 0; i < model::HISTORY_LEN; i++)
        ys[i] = (i < offset) ? LV_CHART_POINT_NONE : metric_display_value(m, model::history_at(m, i - offset), f);

    int32_t mn, mx;
    if (model::history_minmax(m, mn, mx)) {
        mn = metric_display_value(m, mn, f);
        mx = metric_display_value(m, mx, f);
        int32_t pad = (mx - mn) / 10 + 10;
        lv_chart_set_axis_range(c->chart, LV_CHART_AXIS_PRIMARY_Y, mn - pad, mx + pad);
        fmt_fixed1(a, sizeof a, mx);
        snprintf(buf, sizeof buf, "max %s %s", a, u);
        lv_label_set_text(c->max_lbl, buf);
        fmt_fixed1(a, sizeof a, mn);
        snprintf(buf, sizeof buf, "min %s %s", a, u);
        lv_label_set_text(c->min_lbl, buf);
        fmt_metric(a, sizeof a, m, model::history_avg(m), f);
        fmt_metric(b, sizeof b, m, model::history_at(m, n - 1), f);
        snprintf(buf, sizeof buf, "Ø %s %s · jetzt %s %s", a, u, b, u);
        lv_label_set_text(c->now_lbl, buf);
    } else {
        lv_label_set_text(c->max_lbl, "max --");
        lv_label_set_text(c->min_lbl, "min --");
        lv_label_set_text(c->now_lbl, "noch keine Messwerte");
    }
    lv_chart_refresh(c->chart);
}

void on_change(lv_observer_t* obs, lv_subject_t*) { refresh((ChartCtx*)lv_observer_get_user_data(obs)); }
void on_delete(lv_event_t* e) { lv_free(lv_event_get_user_data(e)); }
}  // namespace

lv_obj_t* history_chart_create(lv_obj_t* parent) {
    ChartCtx* c = (ChartCtx*)lv_malloc_zeroed(sizeof(ChartCtx));
    lv_obj_t* card = ui_card(parent);
    lv_obj_set_width(card, LV_PCT(100));
    lv_obj_add_event_cb(card, on_delete, LV_EVENT_DELETE, c);

    lv_obj_t* top = ui_row_between(card, 8);
    c->max_lbl = ui_label(top, &font_inter_12, MUTED, "");
    ui_label(top, &font_inter_12, MUTED, "letzte 60 Messungen");

    c->chart = lv_chart_create(card);
    lv_obj_set_width(c->chart, LV_PCT(100));
    ui_grow(c->chart);
    lv_chart_set_type(c->chart, LV_CHART_TYPE_LINE);
    lv_chart_set_div_line_count(c->chart, 4, 0);
    lv_obj_set_style_bg_opa(c->chart, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(c->chart, 0, 0);
    lv_obj_set_style_pad_all(c->chart, 0, 0);
    lv_obj_set_style_line_color(c->chart, theme::c(BORDER), LV_PART_MAIN);
    lv_obj_set_style_line_width(c->chart, 3, LV_PART_ITEMS);
    lv_obj_set_style_width(c->chart, 0, LV_PART_INDICATOR);   // keine Punkte
    lv_obj_set_style_height(c->chart, 0, LV_PART_INDICATOR);
    c->series = lv_chart_add_series(c->chart, theme::c(ACCENT), LV_CHART_AXIS_PRIMARY_Y);

    lv_obj_t* bottom = ui_row_between(card, 8);
    c->min_lbl = ui_label(bottom, &font_inter_12, MUTED, "");
    c->now_lbl = ui_label(bottom, &font_inter_12, INK, "");

    lv_subject_t* deps[] = {&model::sample_tick, &model::history_metric, &model::unit_fahrenheit};
    for (lv_subject_t* s : deps) lv_subject_add_observer_obj(s, on_change, card, c);
    return card;
}
