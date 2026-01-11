#pragma once

enum LogSeverity
{
	LogSeverityInfo = 0,
	LogSeverityDebug,
	LogSeverityWarn,
	LogSeverityError,
	LogSeverityCritical,
};

void Log(enum LogSeverity severity, const char* message);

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