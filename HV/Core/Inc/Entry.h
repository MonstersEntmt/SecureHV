#pragma once

#include <stddef.h>
#include <stdint.h>

enum PMMMemoryMapType
{
	PMMMemoryMapTypeInvalid           = 0x00,
	PMMMemoryMapTypeUsable            = 0x01,
	PMMMemoryMapTypeReclaimable       = 0x11,
	PMMMemoryMapTypeLoaderReclaimable = 0x21,
	PMMMemoryMapTypeTaken             = 0x02,
	PMMMemoryMapTypeNullGuard         = 0x12,
	PMMMemoryMapTypeTrampoline        = 0x22,
	PMMMemoryMapTypeHV                = 0x04,
	PMMMemoryMapTypeModule            = 0x14,
	PMMMemoryMapTypePMM               = 0x24,
	PMMMemoryMapTypeReserved          = 0x08,
	PMMMemoryMapTypeACPI              = 0x18,
	PMMMemoryMapTypeNVS               = 0x28
};

struct PMMMemoryMapEntry
{
	uintptr_t Start;
	size_t    Size;

	enum PMMMemoryMapType Type;
};

struct EntryParams
{
	size_t                    MemoryMapCount;
	struct PMMMemoryMapEntry* MemoryMap;

	void* ACPI_RSDP;
	void* DTB;
	void* SMBIOS;
};

extern struct EntryParams* g_EntryParams;

void Entry(void);