#include "TUI/Widgets/SpinBox.h"
#include "TUI/Config.h"
#include "BracketField.h"

#include <stddef.h>

static void format_spinbox_value(char* out, size_t out_size, int value, const char* unit)
{
    char digits[12];
    size_t d = 0;
    size_t pos = 0;
    unsigned int uval;

    if (out_size == 0)
    {
        return;
    }

    if (value < 0)
    {
        if (pos + 1 < out_size)
        {
            out[pos++] = '-';
        }
        uval = (unsigned int)(-(value + 1)) + 1U;
    }
    else
    {
        uval = (unsigned int)value;
    }

    if (uval == 0U)
    {
        digits[d++] = '0';
    }
    else
    {
        while (uval > 0U && d < sizeof(digits))
        {
            digits[d++] = (char)('0' + (uval % 10U));
            uval /= 10U;
        }
    }

    while (d > 0 && pos + 1 < out_size)
    {
        out[pos++] = digits[--d];
    }

    if (unit)
    {
        while (*unit != '\0' && pos + 1 < out_size)
        {
            out[pos++] = *unit++;
        }
    }

    out[pos] = '\0';
}

static void SpinBox_Render(TUI_Widget* self, uint16_t* lineBuffer, uint8_t y, uint8_t clipStartX, uint8_t clipEndX)
{
    TUI_ASSERT(self);
    (void)y;

    TUI_Widgets_SpinBox* sb = (TUI_Widgets_SpinBox*)self;
    char val_buf[24];
    int cur = sb->value_ref ? *(sb->value_ref) : sb->min_val;
    format_spinbox_value(val_buf, sizeof(val_buf), cur, sb->unit);

    tui_render_bracket_field(
        self, lineBuffer, clipStartX, clipEndX,
        sb->value_x, sb->label, val_buf,
        sb->normal_attr, sb->focused_attr, sb->is_focused
    );
}

static void SpinBox_Step(TUI_Widgets_SpinBox* sb, int dir, bool wrap)
{
    if (!sb->value_ref || sb->max_val < sb->min_val)
    {
        return;
    }

    int step = (sb->step > 0) ? sb->step : 1;
    int cur = *(sb->value_ref);

    if (cur < sb->min_val || cur > sb->max_val)
    {
        cur = sb->min_val;
    }
    else if (dir > 0)
    {
        if (cur + step <= sb->max_val)
        {
            cur += step;
        }
        else
        {
            cur = wrap ? sb->min_val : sb->max_val;
        }
    }
    else
    {
        if (cur - step >= sb->min_val)
        {
            cur -= step;
        }
        else
        {
            cur = wrap ? sb->max_val : sb->min_val;
        }
    }

    *(sb->value_ref) = cur;
    TUI_Widget_invalidate(&sb->base);

    if (sb->on_change)
    {
        sb->on_change(sb->user_data, cur);
    }
}

static bool SpinBox_HandleEvent(TUI_Widget* self, const TUI_Event* event)
{
    TUI_ASSERT(self);
    TUI_ASSERT(event);

    TUI_Widgets_SpinBox* sb = (TUI_Widgets_SpinBox*)self;

    if (event->type == TUI_EVENT_FOCUS_GAIN || event->type == TUI_EVENT_FOCUS_LOST)
    {
        sb->is_focused = (event->type == TUI_EVENT_FOCUS_GAIN);
        TUI_Widget_invalidate(self);
        return true;
    }

    if (event->type == TUI_EVENT_KEY && sb->is_focused)
    {
        uint16_t key = event->key.keycode;
        uint8_t ascii = TUI_KEY_ASCII(key);

        if (key == TUI_KEY_ENTER || key == TUI_KEY_SPACE || ascii == ' ' || ascii == '\r')
        {
            SpinBox_Step(sb, 1, true);
            return true;
        }

        if (key == TUI_KEY_PGUP || ascii == '+' || ascii == '=')
        {
            SpinBox_Step(sb, 1, false);
            return true;
        }

        if (key == TUI_KEY_PGDN || ascii == '-')
        {
            SpinBox_Step(sb, -1, false);
            return true;
        }

        if (sb->arrow_keys)
        {
            if (key == TUI_KEY_RIGHT)
            {
                SpinBox_Step(sb, 1, false);
                return true;
            }
            if (key == TUI_KEY_LEFT)
            {
                SpinBox_Step(sb, -1, false);
                return true;
            }
        }
    }

    return false;
}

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
                              uint8_t focused_attr)
{
    TUI_ASSERT(sb);

    TUI_Widget_init(&sb->base, x, y, w, 1, true);
    sb->base.render = SpinBox_Render;
    sb->base.handle_event = SpinBox_HandleEvent;

    sb->label = label;
    sb->unit = unit;
    sb->value_ref = value_ref;
    sb->min_val = min_val;
    sb->max_val = max_val;
    sb->step = (step > 0) ? step : 1;
    sb->value_x = value_x;
    sb->normal_attr = normal_attr;
    sb->focused_attr = focused_attr;
    sb->is_focused = false;
    sb->arrow_keys = false;
    sb->on_change = NULL;
    sb->user_data = NULL;
}

void TUI_Widgets_SpinBox_setArrowKeys(TUI_Widgets_SpinBox* sb, bool enabled)
{
    TUI_ASSERT(sb);
    sb->arrow_keys = enabled;
}

void TUI_Widgets_SpinBox_setOnChange(TUI_Widgets_SpinBox* sb,
                                     void (*on_change)(void* user_data, int new_value),
                                     void* user_data)
{
    TUI_ASSERT(sb);
    sb->on_change = on_change;
    sb->user_data = user_data;
}
