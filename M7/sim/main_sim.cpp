// GUI auf dem PC: SDL-Fenster statt Display-Shield, Testdaten statt BLE/WLAN.
// Aufruf: program                          -> Fenster
//         program --shot <datei.bmp> [tab] -> Bild speichern und beenden (tab 0..2)
#include <SDL2/SDL.h>
#include <lvgl.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "app_config.h"
#include "app_model.h"
#include "ui_pages.h"
#include "ui_port.h"

static void fake_sample(int i) {
    model::publish_sample(METRIC_TEMPERATURE, 2250 + (int32_t)(150 * sin(i / 8.0)));
    model::publish_sample(METRIC_HUMIDITY, 4800 + (int32_t)(500 * cos(i / 10.0)));
    model::publish_sample(METRIC_PRESSURE, 101300 + (int32_t)(80 * sin(i / 15.0)));
}

static void fake_connect(const char* name) {
    model::publish_connected_device(name, -58);
    model::publish_ble_state(BleState::Connected);
}

// Spielt die Dienste nach: beantwortet Aufträge der UI.
static void fake_services() {
    static const model::DeviceEntry DEV[] = {{"SensorNode", "AA:BB:CC:00:00:01", -58},
                                             {"Testgeraet", "AA:BB:CC:00:00:02", -81}};
    static const char* const NETS[] = {"Heimnetz", "Gastnetz"};
    model::Command c;
    while (model::poll(c)) {
        switch (c.type) {
            case model::CommandType::BleScan: model::publish_devices(DEV, 2); break;
            case model::CommandType::BleConnect:
                fake_connect(c.arg >= 0 && c.arg < 2 ? DEV[c.arg].name : "SensorNode");
                break;
            case model::CommandType::BleDisconnect: model::publish_ble_state(BleState::Disconnected); break;
            case model::CommandType::WifiScan: model::publish_networks(NETS, 2); break;
            case model::CommandType::WifiConnect: model::publish_wifi_state(WifiState::Connected, c.text); break;
            case model::CommandType::WifiDisconnect: model::publish_wifi_state(WifiState::Off, ""); break;
            case model::CommandType::Restart: exit(0);
        }
    }
}

static int save_bmp(const char* path) {
    // Eigener Puffer: ein Vollbild (768 KB) passt nicht in den LVGL-Pool (512 KB).
    static uint8_t mem[DISPLAY_WIDTH * DISPLAY_HEIGHT * 2 + 64];
    static lv_draw_buf_t buf;
    lv_draw_buf_t* b = &buf;
    if (lv_draw_buf_init(b, DISPLAY_WIDTH, DISPLAY_HEIGHT, LV_COLOR_FORMAT_RGB565, 0, mem, sizeof(mem)) != LV_RESULT_OK)
        return 1;
    if (lv_snapshot_take_to_draw_buf(lv_screen_active(), LV_COLOR_FORMAT_RGB565, b) != LV_RESULT_OK) return 1;
    SDL_Surface* s = SDL_CreateRGBSurfaceWithFormatFrom(b->data, b->header.w, b->header.h, 16, b->header.stride,
                                                        SDL_PIXELFORMAT_RGB565);
    int r = s ? SDL_SaveBMP(s, path) : 1;
    SDL_FreeSurface(s);
    return r == 0 ? 0 : 1;
}

int main(int argc, char** argv) {
    const char* shot = argc > 2 && !strcmp(argv[1], "--shot") ? argv[2] : nullptr;
    lv_init();
    lv_display_t* disp = lv_sdl_window_create(DISPLAY_WIDTH, DISPLAY_HEIGHT);
    lv_sdl_window_set_title(disp, "Giga-HMI Simulator");
    lv_sdl_mouse_create();
    lv_sdl_keyboard_create();

    model::init();
    ui_port::start(ui_root_create);
    int n = 0;
    for (; n < 30; n++) fake_sample(n);
    fake_connect("SensorNode");
    if (shot && argc > 3) lv_subject_set_int(&model::tab, atoi(argv[3]));

    uint32_t last = SDL_GetTicks(), start = last;
    for (;;) {
        uint32_t wait;
        {
            ui_port::Guard g;
            wait = lv_timer_handler();
        }
        fake_services();
        uint32_t now = SDL_GetTicks();
        if (now - last >= 1000) {
            last = now;
            if (model::connected()) fake_sample(n++);
        }
        if (shot && now - start > 1500) return save_bmp(shot);
        SDL_Delay(wait > 10 ? 10 : (wait < 2 ? 2 : wait));
    }
}
