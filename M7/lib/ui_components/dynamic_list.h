#pragma once
// Liste mit Einträgen aus einer Datenquelle (Geräte, WLAN-Netze), je Zeile Titel,
// Detail und optional ein Aktions-Button. Baut sich neu auf, wenn ein Trigger-Subject sich ändert.
#include <lvgl.h>
#include <stddef.h>

struct DynamicListSource {
    int (*count)();
    void (*title)(int i, char* buf, size_t n);
    void (*detail)(int i, char* buf, size_t n);     // optional
    const char* (*action_text)(int i);              // optional, nullptr = kein Button
    bool (*action_primary)(int i);                  // optional, true = Akzent-Button
    void (*on_action)(int i);
    const char* (*empty_text)();                    // Text, wenn count() == 0
};

// src muss so lange leben wie die Liste (z. B. static const).
lv_obj_t* dynamic_list_create(lv_obj_t* parent, const DynamicListSource* src, lv_subject_t* const* triggers,
                              int trigger_count);
