#pragma once

#include "TUI/Widget.h"

/*
 * Shared single-line renderer for "<label> [ <value>     ]" widgets
 * (Selector, SpinBox). Highlights only the bracketed value field on focus,
 * keeping the aligned right border at (width - 1).
 */
static inline void tui_render_bracket_field(
    TUI_Widget* self,
    uint16_t* lineBuffer,
    uint8_t clipStartX,
    uint8_t clipEndX,
    uint8_t value_x,
    const char* label,
    const char* value_text,
    uint8_t normal_attr,
    uint8_t focused_attr,
    bool is_focused)
{
    if (self->width == 0 || value_x >= self->width)
    {
        return;
    }

    uint8_t abs_x = TUI_Widget_getAbsoluteX(self);
    uint8_t widgetEndX = (uint8_t)(abs_x + self->width - 1U);
    uint8_t start = (abs_x > clipStartX) ? abs_x : clipStartX;
    uint8_t end = (widgetEndX < clipEndX) ? widgetEndX : clipEndX;

    if (start > end)
    {
        return;
    }

    const char* label_ptr = label ? label : "";
    const char* val_ptr = value_text ? value_text : "";

    uint8_t label_len = 0;
    while (label_len < value_x && label_ptr[label_len] != '\0')
    {
        label_len++;
    }

    /* Inner value area spans [value_x + 2 .. width - 3], leaving "[ " and " ]" */
    uint8_t box_end_local = (uint8_t)(self->width - 1U);
    uint8_t max_val_len = (self->width > (uint16_t)value_x + 4U)
        ? (uint8_t)(self->width - value_x - 4U)
        : 0U;

    uint8_t val_len = 0;
    while (val_len < max_val_len && val_ptr[val_len] != '\0')
    {
        val_len++;
    }

    uint8_t label_attr = is_focused ? (uint8_t)(normal_attr | 0x08U) : normal_attr;
    uint8_t box_attr = is_focused ? focused_attr : (uint8_t)(normal_attr | 0x08U);
    uint16_t label_color = (uint16_t)label_attr << 8;
    uint16_t box_color = (uint16_t)box_attr << 8;

    for (uint8_t x = start; x <= end; x++)
    {
        uint8_t localX = (uint8_t)(x - abs_x);

        if (localX < value_x)
        {
            uint8_t ch = (localX < label_len) ? (uint8_t)label_ptr[localX] : ' ';
            lineBuffer[x] = (uint16_t)ch | label_color;
        }
        else
        {
            uint8_t ch = ' ';
            if (localX == value_x)
            {
                ch = '[';
            }
            else if (localX == box_end_local)
            {
                ch = ']';
            }
            else if (localX >= (uint8_t)(value_x + 2U))
            {
                uint8_t voff = (uint8_t)(localX - (uint8_t)(value_x + 2U));
                if (voff < val_len)
                {
                    ch = (uint8_t)val_ptr[voff];
                }
            }
            lineBuffer[x] = (uint16_t)ch | box_color;
        }
    }
}
