#pragma once
// Verlaufskachel: Linie der letzten HISTORY_LEN Messungen für die in
// model::history_metric gewählte Größe, mit Min/Max/Durchschnitt/aktuell.
#include <lvgl.h>

lv_obj_t* history_chart_create(lv_obj_t* parent);
