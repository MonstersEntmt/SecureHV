#pragma once

#include <stdarg.h>
#include <stddef.h>

struct __pprintf_put
{
	bool (*putc)(void* userdata, int ch);
	size_t (*puts)(void* userdata, const char* str, size_t count);
};

[[gnu::format(printf, 1, 2)]]
ssize_t printf(const char* restrict format, ...);
ssize_t vprintf(const char* restrict format, va_list vlist);

[[gnu::format(printf, 3, 4)]]
ssize_t snprintf(char* buf, size_t bufSize, const char* restrict format, ...);
ssize_t vsnprintf(char* buf, size_t bufSize, const char* restrict format, va_list vlist);

[[gnu::format(printf, 3, 4)]]
ssize_t pprintf(struct __pprintf_put put, void* userdata, const char* restrict format, ...);
ssize_t vpprintf(struct __pprintf_put put, void* userdata, const char* restrict format, va_list vlist);