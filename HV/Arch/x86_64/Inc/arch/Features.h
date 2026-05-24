#pragma once

#include <stddef.h>
#include <stdint.h>

struct SSEExtensions
{
	uint8_t SSE1   : 1;
	uint8_t SSE2   : 1;
	uint8_t SSE3   : 1;
	uint8_t SSSE3  : 1;
	uint8_t SSE4_1 : 1;
	uint8_t SSE4_2 : 1;
	uint8_t SSE4A  : 1;
};

struct AVXExtensions
{
	uint8_t AVX                : 1;
	uint8_t AVX2               : 1;
	uint8_t AVX512F            : 1;
	uint8_t AVX512DQ           : 1;
	uint8_t AVX512IFMA         : 1;
	uint8_t AVX512PF           : 1;
	uint8_t AVX512ER           : 1;
	uint8_t AVX512CD           : 1;
	uint8_t AVX512BW           : 1;
	uint8_t AVX512VL           : 1;
	uint8_t AVX512VBMI         : 1;
	uint8_t AVX512VBMI2        : 1;
	uint8_t AVX512VNNI         : 1;
	uint8_t AVX512BITALG       : 1;
	uint8_t AVX512VPOPCNTDQ    : 1;
	uint8_t AVX5124VNNIW       : 1;
	uint8_t AVX5124FMAPS       : 1;
	uint8_t AVX512VP2INTERSECT : 1;
	uint8_t AVX512FP16         : 1;
	uint8_t AVX512BF16         : 1;
};

struct CPUFeatures
{
	struct SSEExtensions SSE;
	struct AVXExtensions AVX;
	uint8_t              ERMSB : 1;
	uint8_t              FMA   : 1;

	size_t XSaveSize;

	char Vendor[13];
	char Brand[49];
};

extern struct CPUFeatures g_Features;