#pragma once

#include "Entry.h"
#include <stddef.h>

struct PMMMemoryStats
{
	void*  Address;
	size_t Footprint;
	void*  LastUsableAddress;
	void*  LastPhysicalAddress;
	size_t PagesTaken;
	size_t PagesFree;
	size_t AllocCalls;
	size_t FreeCalls;
};

void   PMMInit(size_t memoryMapCount, const struct PMMMemoryMapEntry* memoryMap);
void   PMMReclaim();
void   PMMGetMemoryStats(struct PMMMemoryStats* stats);
size_t PMMGetMemoryMap(const struct PMMMemoryMapEntry** entries);
void*  PMMAlloc(size_t count, uint8_t alignment, void* largestAddress);
void   PMMFree(void* address, size_t count);