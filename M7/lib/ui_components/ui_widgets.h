#pragma once
// Grundbausteine: Container, Text, Buttons. Alle Komponenten bauen darauf auf.
#include <lvgl.h>

#include "ui_theme.h"

// Container ohne eigenen Stil; flex in der gewünschten Richtung.
lv_obj_t* ui_box(lv_obj_t* parent, lv_flex_flow_t flow, int32_t gap);
// Wie ui_box, aber Inhalte links/rechts verteilt und vertikal zentriert.
lv_obj_t* ui_row_between(lv_obj_t* parent, int32_t gap);
// Kachel im Theme-Stil (Spalte).
lv_obj_t* ui_card(lv_obj_t* parent);

lv_obj_t* ui_label(lv_obj_t* parent, const lv_font_t* font, uint32_t color, const char* text);

enum class ButtonKind { Accent, Outline, Danger, Pill };
lv_obj_t* ui_button(lv_obj_t* parent, const char* text, ButtonKind kind, lv_event_cb_t on_click = nullptr,
                    void* user_data = nullptr);
// Text-Label eines mit ui_button erzeugten Buttons.
lv_obj_t* ui_button_label(lv_obj_t* btn);

// Kleiner Helfer: Objekt füllt den Restplatz in Flex-Richtung.
void ui_grow(lv_obj_t* obj, uint8_t grow = 1);
