#include "Memory/PMM.h"
#include "Entry.h"
#include "Memory/FreeLUT.h"
#include "Panic.h"
#include <string.h>

struct FreeLUTPMMState
{
	struct PMMMemoryStats Stats;

	size_t                    MemoryMapCount;
	struct PMMMemoryMapEntry* MemoryMap;

	uint64_t*      Bitmap;
	struct FreeLUT LUT;
};

static struct FreeLUTPMMState* s_State = nullptr;

static void BitmapSetRange(uintptr_t firstPage, uintptr_t lastPage, bool value)
{
	const uintptr_t firstIndex = firstPage >> 6;
	const uintptr_t lastIndex  = lastPage >> 6;
	const uint64_t  lowMask    = ~(uint64_t) 0 << (firstPage & 63);
	const uint64_t  highMask   = ~(uint64_t) 0 >> (63 - (lastPage & 63));

	if (firstIndex == lastIndex)
	{
		const uint64_t temp2 = lowMask & highMask;
		const uint64_t temp3 = ~temp2;
		uint64_t*      temp  = s_State->Bitmap + firstIndex;
		*temp                = value ? (*temp | temp2) : (*temp & temp3);
	}
	else
	{
		const uint64_t temp2 = ~lowMask;
		const uint64_t temp3 = ~highMask;
		uint64_t*      temp  = s_State->Bitmap + firstIndex;
		*temp                = value ? (*temp | lowMask) : (*temp & temp2);
		temp                 = s_State->Bitmap + lastIndex;
		*temp                = value ? (*temp | highMask) : (*temp & temp3);
		if (firstIndex + 1 < lastIndex)
			memset(s_State->Bitmap + firstIndex + 1, value ? 0xFF : 0x00, (lastIndex - firstIndex - 1) * sizeof(uint64_t));
	}
}

static void BitmapSetEntry(uintptr_t page, bool value)
{
	const uint64_t temp2 = (uint64_t) 1 << (page & 63);
	const uint64_t temp3 = ~temp2;
	uint64_t*      temp  = s_State->Bitmap + (page >> 6);
	*temp                = value ? (*temp | temp2) : (*temp & temp3);
}

static bool BitmapGetEntry(uintptr_t page)
{
	return (s_State->Bitmap[page >> 6] >> (page & 63)) & 1;
}

static uintptr_t BitmapFindFirst(uintptr_t firstPage, uintptr_t lastPage, bool value)
{
	const uintptr_t firstIndex = firstPage >> 6;
	const uintptr_t lastIndex  = lastPage >> 6;
	const uint64_t  lowMask    = ~(uint64_t) 0 << (firstPage & 63);
	const uint64_t  highMask   = ~(uint64_t) 0 >> (63 - (lastPage & 63));

	if (firstIndex == lastIndex)
	{
		const uint64_t temp2 = lowMask & highMask;
		uint64_t       temp  = s_State->Bitmap[firstIndex];
		temp                 = value ? temp : ~temp;
		temp                &= temp2;
		if (temp != ~(uint64_t) 0)
			return (firstIndex << 6) + __builtin_clzll(temp);
		return 0;
	}
	else
	{
		uint64_t temp = s_State->Bitmap[firstIndex];
		temp          = value ? temp : ~temp;
		temp         &= lowMask;
		if (temp != ~(uint64_t) 0)
			return (firstIndex << 6) + __builtin_clzll(temp);
		for (uintptr_t i = firstIndex + 1; i < lastIndex; ++i)
		{
			temp = s_State->Bitmap[i];
			temp = value ? temp : ~temp;
			if (temp != ~(uint64_t) 0)
				return (i << 6) + __builtin_clzll(temp);
		}
		temp  = s_State->Bitmap[lastIndex];
		temp  = value ? temp : ~temp;
		temp &= highMask;
		if (temp != ~(uint64_t) 0)
			return (lastIndex << 6) + __builtin_clzll(temp);
		return 0;
	}
}

static uintptr_t BitmapFindLast(uintptr_t firstPage, uintptr_t lastPage, bool value)
{
	const uintptr_t firstIndex = firstPage >> 6;
	const uintptr_t lastIndex  = lastPage >> 6;
	const uint64_t  lowMask    = ~(uint64_t) 0 << (firstPage & 63);
	const uint64_t  highMask   = ~(uint64_t) 0 >> (63 - (lastPage & 63));

	if (firstIndex == lastIndex)
	{
		const uint64_t temp2 = lowMask & highMask;
		uint64_t       temp  = s_State->Bitmap[firstIndex];
		temp                 = value ? temp : ~temp;
		temp                &= temp2;
		if (temp != 0)
			return (firstIndex << 6) + (63 - __builtin_ctzll(temp));
		return 0;
	}
	else
	{
		uint64_t temp = s_State->Bitmap[lastIndex];
		temp          = value ? temp : ~temp;
		temp         &= highMask;
		if (temp != 0)
			return (lastIndex << 6) + (63 - __builtin_clzll(temp));
		for (uintptr_t i = lastIndex; i-- > firstIndex + 1;)
		{
			temp = s_State->Bitmap[i];
			temp = value ? temp : ~temp;
			if (temp != 0)
				return (i << 6) + (63 - __builtin_ctzll(temp));
		}
		temp  = s_State->Bitmap[firstIndex];
		temp  = value ? temp : ~temp;
		temp &= lowMask;
		if (temp != 0)
			return (firstIndex << 6) + (63 - __builtin_ctzll(temp));
		return 0;
	}
}

