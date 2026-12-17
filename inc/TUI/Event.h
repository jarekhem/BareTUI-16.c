#pragma once

#include <stdint.h>

/* Key definitions - 16-bit DOS format: (scancode << 8) | ascii */
#define TUI_KEY_NONE      0x0000
#define TUI_KEY_ESC       0x011B
#define TUI_KEY_BACKSPACE 0x0E08
#define TUI_KEY_TAB       0x0F09
#define TUI_KEY_ENTER     0x1C0D
#define TUI_KEY_SPACE     0x3920
#define TUI_KEY_F1        0x3B00
#define TUI_KEY_F2        0x3C00
#define TUI_KEY_F3        0x3D00
#define TUI_KEY_F4        0x3E00
#define TUI_KEY_F5        0x3F00
#define TUI_KEY_F6        0x4000
#define TUI_KEY_F7        0x4100
#define TUI_KEY_F8        0x4200
#define TUI_KEY_F9        0x4300
#define TUI_KEY_F10       0x4400
#define TUI_KEY_HOME      0x4700
#define TUI_KEY_UP        0x4800
#define TUI_KEY_PGUP      0x4900
#define TUI_KEY_LEFT      0x4B00
#define TUI_KEY_RIGHT     0x4D00
#define TUI_KEY_END       0x4F00
#define TUI_KEY_DOWN      0x5000
#define TUI_KEY_PGDN      0x5100
#define TUI_KEY_DEL       0x5300

#define TUI_KEY_ASCII(k)  ((uint8_t)((k) & 0xFF))

typedef enum {
    TUI_EVENT_NONE,
    TUI_EVENT_KEY,
    TUI_EVENT_TICK,
    TUI_EVENT_FOCUS_GAIN,
    TUI_EVENT_FOCUS_LOST
} TUI_EventType;

typedef struct {
    TUI_EventType type;
    union {
        struct {
            uint16_t keycode;
        } key;
        struct {
            uint32_t delta_ms;
        } tick;
    };
} TUI_Event;
