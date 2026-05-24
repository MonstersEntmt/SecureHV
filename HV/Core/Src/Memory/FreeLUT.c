#include "Memory/FreeLUT.h"
#include <string.h>

#define LINKED_LIST_INSERT(ENTRY, NEXT_ENTRY) \
	do                                        \
	{                                         \
		if (NEXT_ENTRY->Prev)                 \
			NEXT_ENTRY->Prev->Next = ENTRY;   \
		ENTRY->Next      = NEXT_ENTRY;        \
		ENTRY->Prev      = NEXT_ENTRY->Prev;  \
		NEXT_ENTRY->Prev = ENTRY;             \
	}                                         \
	while (false)
#define LINKED_LIST_ERASE(ENTRY, LAST)       \
	do                                       \
	{                                        \
		if (LAST == ENTRY)                   \
			LAST = ENTRY->Prev;              \
		if (ENTRY->Prev)                     \
			ENTRY->Prev->Next = ENTRY->Next; \
		if (ENTRY->Next)                     \
			ENTRY->Next->Prev = ENTRY->Prev; \
		ENTRY->Prev = nullptr;               \
		ENTRY->Next = nullptr;               \
	}                                        \
	while (false)
#define LINKED_LIST_APPEND(ENTRY, LAST) \
	do                                  \
	{                                   \
		if (LAST)                       \
			LAST->Next = ENTRY;         \
		ENTRY->Prev = LAST;             \
		ENTRY->Next = nullptr;          \
		LAST        = ENTRY;            \
	}                                   \
	while (false)

void FreeLUTInit(struct FreeLUT* lut)
{
	lut->Last = nullptr;
	memset(lut->LUT, 0, sizeof(lut->LUT));
}

void FreeLUTInsert(struct FreeLUT* lut, struct FreeLUTEntry* entry)
{
	uint8_t index = FreeLUTGetFloorIndex(entry->Count);
	if (lut->LUT[index])
	{
		struct FreeLUTEntry* other = lut->LUT[index];
		LINKED_LIST_INSERT(entry, other);
		for (uint8_t i = index + 1; i-- > 0;)
		{
			if (lut->LUT[i] != other)
				break;
			lut->LUT[i] = entry;
		}
		return;
	}

	for (uint8_t i = index + 1; i-- > 0;)
	{
		if (lut->LUT[i])
			break;
		lut->LUT[i] = entry;
	}
	LINKED_LIST_APPEND(entry, lut->Last);
}

void FreeLUTErase(struct FreeLUT* lut, struct FreeLUTEntry* entry)
{
	uint8_t index = FreeLUTGetFloorIndex(entry->Count);
	for (uint8_t i = index + 1; i-- > 0;)
	{
		if (lut->LUT[i] != entry)
			break;
		lut->LUT[i] = entry->Next;
	}
	LINKED_LIST_ERASE(entry, lut->Last);
}

struct FreeLUTEntry* FreeLUTTake(struct FreeLUT* lut, uintptr_t highestStart, size_t count)
{
	if (count <= 0)
		return nullptr;

	highestStart -= count;
	if (count == 1)
	{
		struct FreeLUTEntry* entry = lut->LUT[0];
		while (entry && entry->Start > highestStart)
			entry = entry->Next;
		if (entry)
			FreeLUTErase(lut, entry);
		return entry;
	}

	uint8_t index = FreeLUTGetCeilIndex(count);
	if (lut->LUT[index])
	{
		struct FreeLUTEntry* entry = lut->LUT[index];
		while (entry && entry->Start > highestStart)
			entry = entry->Next;
		if (entry)
		{
			FreeLUTErase(lut, entry);
			return entry;
		}
	}

	if (FreeLUTGetCount(index) == count)
		return nullptr;

	struct FreeLUTEntry* cur = lut->LUT[index - 1];
	while (cur && cur->Start > highestStart && cur->Count < count)
		cur = cur->Next;
	if (cur)
		FreeLUTErase(lut, cur);
	return cur;
}

struct FreeLUTEntry* FreeLUTTakeAligned(struct FreeLUT* lut, uintptr_t highestStart, uint8_t alignment, size_t count)
{
	if (count <= 0)
		return nullptr;

	const uintptr_t alignmentMask = ~(uintptr_t) 0 >> ((sizeof(uintptr_t) * 8 - 1) - alignment);
	const uintptr_t temp          = ~alignmentMask;

	highestStart              -= count;
	highestStart              &= temp;
	uint8_t              index = FreeLUTGetFloorIndex(count);
	struct FreeLUTEntry* cur   = lut->LUT[index];
	while (cur && cur->Start > highestStart && ((cur->Start + alignmentMask) & temp + count) > (cur->Start + cur->Count))
		cur = cur->Next;
	if (cur)
		FreeLUTErase(lut, cur);
	return cur;
}
