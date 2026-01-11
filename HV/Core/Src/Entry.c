#include "Entry.h"
#include "Log.h"
#include "Panic.h"

void Entry(void)
{
	LogInfo("Entry: Starting up");
    
    HVPanic(HVPanicBadBoot, "Not implemented");
}