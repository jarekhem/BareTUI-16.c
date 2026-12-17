#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "TUI/Widget.h"

typedef struct TUI_Widgets_SpinBox
{
    TUI_Widget base; /* MUST be first! */
    const char* label;
    const char* unit;
    int* value_ref;
    int min_val;
    int max_val;
    int step;
    uint8_t value_x;
    uint8_t normal_attr;
    uint8_t focused_attr;
    bool is_focused;
    bool arrow_keys;
    void (*on_change)(void* user_data, int new_value);
    void* user_data;
} TUI_Widgets_SpinBox;

void TUI_Widgets_SpinBox_init(TUI_Widgets_SpinBox* sb,
                              uint8_t x,
                              uint8_t y,
                              uint8_t w,
                              uint8_t value_x,
                              const char* label,
                              const char* unit,
                              int* value_ref,
                              int min_val,
                              int max_val,
                              int step,
                              uint8_t normal_attr,
                              uint8_t focused_attr);

void TUI_Widgets_SpinBox_setArrowKeys(TUI_Widgets_SpinBox* sb, bool enabled);
void TUI_Widgets_SpinBox_setOnChange(TUI_Widgets_SpinBox* sb,
                                     void (*on_change)(void* user_data, int new_value),
                                     void* user_data);
