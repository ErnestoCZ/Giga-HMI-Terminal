#pragma once
// Seitenleiste mit Marke und Symbol-Buttons (Entwurf B), gebunden an ein int-Subject.
#include <lvgl.h>

struct NavItem {
    const char* symbol;  // LV_SYMBOL_* (Montserrat 20)
    const char* label;
};

lv_obj_t* nav_rail_create(lv_obj_t* parent, const char* brand, const NavItem* items, int count, lv_subject_t* selected);
