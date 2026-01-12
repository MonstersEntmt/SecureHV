#include "Ultra/UltraEntry.h"
#include "Entry.h"
#include "Log.h"
#include "Panic.h"
#include "Ultra/UltraProtocol.h"
#include <ArchEntry.h>

void UltraEntry(struct ultra_boot_context* bootContext, uint32_t magic)
{
	if (!bootContext)
		HVPanic(HVPanicBadBoot, "UltraEntry bootContext is null!");
	if (magic != ULTRA_MAGIC)
		HVPanic(HVPanicBadBoot, "UltraEntry magic is not valid!");

	ArchDetectAndEnableFeatures();

	LogInfoFormatted(
		"UltraEntry: %hhu.%hhu, %u attributes",
		bootContext->protocol_major,
		bootContext->protocol_minor,
		bootContext->attribute_count);

	Entry();
}