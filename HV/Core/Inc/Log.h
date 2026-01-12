#pragma once

#include <stdarg.h>

enum LogSeverity
{
	LogSeverityInfo = 0,
	LogSeverityDebug,
	LogSeverityWarn,
	LogSeverityError,
	LogSeverityCritical,
};

void Log(enum LogSeverity severity, const char* message);
void LogFormattedV(enum LogSeverity severity, const char* format, va_list vlist);

static inline void LogInfo(const char* message)
{
	Log(LogSeverityInfo, message);
}
static inline void LogDebug(const char* message)
{
	Log(LogSeverityDebug, message);
}
static inline void LogWarn(const char* message)
{
	Log(LogSeverityWarn, message);
}
static inline void LogError(const char* message)
{
	Log(LogSeverityError, message);
}
static inline void LogCritical(const char* message)
{
	Log(LogSeverityCritical, message);
}

[[gnu::format(printf, 2, 3)]]
static inline void LogFormatted(enum LogSeverity severity, const char* format, ...)
{
	va_list vlist;
	va_start(vlist);
	LogFormattedV(severity, format, vlist);
	va_end(vlist);
}
[[gnu::format(printf, 1, 2)]]
static inline void LogInfoFormatted(const char* format, ...)
{
	va_list vlist;
	va_start(vlist);
	LogFormattedV(LogSeverityInfo, format, vlist);
	va_end(vlist);
}
static inline void LogInfoFormattedV(const char* format, va_list vlist)
{
	LogFormattedV(LogSeverityInfo, format, vlist);
}
[[gnu::format(printf, 1, 2)]]
static inline void LogDebugFormatted(const char* format, ...)
{
	va_list vlist;
	va_start(vlist);
	LogFormattedV(LogSeverityDebug, format, vlist);
	va_end(vlist);
}
static inline void LogDebugFormattedV(const char* format, va_list vlist)
{
	LogFormattedV(LogSeverityDebug, format, vlist);
}
[[gnu::format(printf, 1, 2)]]
static inline void LogWarnFormatted(const char* format, ...)
{
	va_list vlist;
	va_start(vlist);
	LogFormattedV(LogSeverityWarn, format, vlist);
	va_end(vlist);
}
static inline void LogWarnFormattedV(const char* format, va_list vlist)
{
	LogFormattedV(LogSeverityWarn, format, vlist);
}
[[gnu::format(printf, 1, 2)]]
static inline void LogErrorFormatted(const char* format, ...)
{
	va_list vlist;
	va_start(vlist);
	LogFormattedV(LogSeverityError, format, vlist);
	va_end(vlist);
}
static inline void LogErrorFormattedV(const char* format, va_list vlist)
{
	LogFormattedV(LogSeverityError, format, vlist);
}
[[gnu::format(printf, 1, 2)]]
static inline void LogCriticalFormatted(const char* format, ...)
{
	va_list vlist;
	va_start(vlist);
	LogFormattedV(LogSeverityCritical, format, vlist);
	va_end(vlist);
}
static inline void LogCriticalFormattedV(const char* format, va_list vlist)
{
	LogFormattedV(LogSeverityCritical, format, vlist);
}