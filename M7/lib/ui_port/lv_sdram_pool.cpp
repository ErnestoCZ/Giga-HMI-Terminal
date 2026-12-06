#include "lv_sdram_pool.h"

#include <SDRAM.h>

// Wird von lv_init() einmal aufgerufen. SDRAM.begin() hat Arduino_H7_Video::begin() schon erledigt.
extern "C" void* lv_sdram_pool_alloc(size_t size) { return SDRAM.malloc(size); }
