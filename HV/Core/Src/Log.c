#include "Log.h"

#include <stdio.h>

static const char* const s_SeverityStrings[] = {
	"Info",
	"Debug",
	"Warn",
	"Error",
	"Critical",
};

void Log(enum LogSeverity severity, const char* message)
{
	const char* severityStr = severity >= 0 && severity <= LogSeverityCritical ? s_SeverityStrings[severity] : "Unknown";
	printf("[%-8s]: %s\n", severityStr, message);
}

void LogFormattedV(enum LogSeverity severity, const char* format, va_list vlist)
{
	const char* severityStr = severity >= 0 && severity <= LogSeverityCritical ? s_SeverityStrings[severity] : "Unknown";
	va_list     vlist2;
	va_copy(vlist2, vlist);
	printf("[%-8s]: %Ls\n", severityStr, format, (va_list*) &vlist2);
	va_end(vlist2);
}