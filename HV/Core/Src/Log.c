#include "Log.h"

#include "Build.h"

#include <stdint.h>
#include <stdio.h>

static const char* const LOG_SEVERITY_STRS[] = {
	"Info",
	"Debug",
	"Warn",
	"Error",
	"Critical",
};

void LogInit()
{
}

void LogLock(void)
{
}

void LogUnlock(void)
{
}

#if BUILD_IS_CONFIG_DEBUG
extern void DebugCon_WriteChar(char c);
#endif

void* g_LogUserdata = nullptr;

bool logPutc(void* userdata, int ch)
{
#if BUILD_IS_CONFIG_DEBUG
	DebugCon_WriteChar((char) ch);
#endif
	return true;
}

void Log(enum LogSeverity severity, const char* id, const char* message)
{
	uint8_t processorID = 0;

	const char* severityStr = severity <= LogSeverityCritical ? LOG_SEVERITY_STRS[severity] : "Unknown";

	LogLock();
	printf("%-8s %8.8s (%02hhX): %s\n", severityStr, id, processorID, message);
	LogUnlock();
}