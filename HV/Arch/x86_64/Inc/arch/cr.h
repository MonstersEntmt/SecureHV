#pragma once

#include <stdint.h>
#include <string.h>

struct CR0
{
	uint64_t PE         : 1; // Protection Enabled
	uint64_t MP         : 1; // Monitor Coprocessor
	uint64_t EM         : 1; // Emulation
	uint64_t TS         : 1; // Task Switched
	uint64_t ET         : 1; // Extension Type
	uint64_t NE         : 1; // Numeric Error
	uint64_t RESERVED_0 : 16 - 6;
	uint64_t WP         : 1; // Write Protect
	uint64_t RESERVED_1 : 1;
	uint64_t AM         : 1;       // Alignment Mask
	uint64_t RESERVED_2 : 29 - 19; // Alignment Mask
	uint64_t NW         : 1;       // Not Writethrough
	uint64_t CD         : 1;       // Cache Disable
	uint64_t PG         : 1;       // Paging
	uint64_t RESERVED_3 : 64 - 32;
};

struct CR4
{
	uint64_t VME         : 1; // Virtual-8086 Mode Extensions
	uint64_t PVI         : 1; // Protected-Mode Virtual Interrupts
	uint64_t TSD         : 1; // Time Stamp Disable
	uint64_t DE          : 1; // Debugging Extensions
	uint64_t PSE         : 1; // Page Size Extensions
	uint64_t PAE         : 1; // Physical-Address Extension
	uint64_t MCE         : 1; // Machine Check Enable
	uint64_t PGE         : 1; // Page-Global Enable
	uint64_t PCE         : 1; // Performance-Monitoring Counter Enable
	uint64_t OSFXSR      : 1; // Operating System FXSAVE/FXRSTOR Support
	uint64_t OSXMMEXCEPT : 1; // Operating System Unmasked Exception Support
	uint64_t UMIP        : 1; // User Mode Instruction Prevention
	uint64_t LA57        : 1; // 5-Level Paging Enable
	uint64_t RESERVED_0  : 16 - 13;
	uint64_t FSGSBASE    : 1; // Enable RDFSBASE, RDGSBASE, WRFSBASE, and WRGSBASE instructions
	uint64_t PCIDE       : 1; // Process Context Identifier Enable
	uint64_t OSXSAVE     : 1; // XSAVE and Processor Extended States Enable Bit
	uint64_t RESERVED_1  : 1;
	uint64_t SMEP        : 1; // Supervisor Mode Execution Prevention
	uint64_t SMAP        : 1; // Supervisor Mode Access Protection
	uint64_t PKE         : 1; // Protection Key Enable
	uint64_t CET         : 1; // Control-flow Enforcement Technology
	uint64_t RESERVED_2  : 64 - 24;
};

struct XCR0
{
	uint64_t X87              : 1; // x87 FPU/MMX state (must be 1)
	uint64_t SSE              : 1; // SSE state
	uint64_t AVX              : 1; // AVX state
	uint64_t BNDREGS          : 1; // BNDREG state
	uint64_t BNDCSR           : 1; // BNDCSR state
	uint64_t AVX512_OPMASK    : 1; // AVX512 k0-k7 registers
	uint64_t AVX512_ZMM_hI256 : 1; // AVX512 ZMM0-ZMM7/15 registers
	uint64_t AVX512_HI16_ZMM  : 1; // AVX512 ZMM16/31 registers
	uint64_t RESERVED_0       : 1;
	uint64_t PKRU             : 1; // PKRU state
	uint64_t RESERVED_1       : 1;
	uint64_t CET_U            : 1; // CET user state
	uint64_t CET_S            : 1; // CET supervisor state
	uint64_t RESERVED_2       : 4;
	uint64_t TILECONFIG       : 1;  // TILECONFIG state
	uint64_t TILEDATA         : 1;  // TILEDATA state
	uint64_t RESERVED_3       : 43; // TILEDATA state
	uint64_t LWP              : 1;  // Light-weight Profiling state
	uint64_t RESERVED_4       : 1;
};

static inline struct CR0 readCR0()
{
	uint64_t value;
	__asm__ volatile("mov %%cr0, %0" : "=r"(value));
	struct CR0 cr0;
	memcpy(&cr0, &value, 8);
	return cr0;
}

static inline void writeCR0(struct CR0 cr0)
{
	uint64_t value;
	memcpy(&value, &cr0, 8);
	__asm__ volatile("mov %0, %%cr0" ::"r"(value));
}

static inline uint64_t readCR2()
{
	uint64_t value;
	__asm__ volatile("mov %%cr2, %0" : "=r"(value));
	return value;
}

static inline uint64_t readCR3()
{
	uint64_t value;
	__asm__ volatile("mov %%cr3, %0" : "=r"(value));
	return value;
}

static inline void writeCR3(uint64_t value)
{
	__asm__ volatile("mov %0, %%cr3" ::"r"(value) : "memory");
}

static inline struct CR4 readCR4()
{
	uint64_t value;
	__asm__ volatile("mov %%cr4, %0" : "=r"(value));
	struct CR4 cr4;
	memcpy(&cr4, &value, 8);
	return cr4;
}

static inline void writeCR4(struct CR4 cr4)
{
	uint64_t value;
	memcpy(&value, &cr4, 8);
	__asm__ volatile("mov %0, %%cr4" ::"r"(value));
}

static inline uint64_t readXCR(uint32_t index)
{
	uint32_t lo;
	uint32_t hi;
	__asm__ volatile(
		"xgetbv"
		: "=a"(lo), "=d"(hi)
		: "c"(index));
	return ((uint64_t) hi << 32) | lo;
}

static inline void writeXCR(uint32_t index, uint64_t value)
{
	uint32_t lo = (uint32_t) value;
	uint32_t hi = (uint32_t) (value >> 32);
	__asm__ volatile(
		"xsetbv"
		:
		: "c"(index), "a"(lo), "d"(hi));
}

static inline struct XCR0 readXCR0()
{
	uint32_t lo;
	uint32_t hi;
	__asm__ volatile(
		"xgetbv"
		: "=a"(lo), "=d"(hi)
		: "c"(0U));
	uint64_t    value = ((uint64_t) hi << 32) | lo;
	struct XCR0 xcr0;
	memcpy(&xcr0, &value, 8);
	return xcr0;
}

static inline void writeXCR0(struct XCR0 xcr0)
{
	uint64_t value;
	memcpy(&value, &xcr0, 8);
	uint32_t lo = (uint32_t) value;
	uint32_t hi = (uint32_t) (value >> 32);
	__asm__ volatile(
		"xsetbv"
		:
		: "c"(0U), "a"(lo), "d"(hi));
}