// Giga-HMI-Terminal (M7): Touch-GUI nach Entwurf B für Sensordaten per Bluetooth (ESS).
//
// Threads:
//  * UI-Thread (ui_port): LVGL, alle Seiten und Komponenten.
//  * loop(): Bluetooth- und WLAN-Dienst, Aufträge aus der UI (model::poll).
// Datenfluss: Dienste → model::publish_*() → Subjects → UI; UI → model::send() → Dienste.
#include <Arduino.h>
#include <Arduino_GigaDisplayTouch.h>
#include <Arduino_H7_Video.h>
#include <lvgl.h>

#include "app_model.h"
#include "ble_service.h"
#include "app_config.h"
#include "display_service.h"
#include "ui_pages.h"
#include "ui_port.h"
#include "wifi_service.h"

Arduino_H7_Video Display(DISPLAY_WIDTH, DISPLAY_HEIGHT, GigaDisplayShield);
Arduino_GigaDisplayTouch TouchDetector;

static void build_ui() {
    ui_root_create();
    display_service::init();
}

void setup() {
    Serial.begin(115200);
    if (Display.begin() != 0) return;
    if (!TouchDetector.begin()) return;
    model::init();
    ui_port::start(build_ui);
    ble_service::begin();
}

void loop() {
    model::Command cmd;
    while (model::poll(cmd)) {
        if (cmd.type == model::CommandType::Restart) NVIC_SystemReset();
        ble_service::handle(cmd);
        wifi_service::handle(cmd);
    }
    ble_service::update();
    wifi_service::update();
    delay(5);
}
