#include "Ultra/UltraEntry.h"
#include "Entry.h"
#include "Log.h"
#include "Panic.h"

void UltraEntry(struct ultra_boot_context* bootContext, uint32_t magic)
{
	if (!bootContext)
		HVPanic(HVPanicBadBoot, "UltraEntry bootContext is null!");

	LogInfo("UltraEntry: Early start");

	Entry();
}