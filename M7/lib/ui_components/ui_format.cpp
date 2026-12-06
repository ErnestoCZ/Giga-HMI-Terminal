#include "ui_format.h"

#include <stdio.h>
#include <stdlib.h>

void fmt_fixed1(char* buf, size_t n, int32_t x100) {
    int32_t x10 = (x100 >= 0) ? (x100 + 5) / 10 : (x100 - 5) / 10;
    int32_t a = abs(x10);
    snprintf(buf, n, "%s%ld,%ld", x10 < 0 ? "-" : "", (long)(a / 10), (long)(a % 10));
}

int32_t metric_display_value(Metric m, int32_t x100, bool fahrenheit) {
    if (m == METRIC_TEMPERATURE && fahrenheit) return x100 * 9 / 5 + 3200;
    return x100;
}

void fmt_metric(char* buf, size_t n, Metric m, int32_t x100, bool fahrenheit) {
    fmt_fixed1(buf, n, metric_display_value(m, x100, fahrenheit));
}

const char* metric_unit(Metric m, bool fahrenheit) {
    switch (m) {
        case METRIC_TEMPERATURE: return fahrenheit ? "°F" : "°C";
        case METRIC_HUMIDITY: return "%";
        default: return "hPa";
    }
}

const char* metric_title(Metric m) {
    switch (m) {
        case METRIC_TEMPERATURE: return "Temperatur";
        case METRIC_HUMIDITY: return "Feuchte";
        default: return "Luftdruck";
    }
}

const char* trend_text(int trend) { return trend > 0 ? "steigend" : (trend < 0 ? "fallend" : "stabil"); }

void fmt_temp_x10(char* buf, size_t n, int32_t x10, bool fahrenheit) {
    char num[16];
    fmt_fixed1(num, sizeof num, metric_display_value(METRIC_TEMPERATURE, x10 * 10, fahrenheit));
    snprintf(buf, n, "%s %s", num, fahrenheit ? "°F" : "°C");
}

void fmt_uptime(char* buf, size_t n, uint32_t s) {
    snprintf(buf, n, "%02lu:%02lu:%02lu", (unsigned long)(s / 3600), (unsigned long)(s / 60 % 60), (unsigned long)(s % 60));
}
