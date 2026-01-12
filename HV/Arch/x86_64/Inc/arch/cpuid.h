#pragma once

#include <stdint.h>

#define __cpuid(__leaf, __eax, __ebx, __ecx, __edx)            \
	__asm("  xchg{q|}  {%%|}rbx,%q1\n"                         \
		  "  cpuid\n"                                          \
		  "  xchg{q|}  {%%|}rbx,%q1"                           \
		  : "=a"(__eax), "=r"(__ebx), "=c"(__ecx), "=d"(__edx) \
		  : "0"(__leaf))
#define __cpuid_count(__leaf, __count, __eax, __ebx, __ecx, __edx) \
	__asm("  xchg{q|}  {%%|}rbx,%q1\n"                             \
		  "  cpuid\n"                                              \
		  "  xchg{q|}  {%%|}rbx,%q1"                               \
		  : "=a"(__eax), "=r"(__ebx), "=c"(__ecx), "=d"(__edx)     \
		  : "0"(__leaf), "2"(__count))

static inline void cpuid(uint32_t leaf, uint32_t* eax, uint32_t* ebx, uint32_t* ecx, uint32_t* edx)
{
	uint32_t tEax, tEbx, tEcx, tEdx;
	__cpuid(leaf, tEax, tEbx, tEcx, tEdx);
	if (eax)
		*eax = tEax;
	if (ebx)
		*ebx = tEbx;
	if (ecx)
		*ecx = tEcx;
	if (edx)
		*edx = tEdx;
}
static inline void cpuid_count(uint32_t leaf, uint32_t count, uint32_t* eax, uint32_t* ebx, uint32_t* ecx, uint32_t* edx)
{
	uint32_t tEax, tEbx, tEcx, tEdx;
	__cpuid_count(leaf, count, tEax, tEbx, tEcx, tEdx);
	if (eax)
		*eax = tEax;
	if (ebx)
		*ebx = tEbx;
	if (ecx)
		*ecx = tEcx;
	if (edx)
		*edx = tEdx;
}