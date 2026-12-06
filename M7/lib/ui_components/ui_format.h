#pragma once
// Zahlen- und Einheitenformatierung (deutsches Komma, °C/°F).
#include <stddef.h>
#include <stdint.h>

#include "app_model.h"

// Festkomma ×100 → "21,5" (eine Nachkommastelle).
void fmt_fixed1(char* buf, size_t n, int32_t x100);
// Messwert in Anzeigeeinheit (Temperatur ggf. in °F umgerechnet).
int32_t metric_display_value(Metric m, int32_t x100, bool fahrenheit);
void fmt_metric(char* buf, size_t n, Metric m, int32_t x100, bool fahrenheit);
const char* metric_unit(Metric m, bool fahrenheit);
const char* metric_title(Metric m);
const char* trend_text(int trend);
// Temperatur-Grenzwert ×10 °C → "26,0 °C" bzw. "°F".
void fmt_temp_x10(char* buf, size_t n, int32_t x10, bool fahrenheit);
void fmt_uptime(char* buf, size_t n, uint32_t seconds);