static size_t BitmapCount(uintptr_t firstPage, uintptr_t lastPage, bool value)
{
	const uintptr_t firstIndex = firstPage >> 6;
	const uintptr_t lastIndex  = lastPage >> 6;
	const uint64_t  lowMask    = ~(uint64_t) 0 << (firstPage & 63);
	const uint64_t  highMask   = ~(uint64_t) 0 >> (63 - (lastPage & 63));

	if (firstIndex == lastIndex)
	{
		const uint64_t temp2 = lowMask & highMask;
		uint64_t       temp  = s_State->Bitmap[firstIndex];
		temp                 = value ? temp : ~temp;
		temp                &= temp2;
		return __builtin_popcountll(temp);
	}
	else
	{
		uint64_t temp = s_State->Bitmap[firstIndex];
		temp          = value ? temp : ~temp;
		temp         &= lowMask;
		size_t count  = __builtin_popcountll(temp);
		temp          = s_State->Bitmap[lastIndex];
		temp          = value ? temp : ~temp;
		temp         &= highMask;
		count        += __builtin_popcountll(temp);
		for (uintptr_t i = firstIndex + 1; i < lastIndex; ++i)
		{
			temp   = s_State->Bitmap[i];
			temp   = value ? temp : ~temp;
			count += __builtin_popcountll(temp);
		}
		return count;
	}
}

static void PMMFillFreePages(uintptr_t firstPage, uintptr_t lastPage)
{
	struct FreeLUTEntry* entry = (struct FreeLUTEntry*) (firstPage << 12);

	const size_t count = 1 + (lastPage - firstPage);
	entry->Start       = firstPage;
	entry->Count       = count;
	entry->Prev        = nullptr;
	entry->Next        = nullptr;
	if (firstPage != lastPage)
	{
		entry        = (struct FreeLUTEntry*) (lastPage << 12);
		entry->Start = firstPage;
		entry->Count = count;
		entry->Prev  = nullptr;
		entry->Next  = nullptr;
	}
}

