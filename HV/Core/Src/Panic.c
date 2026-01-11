#include "Panic.h"
#include "Log.h"

extern void CPUHalt(void);

void HVPanic(enum HVPanicReason reason, const char* message)
{
	LogCritical(message);

	while (true)
		CPUHalt();
}