#pragma once

enum LogSeverity
{
	LogSeverityInfo,
	LogSeverityDebug,
	LogSeverityWarn,
	LogSeverityError,
	LogSeverityCritical
};

void LogInit();

void Log(enum LogSeverity severity, const char* id, const char* message);

static inline void LogInfo(const char* id, const char* message)
{
	Log(LogSeverityInfo, id, message);
}
static inline void LogDebug(const char* id, const char* message)
{
	Log(LogSeverityDebug, id, message);
}
static inline void LogWarn(const char* id, const char* message)
{
	Log(LogSeverityWarn, id, message);
}
static inline void LogError(const char* id, const char* message)
{
	Log(LogSeverityError, id, message);
}
static inline void LogCritical(const char* id, const char* message)
{
	Log(LogSeverityCritical, id, message);
}