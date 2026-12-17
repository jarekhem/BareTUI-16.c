#pragma once

#ifdef TUI_USE_USER_CONFIG
#include "tui_user_config.h"
#endif

/*
 * Standard library abstraction macros.
 * By default these map to ISO C99 standard library facilities.
 * Freestanding/bare-metal targets can define -DTUI_USE_USER_CONFIG (providing
 * "tui_user_config.h") or pass compiler -D definitions to override them.
 */

#ifndef TUI_ASSERT
# ifdef TUI_NO_ASSERT
#  define TUI_ASSERT(expr) ((void)0)
# else
#  include <assert.h>
#  define TUI_ASSERT(expr) assert(expr)
# endif
#endif

#ifndef TUI_STRNLEN
# include <stddef.h>
# include <string.h>
static inline size_t tui_std_strnlen(const char* s, size_t max_len)
{
    const char* nul = (const char*)memchr(s, '\0', max_len);
    return (nul != NULL) ? (size_t)(nul - s) : max_len;
}
# define TUI_STRNLEN(s, max_len) tui_std_strnlen((s), (max_len))
#endif
