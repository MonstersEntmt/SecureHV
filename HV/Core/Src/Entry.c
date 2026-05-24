#include "Entry.h"
#include "Log.h"
#include "Memory/PMM.h"
#include "Panic.h"

struct EntryParams* g_EntryParams = nullptr;

void Entry(void)
{
	if (!g_EntryParams)
		HVPanic(HVPanicBadBoot, "Entry: Expected g_EntryParams to point to entry parameters");

	LogInfo("Entry: Starting up");

	PMMInit(g_EntryParams->MemoryMapCount, g_EntryParams->MemoryMap);
	// PMMReclaim();

	struct PMMMemoryStats stats;
	PMMGetMemoryStats(&stats);
	LogInfoFormatted(
		"PMM:\n"
		"  Address   %p\n"
		"  Footprint %zu pages (%zu bytes)\n"
		"  Last Usable Address   %p\n"
		"  Last Physical Address %p\n"
		"  Pages Taken %zu (%zu bytes)\n"
		"  Pages Free  %zu (%zu bytes)\n"
		"  Alloc Calls %zu\n"
		"  Free Calls  %zu\n",
		stats.Address,
		stats.Footprint,
		stats.Footprint << 12,
		stats.LastUsableAddress,
		stats.LastPhysicalAddress,
		stats.PagesTaken,
		stats.PagesTaken << 12,
		stats.PagesFree,
		stats.PagesFree << 12,
		stats.AllocCalls,
		stats.FreeCalls);

	HVPanic(HVPanicBadBoot, "Not implemented");
}