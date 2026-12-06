#include "ui_port.h"

#include <Arduino.h>
#include <lvgl.h>
#include <mbed.h>

namespace ui_port {
namespace {
rtos::Thread s_thread(osPriorityNormal, 16 * 1024);
rtos::Mutex s_mutex;  // mbed-Mutex ist rekursiv
BuildFn s_build = nullptr;

void thread_main() {
    {
        Guard g;
        if (s_build) s_build();
    }
    for (;;) {
        uint32_t wait_ms;
        {
            Guard g;
            wait_ms = lv_timer_handler();
        }
        if (wait_ms < 2) wait_ms = 2;
        if (wait_ms > 10) wait_ms = 10;
        rtos::ThisThread::sleep_for(std::chrono::milliseconds(wait_ms));
    }
}
}  // namespace

void start(BuildFn build) {
    s_build = build;
    s_thread.start(mbed::callback(thread_main));
}

void lock() { s_mutex.lock(); }
void unlock() { s_mutex.unlock(); }

}  // namespace ui_port
