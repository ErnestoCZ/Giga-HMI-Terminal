#pragma once
// Statuszeile oben: Bluetooth- und WLAN-Zustand, Laufzeit (aus dem Modell).
#include <lvgl.h>

lv_obj_t* status_bar_create(lv_obj_t* parent);

// Texte zu den Zuständen – auch von den Einstellungsseiten genutzt.
const char* ble_state_text(int32_t state);
const char* wifi_state_text(int32_t state);