void PMMInit(size_t memoryMapCount, const struct PMMMemoryMapEntry* memoryMap)
{
	if (!memoryMapCount || !memoryMap)
		HVPanic(HVPanicBadBoot, "PMMInit received empty memory map");

	uintptr_t currentAddress    = 0;
	uintptr_t lastUsableAddress = 0;
	uintptr_t lastAddress       = memoryMap[memoryMapCount - 1].Start + memoryMap[memoryMapCount - 1].Size;
	for (size_t i = 0; i < memoryMapCount; ++i)
	{
		const struct PMMMemoryMapEntry* entry = memoryMap + i;
		if (entry->Start & 0x0FFFUL || entry->Size & 0x0FFFULL)
			HVPanicFormatted(HVPanicBadBoot, "PMMInit received memory map entry %zu not aligned to a page", i);
		if (entry->Start < currentAddress)
			HVPanicFormatted(HVPanicBadBoot, "PMMInit received memory map entry %zu that starts %p before current address %p", i, (void*) entry->Start, (void*) currentAddress);
		if (i == 0 && (entry->Start != 0 || entry->Size < 0x4000) && entry->Type != PMMMemoryMapTypeUsable)
			HVPanic(HVPanicBadBoot, "PMMInit expects first four pages to be free");
		currentAddress = entry->Start + entry->Size;
		if (entry->Type & PMMMemoryMapTypeUsable)
			lastUsableAddress = currentAddress;
	}

	size_t requiredSize = sizeof(struct FreeLUTPMMState) + ((3 + memoryMapCount) * sizeof(struct PMMMemoryMapEntry)) + (lastUsableAddress >> 15);
	requiredSize        = (requiredSize + 4095) & ~(size_t) 0xFFF;
	size_t allocatedIn  = ~(size_t) 0;
	for (size_t i = 0; i < memoryMapCount; ++i)
	{
		const struct PMMMemoryMapEntry* entry = memoryMap + i;
		if (entry->Type != PMMMemoryMapTypeUsable)
			continue;
		uintptr_t start = entry->Start == 0 ? 0x4000 : entry->Start;
		size_t    size  = entry->Start == 0 ? entry->Size - 0x4000 : entry->Size;
		if (size <= requiredSize)
			continue;
		allocatedIn = i;
		s_State     = (struct FreeLUTPMMState*) start;
		memset(s_State, 0, requiredSize);
		break;
	}
	if (allocatedIn >= memoryMapCount)
		HVPanicFormatted(HVPanicBadBoot, "PMMInit found no suitable memory range with enough space to store PMM of %zu bytes", requiredSize);

	s_State->Stats = (struct PMMMemoryStats) {
		.Address             = s_State,
		.Footprint           = requiredSize >> 12,
		.LastUsableAddress   = (void*) lastUsableAddress,
		.LastPhysicalAddress = (void*) lastAddress,
		.PagesTaken          = 0,
		.PagesFree           = 0,
		.AllocCalls          = 0,
		.FreeCalls           = 0,
	};
	s_State->MemoryMapCount = 0;
	s_State->MemoryMap      = (struct PMMMemoryMapEntry*) ((uintptr_t) s_State + sizeof(struct FreeLUTPMMState));
	s_State->Bitmap         = (uint64_t*) ((uintptr_t) s_State + sizeof(struct FreeLUTPMMState) + ((3 + memoryMapCount) * sizeof(struct PMMMemoryMapEntry)));
	FreeLUTInit(&s_State->LUT);

	for (size_t i = 0; i < memoryMapCount; ++i)
	{
		const struct PMMMemoryMapEntry* entry = memoryMap + i;
		if (entry->Type != PMMMemoryMapTypeUsable)
			continue;

		uintptr_t start = entry->Start == 0 ? 0x4000 : entry->Start;
		size_t    size  = entry->Start == 0 ? entry->Size - 0x4000 : entry->Size;
		if (i == allocatedIn)
		{
			start += requiredSize;
			size  -= requiredSize;
		}
		if (size == 0)
			continue;
		PMMFree((void*) start, size >> 12);
	}
	s_State->Stats.PagesTaken = s_State->Stats.PagesFree;

	s_State->MemoryMap[0] = (struct PMMMemoryMapEntry) {
		.Start = 0x0000,
		.Size  = 0x1000,
		.Type  = PMMMemoryMapTypeNullGuard,
	};
	s_State->MemoryMap[1] = (struct PMMMemoryMapEntry) {
		.Start = 0x1000,
		.Size  = 0x3000,
		.Type  = PMMMemoryMapTypeTrampoline,
	};
	s_State->MemoryMapCount = 2;
	for (size_t i = 0; i < memoryMapCount; ++i)
	{
		const struct PMMMemoryMapEntry* entry = memoryMap + i;

		uintptr_t start = entry->Start == 0 ? 0x4000 : entry->Start;
		size_t    size  = entry->Start == 0 ? entry->Size - 0x4000 : entry->Size;
		if (i == allocatedIn)
		{
			s_State->MemoryMap[s_State->MemoryMapCount++] = (struct PMMMemoryMapEntry) {
				.Start = start,
				.Size  = requiredSize,
				.Type  = PMMMemoryMapTypePMM,
			};
			start += requiredSize;
			size  -= requiredSize;
		}
		if (size == 0)
			continue;

		enum PMMMemoryMapType type                    = entry->Type == PMMMemoryMapTypeUsable ? PMMMemoryMapTypeTaken : entry->Type;
		s_State->MemoryMap[s_State->MemoryMapCount++] = (struct PMMMemoryMapEntry) {
			.Start = start,
			.Size  = size,
			.Type  = type,
		};
	}
}

void PMMReclaim()
{
	if (!s_State)
		HVPanic(HVPanicInvalidState, "PMMReclaim was called prior to PMMInit");

	for (size_t i = 0; i < s_State->MemoryMapCount; ++i)
	{
		struct PMMMemoryMapEntry* entry = s_State->MemoryMap + i;
		if (!(entry->Type & PMMMemoryMapTypeUsable))
			continue;
		size_t from = s_State->Stats.PagesFree;
		PMMFree((void*) entry->Start, entry->Size >> 12);
		s_State->Stats.PagesTaken += s_State->Stats.PagesFree - from;
		entry->Type                = PMMMemoryMapTypeTaken;
	}

	// Coalesce memory map entries
	size_t                    moveCount = 0;
	struct PMMMemoryMapEntry* pEntry    = s_State->MemoryMap;
	for (size_t i = 1; i < s_State->MemoryMapCount; ++i)
	{
		struct PMMMemoryMapEntry* entry = s_State->MemoryMap + i;
		if (entry->Type == pEntry->Type && entry->Start == pEntry->Start + pEntry->Size)
		{
			pEntry->Size += entry->Size;
			++moveCount;
		}
		else
		{
			s_State->MemoryMap[i - moveCount] = *entry;
			pEntry                            = s_State->MemoryMap + (i - moveCount);
		}
	}
	s_State->MemoryMapCount -= moveCount;
}

