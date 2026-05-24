#include "Ultra/UltraEntry.h"
#include "Entry.h"
#include "Log.h"
#include "Panic.h"
#include "Ultra/UltraProtocol.h"
#include <ArchEntry.h>
#include <string.h>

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

	struct ultra_attribute_header* curAttribute = bootContext->attributes;
	// Look for memory region to allocate EntryParams in
	for (size_t i = 0; i < bootContext->attribute_count; ++i)
	{
		if (curAttribute->type != ULTRA_ATTRIBUTE_MEMORY_MAP)
		{
			curAttribute = ULTRA_NEXT_ATTRIBUTE(curAttribute);
			continue;
		}

		struct ultra_memory_map_attribute* memoryMap      = (struct ultra_memory_map_attribute*) curAttribute;
		size_t                             memoryMapCount = ULTRA_MEMORY_MAP_ENTRY_COUNT(*curAttribute);
		size_t                             requiredSize   = (sizeof(struct EntryParams) + (1 + memoryMapCount) * sizeof(struct PMMMemoryMapEntry) + 4095) & ~(uintptr_t) 0xFFF;

		size_t allocatedIn = ~(size_t) 0;
		for (size_t j = 0; j < memoryMapCount; ++j)
		{
			if (memoryMap->entries[j].type == ULTRA_MEMORY_TYPE_FREE && memoryMap->entries[j].physical_address > 0x4000 && memoryMap->entries[j].size >= requiredSize)
			{
				g_EntryParams = (struct EntryParams*) memoryMap->entries[j].physical_address;
				memset(g_EntryParams, 0, requiredSize);
				g_EntryParams->MemoryMap = (struct PMMMemoryMapEntry*) (memoryMap->entries[j].physical_address + sizeof(struct EntryParams));
				allocatedIn              = j;
				break;
			}
		}
		if (allocatedIn >= memoryMapCount)
			HVPanic(HVPanicBadBoot, "UltraEntry: Could not find suitable memory for EntryParams");
		LogInfoFormatted("UltraEntry: Allocated EntryParams at %p (%zu bytes)", g_EntryParams, requiredSize);

		for (size_t j = 0; j < memoryMapCount; ++j)
		{
			struct ultra_memory_map_entry* entry = &memoryMap->entries[j];

			enum PMMMemoryMapType type  = PMMMemoryMapTypeInvalid;
			uintptr_t             start = (uintptr_t) entry->physical_address;
			size_t                size  = (size_t) entry->size;
			switch (entry->type)
			{
			case ULTRA_MEMORY_TYPE_INVALID: type = PMMMemoryMapTypeInvalid; break;
			case ULTRA_MEMORY_TYPE_FREE:
				type = PMMMemoryMapTypeUsable;
				if (j == allocatedIn)
				{
					g_EntryParams->MemoryMap[g_EntryParams->MemoryMapCount++] = (struct PMMMemoryMapEntry) {
						.Start = start,
						.Size  = requiredSize,
						.Type  = PMMMemoryMapTypeReclaimable,
					};
					start += requiredSize;
					size  -= requiredSize;

					if (size == 0)
						continue;
				}
				break;
			case ULTRA_MEMORY_TYPE_RECLAIMABLE: type = PMMMemoryMapTypeACPI; break;
			case ULTRA_MEMORY_TYPE_NVS: type = PMMMemoryMapTypeNVS; break;
			case ULTRA_MEMORY_TYPE_LOADER_RECLAIMABLE: type = PMMMemoryMapTypeLoaderReclaimable; break;
			case ULTRA_MEMORY_TYPE_MODULE: type = PMMMemoryMapTypeModule; break;
			case ULTRA_MEMORY_TYPE_KERNEL_STACK: type = PMMMemoryMapTypeHV; break;
			case ULTRA_MEMORY_TYPE_KERNEL_BINARY: type = PMMMemoryMapTypeHV; break;
			default: type = PMMMemoryMapTypeInvalid; break;
			}

			g_EntryParams->MemoryMap[g_EntryParams->MemoryMapCount++] = (struct PMMMemoryMapEntry) {
				.Start = start,
				.Size  = size,
				.Type  = type,
			};
		}
		LogInfoFormatted("UltraEntry: EntryParams contains %zu memory map entries", g_EntryParams->MemoryMapCount);
		break;
	}

	for (size_t i = 0; i < g_EntryParams->MemoryMapCount; ++i)
	{
		const char* typeStr = "Unknown";
		switch (g_EntryParams->MemoryMap[i].Type)
		{
		case PMMMemoryMapTypeInvalid: typeStr = "Invalid"; break;
		case PMMMemoryMapTypeUsable: typeStr = "Usable"; break;
		case PMMMemoryMapTypeReclaimable: typeStr = "Reclaimable"; break;
		case PMMMemoryMapTypeLoaderReclaimable: typeStr = "LoaderReclaimable"; break;
		case PMMMemoryMapTypeTaken: typeStr = "Taken"; break;
		case PMMMemoryMapTypeNullGuard: typeStr = "NullGuard"; break;
		case PMMMemoryMapTypeTrampoline: typeStr = "Trampoline"; break;
		case PMMMemoryMapTypeHV: typeStr = "HV"; break;
		case PMMMemoryMapTypeModule: typeStr = "Module"; break;
		case PMMMemoryMapTypePMM: typeStr = "PMM"; break;
		case PMMMemoryMapTypeReserved: typeStr = "Reserved"; break;
		case PMMMemoryMapTypeACPI: typeStr = "ACPI"; break;
		case PMMMemoryMapTypeNVS: typeStr = "NVS"; break;
		}
		LogInfoFormatted(
			"UltraEntry: MemoryMap[%zu]\n"
			"  Start %p\n"
			"  Size  %zu\n"
			"  Type  %s",
			i,
			(void*) g_EntryParams->MemoryMap[i].Start,
			g_EntryParams->MemoryMap[i].Size,
			typeStr);
	}

	curAttribute = bootContext->attributes;
	for (size_t i = 0; i < bootContext->attribute_count; ++i)
	{
		switch (curAttribute->type)
		{
		case ULTRA_ATTRIBUTE_PLATFORM_INFO:
		{
			static const char* PLATFORM_TYPES[] = {
				"Invalid",
				"BIOS",
				"UEFI",
				"Unknown",
			};

			struct ultra_platform_info_attribute* platformInfo = (struct ultra_platform_info_attribute*) curAttribute;
			LogInfoFormatted(
				"UltraEntry PlatformInfo:\n"
				"  Platform Type %s\n"
				"  Loader %s %d.%d\n"
				"  ACPI RSDP Address %p\n"
				"  Higher Half Base  %p\n"
				"  Page Table Depth  %u\n"
				"  DTB Address       %p\n"
				"  SMBIOS Address    %p",
				platformInfo->platform_type < 3 ? PLATFORM_TYPES[platformInfo->platform_type] : PLATFORM_TYPES[3],
				platformInfo->loader_name,
				platformInfo->loader_major,
				platformInfo->loader_minor,
				(void*) platformInfo->acpi_rsdp_address,
				(void*) platformInfo->higher_half_base,
				(uint32_t) platformInfo->page_table_depth,
				(void*) platformInfo->dtb_address,
				(void*) platformInfo->smbios_address);
			g_EntryParams->ACPI_RSDP = (void*) platformInfo->acpi_rsdp_address;
			g_EntryParams->DTB       = (void*) platformInfo->dtb_address;
			g_EntryParams->SMBIOS    = (void*) platformInfo->smbios_address;
			break;
		}
		case ULTRA_ATTRIBUTE_KERNEL_INFO:
		{
			static const char* PARTITION_TYPES[] = {
				"Invalid",
				"RAW",
				"MBR",
				"GPT",
				"Unknown",
			};

			struct ultra_kernel_info_attribute* kernelInfo = (struct ultra_kernel_info_attribute*) curAttribute;
			LogInfoFormatted(
				"UltraEntry KernelInfo:\n"
				"  Physical Base %p\n"
				"  Virtual Base  %p\n"
				"  Size %zu bytes\n"
				"  Partition Type  %s\n"
				"  Disk GUID       %08x-%04x-%04x-%02x%02x-%012lx\n"
				"  Partition GUID  %08x-%04x-%04x-%02x%02x-%012lx\n"
				"  Disk Index      %u\n"
				"  Partition Index %u\n"
				"  FS Path %s",
				(void*) kernelInfo->physical_base,
				(void*) kernelInfo->virtual_base,
				(size_t) kernelInfo->size,
				kernelInfo->partition_type < 4 ? PARTITION_TYPES[kernelInfo->partition_type] : PARTITION_TYPES[4],
				kernelInfo->disk_guid.data1,
				kernelInfo->disk_guid.data2,
				kernelInfo->disk_guid.data3,
				kernelInfo->disk_guid.data4[0],
				kernelInfo->disk_guid.data4[1],
				((uint64_t) kernelInfo->disk_guid.data4[2] << 40) | ((uint64_t) kernelInfo->disk_guid.data4[3] << 32) | ((uint64_t) kernelInfo->disk_guid.data4[4] << 24) | ((uint64_t) kernelInfo->disk_guid.data4[5] << 16) | ((uint64_t) kernelInfo->disk_guid.data4[6] << 8) | ((uint64_t) kernelInfo->disk_guid.data4[7]),
				kernelInfo->partition_guid.data1,
				kernelInfo->partition_guid.data2,
				kernelInfo->partition_guid.data3,
				kernelInfo->partition_guid.data4[0],
				kernelInfo->partition_guid.data4[1],
				((uint64_t) kernelInfo->partition_guid.data4[2] << 40) | ((uint64_t) kernelInfo->partition_guid.data4[3] << 32) | ((uint64_t) kernelInfo->partition_guid.data4[4] << 24) | ((uint64_t) kernelInfo->partition_guid.data4[5] << 16) | ((uint64_t) kernelInfo->partition_guid.data4[6] << 8) | ((uint64_t) kernelInfo->partition_guid.data4[7]),
				kernelInfo->disk_index,
				kernelInfo->partition_index,
				kernelInfo->fs_path);
			break;
		}
		case ULTRA_ATTRIBUTE_MODULE_INFO:
		{
			static const char* MODULE_TYPES[] = {
				"Invalid",
				"File",
				"Memory",
				"Unknown",
			};

			struct ultra_module_info_attribute* moduleInfo = (struct ultra_module_info_attribute*) curAttribute;
			LogInfoFormatted(
				"UltraEntry ModuleInfo:\n"
				"  Type %s\n"
				"  Name %s\n"
				"  Address %p\n"
				"  Size %zu bytes",
				moduleInfo->type < 3 ? MODULE_TYPES[moduleInfo->type] : MODULE_TYPES[3],
				moduleInfo->name,
				(void*) moduleInfo->address,
				(size_t) moduleInfo->size);
			break;
		}
		case ULTRA_ATTRIBUTE_COMMAND_LINE:
		{
			struct ultra_command_line_attribute* commandLine = (struct ultra_command_line_attribute*) curAttribute;
			LogInfoFormatted(
				"UltraEntry CommandLine: %s",
				commandLine->text);
			break;
		}
		case ULTRA_ATTRIBUTE_FRAMEBUFFER_INFO:
		{
			static const char* FORMATS[] = {
				"Invalid",
				"RGB888",
				"BGR888",
				"RGBX8888",
				"XRGB8888",
				"Unknown",
			};

			struct ultra_framebuffer_attribute* framebuffer = (struct ultra_framebuffer_attribute*) curAttribute;
			LogInfoFormatted(
				"UltraEntry Framebuffer:\n"
				"  Width   %u\n"
				"  Height  %u\n"
				"  Pitch   %u\n"
				"  bpp     %hu\n"
				"  Format  %s\n"
				"  Address %p",
				framebuffer->fb.width,
				framebuffer->fb.height,
				framebuffer->fb.pitch,
				framebuffer->fb.bpp,
				framebuffer->fb.format < 5 ? FORMATS[framebuffer->fb.format] : FORMATS[5],
				(void*) framebuffer->fb.physical_address);
			break;
		}
		case ULTRA_ATTRIBUTE_APM_INFO:
		{
			static const char* FORMATS[] = {
				"Invalid",
				"RGB888",
				"BGR888",
				"RGBX8888",
				"XRGB8888",
				"Unknown",
			};

			struct ultra_apm_attribute* apm = (struct ultra_apm_attribute*) curAttribute;
			LogInfoFormatted(
				"UltraEntry APM:\n"
				"  Version   %hu\n"
				"  Flags  %hu\n"
				"  PM Code Segment %hu\n"
				"  PM Code Segment Length %hu\n"
				"  RM Code Segment %hu\n"
				"  RM Code Segment Length %hu\n"
				"  Data Segment %hu\n"
				"  Data Segment Length %hu",
				apm->info.version,
				apm->info.flags,
				apm->info.pm_code_segment,
				apm->info.pm_code_segment_length,
				apm->info.rm_code_segment,
				apm->info.rm_code_segment_length,
				apm->info.data_segment,
				apm->info.data_segment_length);
			break;
		}
		}
		curAttribute = ULTRA_NEXT_ATTRIBUTE(curAttribute);
	}

	Entry();
}