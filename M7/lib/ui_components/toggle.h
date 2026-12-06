#pragma once
// Schalter (lv_switch) im Theme-Stil, gebunden an ein int-Subject (0/1).
#include <lvgl.h>

lv_obj_t* toggle_create(lv_obj_t* parent, lv_subject_t* value);
