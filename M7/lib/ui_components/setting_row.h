#pragma once
// Einstellungszeile: links Titel + Beschreibung, rechts beliebige Bedienelemente
// (einfach als Kinder von setting_row_controls() anlegen).
#include <lvgl.h>

lv_obj_t* setting_row_create(lv_obj_t* parent, const char* title, const char* desc);
lv_obj_t* setting_row_controls(lv_obj_t* row);  // Container rechts
lv_obj_t* setting_row_desc(lv_obj_t* row);      // Beschreibung (zum Binden)
lv_obj_t* setting_row_title(lv_obj_t* row);

// Kopfzeile eines Einstellungsbereichs (ohne Kachel), gleiche Struktur.
lv_obj_t* setting_header_create(lv_obj_t* parent, const char* title, const char* desc);
