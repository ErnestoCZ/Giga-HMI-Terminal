// PC-Variante von lib/ui_port: gleiche Schnittstelle (ui_port.h), andere Umsetzung.
#include "ui_port.h"

#include <stdlib.h>

#include <mutex>

#include "lv_sdram_pool.h"

extern "C" void* lv_sdram_pool_alloc(size_t size) { return malloc(size); }

namespace ui_port {
static std::recursive_mutex s_mutex;
void start(BuildFn build) {  // SDL will im Haupt-Thread laufen: kein eigener Thread
    Guard g;
    build();
}
void lock() { s_mutex.lock(); }
void unlock() { s_mutex.unlock(); }
}  // namespace ui_port
