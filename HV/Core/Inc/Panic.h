#pragma once

// #include <stdarg.h>

enum HVPanicReason
{
	HVPanicCPUException,
	HVPanicBadBoot
};

[[noreturn]] void HVPanic(enum HVPanicReason reason, const char* message);
// [[noreturn]] void HVPanicFormatted(enum HVPanicReason reason, const char* format, ...);
// [[noreturn]] void HVPanicFormattedV(enum HVPanicReason reason, const char* format, va_list vlist);