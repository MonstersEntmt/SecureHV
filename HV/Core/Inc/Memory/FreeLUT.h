#pragma once

#include <stddef.h>
#include <stdint.h>

struct FreeLUTEntry
{
	uintptr_t            Start;
	size_t               Count;
	struct FreeLUTEntry* Prev;
	struct FreeLUTEntry* Next;
};

struct FreeLUT
{
	struct FreeLUTEntry* Last;
	struct FreeLUTEntry* LUT[255];
};

static inline size_t FreeLUTGetCount(uint8_t index)
{
	if (index < 192)
		return (uint64_t) index + 1;
	return ((size_t) 1 << (index - 192)) + 192;
}

static inline uint8_t FreeLUTGetFloorIndex(size_t count)
{
	if (count < 193)
		return (uint8_t) count - 1;
	return (254 - __builtin_clzll(count - 192));
}

static inline uint8_t FreeLUTGetCeilIndex(size_t count)
{
	if (count < 193)
		return (uint8_t) count - 1;
	return (255 - __builtin_clzll(count - 193));
}

void                 FreeLUTInit(struct FreeLUT* lut);
void                 FreeLUTInsert(struct FreeLUT* lut, struct FreeLUTEntry* entry);
void                 FreeLUTErase(struct FreeLUT* lut, struct FreeLUTEntry* entry);
struct FreeLUTEntry* FreeLUTTake(struct FreeLUT* lut, uintptr_t highestStart, size_t count);
struct FreeLUTEntry* FreeLUTTakeAligned(struct FreeLUT* lut, uintptr_t highestStart, uint8_t alignment, size_t count);