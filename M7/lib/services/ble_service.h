#pragma once
// Bluetooth-Central für den Environmental Sensing Service (ESS).
// Läuft im Arduino-loop(): begin() einmal, update() zyklisch, handle() für UI-Aufträge.
#include "app_model.h"

namespace ble_service {
void begin();
void update();
void handle(const model::Command& cmd);
}
