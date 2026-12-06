#include "app_model.h"

#include <mbed.h>
#include <string.h>

#include "ui_port.h"

namespace model {

lv_subject_t value[METRIC_COUNT];
lv_subject_t sample_tick;
lv_subject_t ble_state, rssi, device_name, ble_address, devices_rev;
lv_subject_t wifi_state, wifi_ssid, networks_rev;
lv_subject_t tab, settings_page, history_metric;
lv_subject_t unit_fahrenheit, brightness, dim_index, auto_reconnect;
lv_subject_t alarm_enabled, temp_max, temp_min, hum_max;
lv_subject_t uptime_s;

const uint32_t DIM_TIMEOUTS_S[DIM_OPTION_COUNT] = {30, 60, 300, 0};

namespace {
char s_dev_name[NAME_LEN], s_dev_name_prev[NAME_LEN];
char s_addr[18], s_addr_prev[18];
char s_ssid[TEXT_LEN], s_ssid_prev[TEXT_LEN];

struct History {
    int32_t data[HISTORY_LEN];
    int head = 0;   // nächste Schreibposition
    int count = 0;
} s_hist[METRIC_COUNT];

DeviceEntry s_devices[MAX_DEVICES];
int s_device_count = 0;
char s_networks[MAX_NETWORKS][TEXT_LEN];
int s_network_count = 0;

constexpr int CMD_QUEUE_LEN = 8;
Command s_cmds[CMD_QUEUE_LEN];
int s_cmd_head = 0, s_cmd_count = 0;
rtos::Mutex s_cmd_mutex;

void copy(char* dst, const char* src, size_t n) {
    if (!src) src = "";
    strncpy(dst, src, n - 1);
    dst[n - 1] = '\0';
}
void bump(lv_subject_t& s) { lv_subject_set_int(&s, lv_subject_get_int(&s) + 1); }
}  // namespace

void init() {
    ui_port::Guard g;
    for (int m = 0; m < METRIC_COUNT; m++) lv_subject_init_int(&value[m], 0);
    lv_subject_init_int(&sample_tick, 0);

    lv_subject_init_int(&ble_state, (int32_t)BleState::Disconnected);
    lv_subject_init_int(&rssi, 0);
    lv_subject_init_string(&device_name, s_dev_name, s_dev_name_prev, NAME_LEN, "kein Sensor");
    lv_subject_init_string(&ble_address, s_addr, s_addr_prev, sizeof(s_addr), "–");
    lv_subject_init_int(&devices_rev, 0);

    lv_subject_init_int(&wifi_state, (int32_t)WifiState::Off);
    lv_subject_init_string(&wifi_ssid, s_ssid, s_ssid_prev, TEXT_LEN, "");
    lv_subject_init_int(&networks_rev, 0);

    lv_subject_init_int(&tab, (int32_t)Tab::Live);
    lv_subject_init_int(&settings_page, (int32_t)SettingsPage::Bluetooth);
    lv_subject_init_int(&history_metric, METRIC_TEMPERATURE);

    lv_subject_init_int(&unit_fahrenheit, 0);
    lv_subject_init_int(&brightness, 80);
    lv_subject_init_int(&dim_index, 1);
    lv_subject_init_int(&auto_reconnect, 1);
    lv_subject_init_int(&alarm_enabled, 1);
    lv_subject_init_int(&temp_max, 260);
    lv_subject_init_int(&temp_min, 180);
    lv_subject_init_int(&hum_max, 60);
    lv_subject_init_int(&uptime_s, 0);
}

// ---- Lesen ---------------------------------------------------------------
int history_count(Metric m) { return s_hist[m].count; }

int32_t history_at(Metric m, int i) {
    const History& h = s_hist[m];
    int start = (h.head - h.count + HISTORY_LEN) % HISTORY_LEN;
    return h.data[(start + i) % HISTORY_LEN];
}

bool history_minmax(Metric m, int32_t& mn, int32_t& mx) {
    int n = history_count(m);
    if (n == 0) return false;
    mn = mx = history_at(m, 0);
    for (int i = 1; i < n; i++) {
        int32_t v = history_at(m, i);
        if (v < mn) mn = v;
        if (v > mx) mx = v;
    }
    return true;
}

int32_t history_avg(Metric m) {
    int n = history_count(m);
    if (n == 0) return 0;
    int64_t sum = 0;
    for (int i = 0; i < n; i++) sum += history_at(m, i);
    return (int32_t)(sum / n);
}

int trend(Metric m) {
    int n = history_count(m);
    if (n < 8) return 0;
    int32_t d = history_at(m, n - 1) - history_at(m, n - 8);
    const int32_t threshold = (m == METRIC_TEMPERATURE) ? 15 : (m == METRIC_HUMIDITY ? 60 : 30);
    return d > threshold ? 1 : (d < -threshold ? -1 : 0);
}

bool connected() { return lv_subject_get_int(&ble_state) == (int32_t)BleState::Connected; }

bool is_alarm(Metric m) {
    if (!lv_subject_get_int(&alarm_enabled) || !connected() || history_count(m) == 0) return false;
    int32_t v = lv_subject_get_int(&value[m]);
    if (m == METRIC_TEMPERATURE)
        return v > lv_subject_get_int(&temp_max) * 10 || v < lv_subject_get_int(&temp_min) * 10;
    if (m == METRIC_HUMIDITY) return v > lv_subject_get_int(&hum_max) * 100;
    return false;
}

int device_count() { return s_device_count; }
const DeviceEntry& device(int i) { return s_devices[i]; }
int network_count() { return s_network_count; }
const char* network(int i) { return s_networks[i]; }

// ---- Schreiben -----------------------------------------------------------
void publish_sample(Metric m, int32_t v) {
    ui_port::Guard g;
    History& h = s_hist[m];
    h.data[h.head] = v;
    h.head = (h.head + 1) % HISTORY_LEN;
    if (h.count < HISTORY_LEN) h.count++;
    lv_subject_set_int(&value[m], v);
    bump(sample_tick);
}

void publish_ble_state(BleState s) {
    ui_port::Guard g;
    lv_subject_set_int(&ble_state, (int32_t)s);
}

void publish_connected_device(const char* name, int16_t r) {
    ui_port::Guard g;
    lv_subject_copy_string(&device_name, name && *name ? name : "unbenannt");
    lv_subject_set_int(&rssi, r);
    bump(devices_rev);  // Buttons „Verbinden/Trennen“ aktualisieren
}

void publish_rssi(int16_t r) {
    ui_port::Guard g;
    lv_subject_set_int(&rssi, r);
}

void publish_ble_address(const char* addr) {
    ui_port::Guard g;
    lv_subject_copy_string(&ble_address, addr);
}

void publish_devices(const DeviceEntry* list, int n) {
    ui_port::Guard g;
    s_device_count = n > MAX_DEVICES ? MAX_DEVICES : n;
    for (int i = 0; i < s_device_count; i++) s_devices[i] = list[i];
    bump(devices_rev);
}

void publish_wifi_state(WifiState s, const char* ssid) {
    ui_port::Guard g;
    if (ssid) lv_subject_copy_string(&wifi_ssid, ssid);
    lv_subject_set_int(&wifi_state, (int32_t)s);
}

void publish_networks(const char* const* list, int n) {
    ui_port::Guard g;
    s_network_count = n > MAX_NETWORKS ? MAX_NETWORKS : n;
    for (int i = 0; i < s_network_count; i++) copy(s_networks[i], list[i], TEXT_LEN);
    bump(networks_rev);
}

int32_t read_int(lv_subject_t& s) {
    ui_port::Guard g;
    return lv_subject_get_int(&s);
}

// ---- Aufträge --------------------------------------------------------------
void send(const Command& c) {
    s_cmd_mutex.lock();
    if (s_cmd_count < CMD_QUEUE_LEN) {
        s_cmds[(s_cmd_head + s_cmd_count) % CMD_QUEUE_LEN] = c;
        s_cmd_count++;
    }
    s_cmd_mutex.unlock();
}

void send(CommandType type, int32_t arg, const char* text, const char* text2) {
    Command c{};
    c.type = type;
    c.arg = arg;
    copy(c.text, text, TEXT_LEN);
    copy(c.text2, text2, TEXT_LEN);
    send(c);
}

bool poll(Command& out) {
    s_cmd_mutex.lock();
    bool ok = s_cmd_count > 0;
    if (ok) {
        out = s_cmds[s_cmd_head];
        s_cmd_head = (s_cmd_head + 1) % CMD_QUEUE_LEN;
        s_cmd_count--;
    }
    s_cmd_mutex.unlock();
    return ok;
}

}  // namespace model
