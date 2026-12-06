#pragma once
// WLAN: Netze suchen, verbinden, trennen. Ersetzt den alten WIFIManager.
// Achtung: WiFi.scanNetworks()/begin() blockieren einige Sekunden (loop-Thread).
#include "app_model.h"

namespace wifi_service {
void update();
void handle(const model::Command& cmd);
}
