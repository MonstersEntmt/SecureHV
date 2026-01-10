#pragma once

#include <stdarg.h>
#include <stddef.h>

typedef bool (*__pprintf_putc)(void* userdata, int ch);

[[gnu::format(printf, 1, 2)]]
ssize_t printf(const char* restrict format, ...);
ssize_t vprintf(const char* restrict format, va_list vlist);
[[gnu::format(printf, 3, 4)]]
ssize_t snprintf(char* buf, size_t bufSize, const char* restrict format, ...);
ssize_t vsnprintf(char* buf, size_t bufSize, const char* restrict format, va_list vlist);
[[gnu::format(printf, 3, 4)]]
ssize_t pprintf(__pprintf_putc putc, void* userdata, const char* restrict format, ...);
ssize_t vpprintf(__pprintf_putc putc, void* userdata, const char* restrict format, va_list vlist);