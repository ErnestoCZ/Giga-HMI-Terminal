#pragma once
// Design-Tokens und Styles aus Entwurf B „Nacht“ (Design-Canvas, Seite „Entwürfe“).
// Farben/Abstände nur hier ändern – alle Komponenten nutzen diese Werte.
#include <lvgl.h>

#include "fonts.h"

namespace theme {

// Farben
constexpr uint32_t BG = 0x0E141A;
constexpr uint32_t TILE = 0x18212B;
constexpr uint32_t TILE_WARN = 0x3A2A12;
constexpr uint32_t BORDER = 0x2A3642;
constexpr uint32_t ACCENT = 0x2DD4BF;
constexpr uint32_t ACCENT_INK = 0x06231F;
constexpr uint32_t INK = 0xE8EDF2;
constexpr uint32_t MUTED = 0x9AA8B6;
constexpr uint32_t WARN = 0xFBBF24;
constexpr uint32_t WARN_INK = 0x1A1205;
constexpr uint32_t OK = 0x4ADE80;
constexpr uint32_t SWITCH_OFF = 0x475563;
constexpr uint32_t DOT_OFF = 0x64748B;

// Maße
constexpr int32_t RADIUS = 14;
constexpr int32_t GAP = 12;
constexpr int32_t PAD = 16;
constexpr int32_t TOUCH_MIN = 44;  // Mindesthöhe für Touch-Ziele
constexpr int32_t RAIL_WIDTH = 104;  // Entwurf: 96, breiter für „Einstellungen“

inline lv_color_t c(uint32_t hex) { return lv_color_hex(hex); }

// Muss im UI-Thread nach lv_init() einmal aufgerufen werden.
void init(lv_display_t* disp);

// Fertige Styles
lv_style_t* card();          // Kachel: TILE, Rahmen, Radius
lv_style_t* card_warn();     // Kachel im Alarmzustand
lv_style_t* pill();          // Auswahl-Button (aus)
lv_style_t* pill_checked();  // Auswahl-Button (an)
lv_style_t* btn_accent();
lv_style_t* btn_outline();
lv_style_t* btn_danger();
lv_style_t* pressed();       // leichtes Abdunkeln beim Drücken
lv_style_t* transparent();   // Container ohne Hintergrund/Rahmen/Padding

}  // namespace theme
