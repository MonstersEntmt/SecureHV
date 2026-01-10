#include "Ultra/UltraEntry.h"
#include "Build.h"
#include "Log.h"
#include "Panic.h"

#if BUILD_IS_ARCH_X86_64
	#include <arch/Features.h>
#endif

void UltraEntry(struct ultra_boot_context* bootContext, uint32_t magic)
{
#if BUILD_IS_ARCH_X86_64
	ArchDetectAndEnableFeatures();
#endif

	LogInfo("UltraEntry", "Hmm, does this work?");
	CPUHalt();
}