#pragma once
// Eigener Thread für LVGL plus Mutex.
// Alles, was LVGL-Objekte oder Subjects anfasst, muss im UI-Thread laufen
// (LVGL-Callbacks) oder den Lock halten (Guard). Der Mutex ist rekursiv.

namespace ui_port {

using BuildFn = void (*)();

// Startet den UI-Thread: ruft build() einmal unter Lock auf, danach lv_timer_handler().
void start(BuildFn build);

void lock();
void unlock();

struct Guard {
    Guard() { lock(); }
    ~Guard() { unlock(); }
    Guard(const Guard&) = delete;
    Guard& operator=(const Guard&) = delete;
};

}  // namespace ui_port
