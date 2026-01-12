#include "arch/Features.h"
#include "Log.h"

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

extern void ArchDetectAndEnableFeaturesImpl(void);

void ArchDetectAndEnableFeatures(void)
{
	ArchDetectAndEnableFeaturesImpl();

	LogInfoFormatted(
		"Features:\n"
		"  FXSAVE %b\n"
		"  XSAVE  %b\n"
		"  SSE1   %b\n"
		"  SSE2   %b\n"
		"  SSE3   %b\n"
		"  SSSE3  %b\n"
		"  SSE4_1 %b\n"
		"  SSE4_2 %b\n"
		"  SSE4A  %b\n"
		"  ERMSB  %b\n"
		"  XOP    %b\n"
		"  FMA    %b\n"
		"  FMA4   %b\n"
		"  AVX    %b\n"
		"  AVX2   %b\n"
		"  AVX512 %b\n"
		"  .CD    %b\n"
		"  .DQ    %b\n"
		"  .BW    %b\n"
		"  XSave Size %zu Bytes",
		g_Features.FXSAVE,
		g_Features.XSAVE,
		g_Features.SSE1,
		g_Features.SSE2,
		g_Features.SSE3,
		g_Features.SSSE3,
		g_Features.SSE4_1,
		g_Features.SSE4_2,
		g_Features.SSE4A,
		g_Features.ERMSB,
		g_Features.XOP,
		g_Features.FMA,
		g_Features.FMA4,
		g_Features.AVX,
		g_Features.AVX2,
		g_Features.AVX512,
		g_Features.AVX512Exts.CD,
		g_Features.AVX512Exts.DQ,
		g_Features.AVX512Exts.BW,
		g_XSaveSize);
}