#include "Panic.h"
#include "Log.h"

void HVPanic(enum HVPanicReason reason, const char* format, ...)
{
    LogCritical("PANIC", "PANIC!!!");
	while (true)
		CPUHalt();
}