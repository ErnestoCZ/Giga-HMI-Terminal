#pragma once

#define DISPLAY_WIDTH 800
#define DISPLAY_HEIGHT 480

// Wird in Einstellungen › System angezeigt.
#define FIRMWARE_VERSION "dev"

// Bluetooth Environmental Sensing Service (ESS) und Characteristics.
#define BLE_ESS_UUID "181a"
#define BLE_TEMPERATURE_CHAR "2a6e"   // sint16, 0,01 °C
#define BLE_HUMIDITY_CHAR "2a6f"      // uint16, 0,01 %
#define BLE_PRESSURE_CHAR "2a6d"      // uint32, 0,1 Pa
