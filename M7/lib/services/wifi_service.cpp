#include "wifi_service.h"

#include <Arduino.h>
#include <WiFi.h>
#include <string.h>

namespace wifi_service {
namespace {
constexpr int CONNECT_ATTEMPTS = 3;
constexpr uint32_t CHECK_INTERVAL_MS = 5000;
bool s_connected = false;
uint32_t s_last_check = 0;

void scan() {
    model::publish_wifi_state(WifiState::Searching, nullptr);
    int n = WiFi.scanNetworks();
    static char names[model::MAX_NETWORKS][model::TEXT_LEN];
    const char* list[model::MAX_NETWORKS];
    int count = 0;
    for (int i = 0; i < n && count < model::MAX_NETWORKS; i++) {
        const char* ssid = WiFi.SSID(i);
        if (!ssid || !ssid[0]) continue;
        bool dup = false;
        for (int k = 0; k < count; k++) dup |= strcmp(names[k], ssid) == 0;
        if (dup) continue;
        strncpy(names[count], ssid, model::TEXT_LEN - 1);
        names[count][model::TEXT_LEN - 1] = '\0';
        list[count] = names[count];
        count++;
    }
    model::publish_networks(list, count);
    model::publish_wifi_state(s_connected ? WifiState::Connected : WifiState::Off, nullptr);
}

void connect(const char* ssid, const char* password) {
    model::publish_wifi_state(WifiState::Connecting, ssid);
    int status = WL_IDLE_STATUS;
    for (int i = 0; i < CONNECT_ATTEMPTS && status != WL_CONNECTED; i++) status = WiFi.begin(ssid, password);
    s_connected = status == WL_CONNECTED;
    model::publish_wifi_state(s_connected ? WifiState::Connected : WifiState::Error, ssid);
}
}  // namespace

void update() {
    uint32_t now = millis();
    if (!s_connected || now - s_last_check < CHECK_INTERVAL_MS) return;
    s_last_check = now;
    if (WiFi.status() != WL_CONNECTED) {
        s_connected = false;
        model::publish_wifi_state(WifiState::Off, nullptr);
    }
}

void handle(const model::Command& cmd) {
    switch (cmd.type) {
        case model::CommandType::WifiScan: scan(); break;
        case model::CommandType::WifiConnect: connect(cmd.text, cmd.text2); break;
        case model::CommandType::WifiDisconnect:
            WiFi.disconnect();
            s_connected = false;
            model::publish_wifi_state(WifiState::Off, nullptr);
            break;
        default: break;
    }
}
}  // namespace wifi_service