void PMMGetMemoryStats(struct PMMMemoryStats* stats)
{
	if (!stats)
		return;

	if (!s_State)
		HVPanic(HVPanicInvalidState, "PMMGetMemoryStats was called prior to PMMInit");
	*stats = s_State->Stats;
}

size_t PMMGetMemoryMap(const struct PMMMemoryMapEntry** entries)
{
	if (!entries)
		return 0;

	if (!s_State)
		HVPanic(HVPanicInvalidState, "PMMGetMemoryMap was called prior to PMMInit");

	*entries = s_State->MemoryMap;
	return s_State->MemoryMapCount;
}

void* PMMAlloc(size_t count, uint8_t alignment, void* largestAddress)
{
	if (count == 0 || !largestAddress)
		return nullptr;

	if (!s_State)
		HVPanic(HVPanicInvalidState, "PMMAlloc was called prior to PMMInit");

	struct FreeLUTEntry* entry = nullptr;
	if (alignment > 12)
		entry = FreeLUTTakeAligned(&s_State->LUT, (uintptr_t) largestAddress >> 12, alignment - 12, count);
	else
		entry = FreeLUTTake(&s_State->LUT, (uintptr_t) largestAddress >> 12, count);
	if (!entry)
		return nullptr;

	const uintptr_t alignmentMask = ~(uintptr_t) 0 >> ((sizeof(uintptr_t) * 8 - 1) - alignment);
	const uintptr_t temp          = ~alignmentMask;
	const uintptr_t entryPage     = entry->Start;
	const uintptr_t lastEntryPage = entryPage + entry->Count - 1;
	const uintptr_t firstPage     = (entryPage + alignmentMask) & temp;
	const uintptr_t lastPage      = firstPage + count - 1;
	if (entryPage != firstPage)
		PMMFillFreePages(entryPage, firstPage - 1);
	if (lastPage != lastEntryPage)
		PMMFillFreePages(lastPage + 1, lastEntryPage);

	s_State->Stats.PagesFree -= count;
	++s_State->Stats.AllocCalls;
	if (count > 1)
		BitmapSetRange(firstPage, lastPage, false);
	else
		BitmapSetEntry(firstPage, false);
	if (entryPage != firstPage)
		FreeLUTInsert(&s_State->LUT, entry);
	if (lastPage != lastEntryPage)
		FreeLUTInsert(&s_State->LUT, (struct FreeLUTEntry*) ((lastPage + 1) << 12));
	return (void*) (firstPage << 12);
}

void PMMFree(void* address, size_t count)
{
	if (!address || count == 0)
		return;

	if (!s_State)
		HVPanic(HVPanicInvalidState, "PMMFree was called prior to PMMInit");

	const uintptr_t firstPage = (uintptr_t) address >> 12;
	const uintptr_t lastPage  = firstPage + count - 1;

	const size_t allocatedCount = BitmapCount(firstPage, lastPage, false);
	if (!allocatedCount)
		return;

	uintptr_t bottomPage = firstPage;
	uintptr_t topPage    = lastPage;

	if (BitmapGetEntry(firstPage - 1))
	{
		uintptr_t            prevPage = BitmapFindFirst(firstPage - 1, lastPage, false);
		struct FreeLUTEntry* entry    = (struct FreeLUTEntry*) (prevPage << 12);
		bottomPage                    = entry->Start;
		FreeLUTErase(&s_State->LUT, entry);
	}
	if (BitmapGetEntry(lastPage + 1))
	{
		uintptr_t            nextPage = BitmapFindLast(firstPage, lastPage + 1, false);
		struct FreeLUTEntry* entry    = (struct FreeLUTEntry*) (nextPage << 12);
		topPage                       = entry->Start + entry->Count;
		FreeLUTErase(&s_State->LUT, entry);
	}

	bool      freeBelow = BitmapGetEntry(firstPage - 1);
	uintptr_t cur       = 0;
	if (freeBelow)
	{
		cur                        = BitmapFindFirst(firstPage, lastPage, false);
		struct FreeLUTEntry* entry = (struct FreeLUTEntry*) ((cur - 1) << 12);
		bottomPage                 = entry->Start;
		cur                        = BitmapFindFirst(cur + 1, lastPage + 1, true);
		FreeLUTErase(&s_State->LUT, entry);
	}
	else
	{
		cur = BitmapFindFirst(firstPage, lastPage + 1, true);
	}

	PMMFillFreePages(bottomPage, topPage);
	FreeLUTInsert(&s_State->LUT, (struct FreeLUTEntry*) (bottomPage << 12));
	s_State->Stats.PagesFree += allocatedCount;
	++s_State->Stats.FreeCalls;
}