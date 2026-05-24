#pragma once

#include <stdarg.h>

enum HVPanicReason
{
	HVPanicCPUException,
	HVPanicBadBoot,
	HVPanicInvalidState,
};

[[noreturn]] void HVPanic(enum HVPanicReason reason, const char* message);
[[noreturn]] void HVPanicFormattedV(enum HVPanicReason reason, const char* format, va_list vlist);

[[noreturn, gnu::format(printf, 2, 3)]] static inline void HVPanicFormatted(enum HVPanicReason reason, const char* format, ...)
{
	va_list vlist;
	va_start(vlist);
	HVPanicFormattedV(reason, format, vlist);
	va_end(vlist); // unreachable...
}