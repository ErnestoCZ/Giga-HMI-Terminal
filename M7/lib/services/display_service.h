#pragma once
// Hintergrundbeleuchtung: folgt model::brightness und dimmt nach model::dim_index
// ohne Berührung. Läuft im UI-Thread (LVGL-Timer), daher im build()-Callback starten.
namespace display_service {
void init();
}
