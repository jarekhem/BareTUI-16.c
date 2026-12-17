#include "TUI/Widgets/Selector.h"
#include "TUI/Config.h"
#include "BracketField.h"

#include <stddef.h>

static void Selector_Render(TUI_Widget* self, uint16_t* lineBuffer, uint8_t y, uint8_t clipStartX, uint8_t clipEndX)
{
    TUI_ASSERT(self);
    (void)y;

    TUI_Widgets_Selector* sel = (TUI_Widgets_Selector*)self;
    const char* val_ptr = "?";
    if (sel->options && sel->option_count > 0 && sel->value_ref)
    {
        int idx = *(sel->value_ref);
        if (idx >= 0 && idx < sel->option_count && sel->options[idx])
        {
            val_ptr = sel->options[idx];
        }
    }

    tui_render_bracket_field(
        self, lineBuffer, clipStartX, clipEndX,
        sel->value_x, sel->label, val_ptr,
        sel->normal_attr, sel->focused_attr, sel->is_focused
    );
}

static void Selector_Step(TUI_Widgets_Selector* sel, int delta)
{
    if (!sel->value_ref || sel->option_count <= 0)
    {
        return;
    }

    int cur = *(sel->value_ref);
    if (cur < 0 || cur >= sel->option_count)
    {
        cur = 0;
    }
    else
    {
        cur = (cur + delta + sel->option_count) % sel->option_count;
    }

    *(sel->value_ref) = cur;
    TUI_Widget_invalidate(&sel->base);

    if (sel->on_change)
    {
        sel->on_change(sel->user_data, cur);
    }
}

static bool Selector_HandleEvent(TUI_Widget* self, const TUI_Event* event)
{
    TUI_ASSERT(self);
    TUI_ASSERT(event);

    TUI_Widgets_Selector* sel = (TUI_Widgets_Selector*)self;

    if (event->type == TUI_EVENT_FOCUS_GAIN || event->type == TUI_EVENT_FOCUS_LOST)
    {
        sel->is_focused = (event->type == TUI_EVENT_FOCUS_GAIN);
        TUI_Widget_invalidate(self);
        return true;
    }

    if (event->type == TUI_EVENT_KEY && sel->is_focused)
    {
        uint16_t key = event->key.keycode;
        uint8_t ascii = TUI_KEY_ASCII(key);

        if (key == TUI_KEY_ENTER || key == TUI_KEY_SPACE || key == TUI_KEY_PGDN ||
            ascii == ' ' || ascii == '\r' || ascii == '+' || ascii == '=')
        {
            Selector_Step(sel, 1);
            return true;
        }

        if (key == TUI_KEY_PGUP || ascii == '-')
        {
            Selector_Step(sel, -1);
            return true;
        }

        if (sel->arrow_keys)
        {
            if (key == TUI_KEY_RIGHT)
            {
                Selector_Step(sel, 1);
                return true;
            }
            if (key == TUI_KEY_LEFT)
            {
                Selector_Step(sel, -1);
                return true;
            }
        }
    }

    return false;
}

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
                               uint8_t focused_attr)
{
    TUI_ASSERT(sel);

    TUI_Widget_init(&sel->base, x, y, w, 1, true);
    sel->base.render = Selector_Render;
    sel->base.handle_event = Selector_HandleEvent;

    sel->label = label;
    sel->options = options;
    sel->option_count = option_count;
    sel->value_ref = value_ref;
    sel->value_x = value_x;
    sel->normal_attr = normal_attr;
    sel->focused_attr = focused_attr;
    sel->is_focused = false;
    sel->arrow_keys = false;
    sel->on_change = NULL;
    sel->user_data = NULL;
}

void TUI_Widgets_Selector_setArrowKeys(TUI_Widgets_Selector* sel, bool enabled)
{
    TUI_ASSERT(sel);
    sel->arrow_keys = enabled;
}

void TUI_Widgets_Selector_setOnChange(TUI_Widgets_Selector* sel,
                                      void (*on_change)(void* user_data, int new_value),
                                      void* user_data)
{
    TUI_ASSERT(sel);
    sel->on_change = on_change;
    sel->user_data = user_data;
}
