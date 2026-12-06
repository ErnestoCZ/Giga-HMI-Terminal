#pragma once
// Bildschirmtastatur: einmal erzeugt, erscheint unten, sobald ein angemeldetes Textfeld
// fokussiert wird, und verschwindet bei OK/Abbrechen.
#include <lvgl.h>

void osk_attach(lv_obj_t* textarea);
