#pragma once
// Kachel für einen Messwert: Titel + Trend, großer Wert, Einheit, Skala (Ring oder Balken),
// Min/Max der letzten Messungen, Alarm-Markierung. Hängt sich selbst an das Modell.
#include <lvgl.h>

#include "app_model.h"

enum class MetricCardLayout { Ring, Bar };

struct MetricCardConfig {
    Metric metric;
    MetricCardLayout layout;
    int32_t scale_min;  // ×100, in °C/%/hPa
    int32_t scale_max;  // ×100
};

lv_obj_t* metric_card_create(lv_obj_t* parent, const MetricCardConfig& cfg);
