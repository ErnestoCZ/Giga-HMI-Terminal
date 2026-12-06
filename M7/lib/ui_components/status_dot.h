#pragma once
// Farbiger Punkt, dessen Farbe einem int-Subject (Zustand) folgt.
#include <lvgl.h>

// colors[state] = Farbe; Zustände außerhalb 0…count-1 nutzen colors[0].
// colors muss so lange leben wie der Punkt (z. B. static const).
lv_obj_t* status_dot_create(lv_obj_t* parent, lv_subject_t* state, const uint32_t* colors, int count);
