#pragma once
// Zentrales Datenmodell (LVGL-Subjects) zwischen Diensten (BLE, WLAN) und UI.
//
// Regeln:
//  * UI liest/bindet die Subjects direkt (läuft im UI-Thread).
//  * Dienste schreiben nur über publish_*() – die Funktionen holen sich den UI-Lock selbst.
//  * UI schickt Aufträge an Dienste nur über send(Command); Dienste holen sie mit poll().
#include <lvgl.h>
#include <stddef.h>
#include <stdint.h>

enum class BleState : int32_t { Disconnected = 0, Scanning, Connecting, Connected };
enum class WifiState : int32_t { Off = 0, Searching, Connecting, Connected, Error };
enum class Tab : int32_t { Live = 0, History, Settings };
enum class SettingsPage : int32_t { Bluetooth = 0, Wifi, Display, Alarms, System };
enum Metric : int32_t { METRIC_TEMPERATURE = 0, METRIC_HUMIDITY, METRIC_PRESSURE, METRIC_COUNT };

namespace model {

constexpr int HISTORY_LEN = 60;
constexpr int MAX_DEVICES = 6;
constexpr int MAX_NETWORKS = 8;
constexpr int NAME_LEN = 33;
constexpr int TEXT_LEN = 65;

struct DeviceEntry {
    char name[NAME_LEN];
    char address[18];
    int16_t rssi;
};

enum class CommandType : uint8_t { BleScan, BleConnect, BleDisconnect, WifiScan, WifiConnect, WifiDisconnect, Restart };

struct Command {
    CommandType type;
    int32_t arg;           // z. B. Geräte-Index
    char text[TEXT_LEN];   // z. B. SSID
    char text2[TEXT_LEN];  // z. B. Passwort
};

// ---- Subjects ------------------------------------------------------------
// Messwerte als Festkomma ×100 (°C, %, hPa).
extern lv_subject_t value[METRIC_COUNT];
extern lv_subject_t sample_tick;     // zählt bei jedem neuen Messwert hoch

extern lv_subject_t ble_state;       // BleState
extern lv_subject_t rssi;            // dBm
extern lv_subject_t device_name;     // String
extern lv_subject_t ble_address;     // String, eigene MAC
extern lv_subject_t devices_rev;     // ändert sich, wenn die Geräteliste neu ist

extern lv_subject_t wifi_state;      // WifiState
extern lv_subject_t wifi_ssid;       // String, gewähltes/verbundenes Netz
extern lv_subject_t networks_rev;

extern lv_subject_t tab;             // Tab
extern lv_subject_t settings_page;   // SettingsPage
extern lv_subject_t history_metric;  // Metric

extern lv_subject_t unit_fahrenheit; // 0/1
extern lv_subject_t brightness;      // 20…100 %
extern lv_subject_t dim_index;       // Index in DIM_TIMEOUTS_S
extern lv_subject_t auto_reconnect;  // 0/1
extern lv_subject_t alarm_enabled;   // 0/1
extern lv_subject_t temp_max;        // ×10 °C
extern lv_subject_t temp_min;        // ×10 °C
extern lv_subject_t hum_max;         // %
extern lv_subject_t uptime_s;

constexpr int DIM_OPTION_COUNT = 4;
extern const uint32_t DIM_TIMEOUTS_S[DIM_OPTION_COUNT];  // 0 = nie

// Einmal beim Start aufrufen (vor UI und Diensten).
void init();

// ---- Lesen im UI-Thread -------------------------------------------------
int history_count(Metric m);
int32_t history_at(Metric m, int i);  // 0 = ältester Wert
bool history_minmax(Metric m, int32_t& mn, int32_t& mx);
int32_t history_avg(Metric m);
int trend(Metric m);                  // -1 fallend, 0 stabil, 1 steigend
bool is_alarm(Metric m);              // aktueller Wert verletzt Grenzwert
bool connected();
int device_count();
const DeviceEntry& device(int i);
int network_count();
const char* network(int i);

// ---- Schreiben aus Diensten (beliebiger Thread) --------------------------
void publish_sample(Metric m, int32_t v);
void publish_ble_state(BleState s);
void publish_connected_device(const char* name, int16_t rssi);
void publish_rssi(int16_t rssi);
void publish_ble_address(const char* addr);
void publish_devices(const DeviceEntry* list, int n);
void publish_wifi_state(WifiState s, const char* ssid);
void publish_networks(const char* const* list, int n);
int32_t read_int(lv_subject_t& s);

// ---- Aufträge UI → Dienste ------------------------------------------------
void send(const Command& c);
void send(CommandType type, int32_t arg = 0, const char* text = nullptr, const char* text2 = nullptr);
bool poll(Command& out);

}  // namespace model
