#include "Log.h"
#include <DebugCon.h>

void Log(enum LogSeverity severity, const char* message)
{
	switch (severity)
	{
	case LogSeverityInfo: DebugCon_WriteChars("[ Info ]: ", 10); break;
	case LogSeverityDebug: DebugCon_WriteChars("[ Debug ]: ", 11); break;
	case LogSeverityWarn: DebugCon_WriteChars("[ Warn ]: ", 10); break;
	case LogSeverityError: DebugCon_WriteChars("[ Error ]: ", 11); break;
	case LogSeverityCritical: DebugCon_WriteChars("[ Critical ]: ", 14); break;
	}
	size_t len = 0;
	while (message[len])
		++len;
	DebugCon_WriteChars(message, len);
	DebugCon_WriteChar('\n');
}