#pragma once
// Zahlenwahl − Wert + für ein int-Subject mit Schrittweite und Grenzen.
#include <lvgl.h>
#include <stddef.h>

using StepperFormat = void (*)(char* buf, size_t n, int32_t value);

lv_obj_t* stepper_create(lv_obj_t* parent, lv_subject_t* value, int32_t step, int32_t min, int32_t max,
                         StepperFormat fmt);
// Anzeige zusätzlich bei Änderung eines anderen Subjects neu formatieren (z. B. °C/°F).
void stepper_watch(lv_obj_t* stepper, lv_subject_t* other);
