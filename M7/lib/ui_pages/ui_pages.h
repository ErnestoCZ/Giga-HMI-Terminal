#pragma once
// Seiten von Entwurf B. Jede Seite ist ein Container, der sich selbst über
// model::tab ein-/ausblendet; Einstellungs-Bereiche analog über model::settings_page.
#include <lvgl.h>

// Baut den ganzen Bildschirm (Seitenleiste, Statuszeile, Seiten). Im UI-Thread aufrufen.
void ui_root_create();

lv_obj_t* page_live_create(lv_obj_t* parent);
lv_obj_t* page_history_create(lv_obj_t* parent);
lv_obj_t* page_settings_create(lv_obj_t* parent);

// Einstellungs-Bereiche
lv_obj_t* settings_bluetooth_create(lv_obj_t* parent);
lv_obj_t* settings_wifi_create(lv_obj_t* parent);
lv_obj_t* settings_display_create(lv_obj_t* parent);
lv_obj_t* settings_alarms_create(lv_obj_t* parent);
lv_obj_t* settings_system_create(lv_obj_t* parent);

// Hilfe: Container füllt den Platz und ist nur sichtbar, wenn subject == value.
lv_obj_t* page_container(lv_obj_t* parent, lv_subject_t* subject, int32_t value, bool scrollable);
