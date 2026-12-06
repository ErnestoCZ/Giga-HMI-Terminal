#pragma once
// Hinweisleiste (Warnfarbe) mit Text und Button, z. B. „Kein Sensor verbunden“.
#include <lvgl.h>

lv_obj_t* banner_create(lv_obj_t* parent, const char* text, const char* button_text, lv_event_cb_t on_click,
                        void* user_data = nullptr);
