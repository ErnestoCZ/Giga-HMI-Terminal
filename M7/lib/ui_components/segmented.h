#pragma once
// Auswahlgruppe (Pills): genau ein Eintrag aktiv, gebunden an ein int-Subject (Index).
// Wiederverwendet für Einstellungs-Navigation, Verlauf-Auswahl, Dimmen, Einheit.
#include <lvgl.h>

// labels muss so lange leben wie die Gruppe (z. B. static const).
lv_obj_t* segmented_create(lv_obj_t* parent, const char* const* labels, int count, lv_subject_t* selected,
                           lv_flex_flow_t flow = LV_FLEX_FLOW_ROW);
