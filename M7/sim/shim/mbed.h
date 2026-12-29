#pragma once
// PC-Ersatz für mbed: nur rtos::Mutex.
#include <mutex>
namespace rtos {
using Mutex = std::recursive_mutex;
}
