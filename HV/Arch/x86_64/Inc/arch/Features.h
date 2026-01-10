#pragma once

#include <stddef.h>
#include <stdint.h>

struct AVX512Extensions
{
	uint8_t CD : 1;
	uint8_t DQ : 1;
	uint8_t BW : 1;
};

struct CPUFeatures
{
	uint8_t FXSAVE : 1;
	uint8_t XSAVE  : 1;
	uint8_t SSE1   : 1;
	uint8_t SSE2   : 1;
	uint8_t SSE3   : 1;
	uint8_t SSSE3  : 1;
	uint8_t SSE4_1 : 1;
	uint8_t SSE4_2 : 1;
	uint8_t SSE4A  : 1;
	uint8_t AVX    : 1;
	uint8_t AVX2   : 1;
	uint8_t AVX512 : 1;
	uint8_t ERMSB  : 1;
	uint8_t XOP    : 1;
	uint8_t FMA    : 1;
	uint8_t FMA4   : 1;

	struct AVX512Extensions AVX512Exts;
};

extern struct CPUFeatures g_Features;
extern size_t             g_XSaveSize;

void ArchDetectAndEnableFeatures(void);