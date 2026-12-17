#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "TUI/Widget.h"

typedef struct TUI_Widgets_Selector
{
    TUI_Widget base; /* MUST be first! */
    const char* label;
    const char* const* options;
    int option_count;
    int* value_ref;
    uint8_t value_x;
    uint8_t normal_attr;
    uint8_t focused_attr;
    bool is_focused;
    bool arrow_keys;
    void (*on_change)(void* user_data, int new_value);
    void* user_data;
} TUI_Widgets_Selector;

void TUI_Widgets_Selector_init(TUI_Widgets_Selector* sel,
                               uint8_t x,
                               uint8_t y,
                               uint8_t w,
                               uint8_t value_x,
                               const char* label,
                               const char* const* options,
                               int option_count,
                               int* value_ref,
                               uint8_t normal_attr,
                               uint8_t focused_attr);

void TUI_Widgets_Selector_setArrowKeys(TUI_Widgets_Selector* sel, bool enabled);
void TUI_Widgets_Selector_setOnChange(TUI_Widgets_Selector* sel,
                                      void (*on_change)(void* user_data, int new_value),
                                      void* user_data);
