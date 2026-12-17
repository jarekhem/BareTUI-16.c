#pragma once

#include <stddef.h>

#ifdef NDEBUG
# define TUI_ASSERT(expr) ((void)0)
#else
# ifndef __FILENAME__
#  define __FILENAME__ __FILE__
# endif
extern void __attribute__((noreturn)) __assert_func(const char* file, int line);
# define TUI_ASSERT(expr) ((expr) ? (void)0 : __assert_func(__FILENAME__, __LINE__))
#endif

extern size_t strnlen(const char* s, size_t max_len);
#define TUI_STRNLEN(s, max_len) strnlen((s), (max_len))
