#include "arch/Features.h"

struct CPUFeatures g_Features = (struct CPUFeatures) {
	.FXSAVE     = false,
	.XSAVE      = false,
	.SSE1       = false,
	.SSE2       = false,
	.SSE3       = false,
	.SSSE3      = false,
	.SSE4_1     = false,
	.SSE4_2     = false,
	.SSE4A      = false,
	.AVX        = false,
	.AVX2       = false,
	.AVX512     = false,
	.ERMSB      = false,
	.XOP        = false,
	.FMA        = false,
	.FMA4       = false,
	.AVX512Exts = {
		.CD = false,
		.DQ = false,
		.BW = false,
	}
};
size_t g_XSaveSize = 0;