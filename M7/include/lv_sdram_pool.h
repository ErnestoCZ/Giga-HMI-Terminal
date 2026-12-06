#pragma once
// Speicherpool für LVGL im externen SDRAM (siehe LV_MEM_POOL_ALLOC in lv_conf.h).
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

void* lv_sdram_pool_alloc(size_t size);

#ifdef __cplusplus
}
#endif
