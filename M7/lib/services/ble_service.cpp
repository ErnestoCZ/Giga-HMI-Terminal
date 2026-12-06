#include "ble_service.h"

#include <Arduino.h>
#include <ArduinoBLE.h>
#include <string.h>

#include "app_config.h"

namespace ble_service {
namespace {
enum class State { Idle, Scanning, Connected };

constexpr uint32_t SCAN_DURATION_MS = 4000;
constexpr uint32_t RECONNECT_DELAY_MS = 5000;
constexpr uint32_t RSSI_INTERVAL_MS = 5000;

State s_state = State::Idle;
bool s_auto_connect = false;   // nach Suche selbst verbinden
bool s_user_disconnected = false;
uint32_t s_scan_start = 0, s_last_attempt = 0, s_last_rssi = 0;

BLEDevice s_found[model::MAX_DEVICES];
model::DeviceEntry s_entries[model::MAX_DEVICES];
int s_found_count = 0;
BLEDevice s_peripheral;
char s_last_name[model::NAME_LEN] = "";

// ---- Dekodierung nach GATT-Spezifikation (Little Endian) -----------------
uint32_t le(const uint8_t* p, int n) {
    uint32_t v = 0;
    for (int i = n - 1; i >= 0; i--) v = (v << 8) | p[i];
    return v;
}

void on_temperature(BLEDevice, BLECharacteristic c) {
    if (c.valueLength() < 2) return;
    int16_t raw = (int16_t)le(c.value(), 2);
    if (raw != (int16_t)0x8000) model::publish_sample(METRIC_TEMPERATURE, raw);  // 0,01 °C = ×100
}
void on_humidity(BLEDevice, BLECharacteristic c) {
    if (c.valueLength() < 2) return;
    uint16_t raw = (uint16_t)le(c.value(), 2);
    if (raw != 0xFFFF) model::publish_sample(METRIC_HUMIDITY, raw);  // 0,01 % = ×100
}
void on_pressure(BLEDevice, BLECharacteristic c) {
    if (c.valueLength() < 4) return;
    uint32_t raw = le(c.value(), 4);
    if (raw != 0xFFFFFFFF) model::publish_sample(METRIC_PRESSURE, (int32_t)(raw / 10));  // 0,1 Pa → hPa ×100
}

void subscribe(const char* uuid, BLECharacteristicEventHandler handler) {
    BLECharacteristic c = s_peripheral.characteristic(uuid);
    if (!c) return;
    if (c.canSubscribe()) {
        c.setEventHandler(BLEUpdated, handler);
        c.subscribe();
    }
    if (c.canRead() && c.read()) handler(s_peripheral, c);  // Startwert sofort anzeigen
}

void start_scan(bool auto_connect) {
    if (s_state == State::Connected) return;
    s_auto_connect = auto_connect;
    s_found_count = 0;
    model::publish_devices(s_entries, 0);
    BLE.scanForUuid(BLE_ESS_UUID);
    s_scan_start = millis();
    s_last_attempt = s_scan_start;
    s_state = State::Scanning;
    model::publish_ble_state(BleState::Scanning);
}

void collect_scan_results() {
    BLEDevice d = BLE.available();
    while (d) {
        String addr = d.address();
        int idx = -1;
        for (int i = 0; i < s_found_count; i++)
            if (strcmp(s_entries[i].address, addr.c_str()) == 0) idx = i;
        if (idx < 0 && s_found_count < model::MAX_DEVICES) idx = s_found_count++;
        if (idx >= 0) {
            s_found[idx] = d;
            model::DeviceEntry& e = s_entries[idx];
            strncpy(e.name, d.localName().c_str(), sizeof e.name - 1);
            e.name[sizeof e.name - 1] = '\0';
            strncpy(e.address, addr.c_str(), sizeof e.address - 1);
            e.address[sizeof e.address - 1] = '\0';
            e.rssi = (int16_t)d.rssi();
            model::publish_devices(s_entries, s_found_count);
        }
        d = BLE.available();
    }
}

int preferred_device() {
    if (s_found_count == 0) return -1;
    for (int i = 0; i < s_found_count; i++)
        if (s_last_name[0] && strcmp(s_entries[i].name, s_last_name) == 0) return i;
    int best = 0;
    for (int i = 1; i < s_found_count; i++)
        if (s_entries[i].rssi > s_entries[best].rssi) best = i;
    return best;
}

void connect_to(int idx) {
    if (idx < 0 || idx >= s_found_count) return;
    BLE.stopScan();
    model::publish_ble_state(BleState::Connecting);
    s_peripheral = s_found[idx];
    s_last_attempt = millis();
    if (s_peripheral.connect() && s_peripheral.discoverService(BLE_ESS_UUID)) {
        strncpy(s_last_name, s_entries[idx].name, sizeof s_last_name - 1);
        s_user_disconnected = false;
        s_state = State::Connected;
        model::publish_connected_device(s_entries[idx].name, (int16_t)s_peripheral.rssi());
        model::publish_ble_state(BleState::Connected);
        subscribe(BLE_TEMPERATURE_CHAR, on_temperature);
        subscribe(BLE_HUMIDITY_CHAR, on_humidity);
        subscribe(BLE_PRESSURE_CHAR, on_pressure);
    } else {
        if (s_peripheral.connected()) s_peripheral.disconnect();
        s_state = State::Idle;
        model::publish_ble_state(BleState::Disconnected);
    }
}
}  // namespace

void begin() {
    if (!BLE.begin()) {
        Serial.println("BLE: Start fehlgeschlagen");
        return;
    }
    model::publish_ble_address(BLE.address().c_str());
    if (model::read_int(model::auto_reconnect)) start_scan(true);
}

void update() {
    BLE.poll();
    const uint32_t now = millis();
    switch (s_state) {
        case State::Scanning:
            collect_scan_results();
            if (now - s_scan_start >= SCAN_DURATION_MS) {
                BLE.stopScan();
                s_state = State::Idle;
                model::publish_ble_state(BleState::Disconnected);
                if (s_auto_connect) connect_to(preferred_device());
            }
            break;
        case State::Connected:
            if (!s_peripheral.connected()) {
                s_state = State::Idle;
                model::publish_ble_state(BleState::Disconnected);
                model::publish_devices(s_entries, s_found_count);
                s_last_attempt = now;
            } else if (now - s_last_rssi >= RSSI_INTERVAL_MS) {
                s_last_rssi = now;
                model::publish_rssi((int16_t)s_peripheral.rssi());
            }
            break;
        case State::Idle:
            if (!s_user_disconnected && model::read_int(model::auto_reconnect) &&
                now - s_last_attempt >= RECONNECT_DELAY_MS)
                start_scan(true);
            break;
    }
}

void handle(const model::Command& cmd) {
    switch (cmd.type) {
        case model::CommandType::BleScan:
            if (s_state != State::Connected) start_scan(false);
            break;
        case model::CommandType::BleConnect:
            if (s_state == State::Connected) s_peripheral.disconnect();
            if (s_state == State::Scanning) BLE.stopScan();
            s_state = State::Idle;
            connect_to(cmd.arg);
            break;
        case model::CommandType::BleDisconnect:
            s_user_disconnected = true;
            if (s_peripheral.connected()) s_peripheral.disconnect();
            s_state = State::Idle;
            model::publish_ble_state(BleState::Disconnected);
            model::publish_devices(s_entries, s_found_count);
            break;
        default:
            break;
    }
}
}  // namespace ble_service
