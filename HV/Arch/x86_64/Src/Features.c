#include "arch/Features.h"
#include "arch/cpuids.h"
#include "arch/cr.h"
#include "arch/msr.h"
#include "DebugCon.h"
#include "Log.h"
#include <Panic.h>
#include <string.h>

struct CPUFeatures g_Features = {};

void ArchDetectAndEnableFeatures(void)
{
	DebugCon_Init();

	struct CR0 cr0 = readCR0();
	cr0.EM         = false;
	cr0.MP         = true;
	writeCR0(cr0);

	struct CPUID_0x80000001_0x00 leaf0x80000001 = getCPUID_0x80000001_0x00();
	if (!leaf0x80000001.NX)
		HVPanic(HVPanicBadBoot, "Requires No-Execute page protection support on x86-64");
	struct CPUID_0x00000001_0x00 leaf0x00000001 = getCPUID_0x00000001_0x00();
	if (!leaf0x00000001.FXSR)
		HVPanic(HVPanicBadBoot, "Requires FXSAVE and FXRSTOR support on x86-64");
	if (!leaf0x00000001.XSAVE)
		HVPanic(HVPanicBadBoot, "Requires XSAVE support on x86-64");
	wrmsr(0xC0000080, rdmsr(0xC0000080) | 0x800);
	struct CR4 cr4  = readCR4();
	cr4.OSFXSR      = true;
	cr4.OSXMMEXCEPT = true;
	cr4.OSXSAVE     = true;
	writeCR4(cr4);

	struct CPUID_0x0000000D_0x00 leaf0x0000000D = getCPUID_0x0000000D_0x00();

	struct XCR0 xcr0 = readXCR0();
	xcr0.X87         = true;
	xcr0.SSE         = true;
	if (leaf0x0000000D.XCR0_AVX)
		xcr0.AVX = true;
	if (leaf0x0000000D.XCR0_AVX512_OPMASK)
		xcr0.AVX512_OPMASK = true;
	if (leaf0x0000000D.XCR0_AVX512_ZMM_HI256)
		xcr0.AVX512_ZMM_hI256 = true;
	if (leaf0x0000000D.XCR0_AVX512_HI16_ZMM)
		xcr0.AVX512_HI16_ZMM = true;
	writeXCR0(xcr0);

	struct CPUID_0x00000007_0x00 leaf0x00000007_0x00 = getCPUID_0x00000007_0x00();
	struct CPUID_0x00000007_0x01 leaf0x00000007_0x01 = getCPUID_0x00000007_0x01();
	leaf0x0000000D                                   = getCPUID_0x0000000D_0x00();

	g_Features.SSE.SSE1               = leaf0x00000001.SSE;
	g_Features.SSE.SSE2               = leaf0x00000001.SSE2;
	g_Features.SSE.SSE3               = leaf0x00000001.SSE3;
	g_Features.SSE.SSSE3              = leaf0x00000001.SSSE3;
	g_Features.SSE.SSE4_1             = leaf0x00000001.SSE4_1;
	g_Features.SSE.SSE4_2             = leaf0x00000001.SSE4_2;
	g_Features.SSE.SSE4A              = leaf0x80000001.SSE4A;
	g_Features.AVX.AVX                = leaf0x00000001.AVX;
	g_Features.AVX.AVX2               = leaf0x00000007_0x00.AVX2;
	g_Features.AVX.AVX512F            = leaf0x00000007_0x00.AVX512F;
	g_Features.AVX.AVX512DQ           = leaf0x00000007_0x00.AVX512DQ;
	g_Features.AVX.AVX512IFMA         = leaf0x00000007_0x00.AVX512IFMA;
	g_Features.AVX.AVX512PF           = leaf0x00000007_0x00.AVX512PF;
	g_Features.AVX.AVX512ER           = leaf0x00000007_0x00.AVX512ER;
	g_Features.AVX.AVX512CD           = leaf0x00000007_0x00.AVX512CD;
	g_Features.AVX.AVX512BW           = leaf0x00000007_0x00.AVX512BW;
	g_Features.AVX.AVX512VL           = leaf0x00000007_0x00.AVX512VL;
	g_Features.AVX.AVX512VBMI         = leaf0x00000007_0x00.AVX512VBMI;
	g_Features.AVX.AVX512VBMI2        = leaf0x00000007_0x00.AVX512_VBMI2;
	g_Features.AVX.AVX512VNNI         = leaf0x00000007_0x00.AVX512_VNNI;
	g_Features.AVX.AVX512BITALG       = leaf0x00000007_0x00.AVX512_BITALG;
	g_Features.AVX.AVX512VPOPCNTDQ    = leaf0x00000007_0x00.AVX512_VPOPCNTDQ;
	g_Features.AVX.AVX5124VNNIW       = leaf0x00000007_0x00.AVX512_4VNNIW;
	g_Features.AVX.AVX5124FMAPS       = leaf0x00000007_0x00.AVX512_4FMAPS;
	g_Features.AVX.AVX512VP2INTERSECT = leaf0x00000007_0x00.AVX512_VP2INTERSECT;
	g_Features.AVX.AVX512FP16         = leaf0x00000007_0x00.AVX512_FP16;
	g_Features.AVX.AVX512BF16         = leaf0x00000007_0x01.AVX512_BF16;
	g_Features.ERMSB                  = leaf0x00000007_0x00.ERMS;
	g_Features.FMA                    = leaf0x00000001.FMA;

	g_Features.XSaveSize = (size_t) leaf0x0000000D.XSAVE_SZ_XCR0;

	{
		struct CPUID_0x00000000_0x00 leaf0x00000000 = getCPUID_0x00000000_0x00();
		memcpy(g_Features.Vendor + 0, &leaf0x00000000.CPU_VENDORID_0, 4);
		memcpy(g_Features.Vendor + 4, &leaf0x00000000.CPU_VENDORID_1, 4);
		memcpy(g_Features.Vendor + 8, &leaf0x00000000.CPU_VENDORID_2, 4);
		g_Features.Vendor[12] = '\0';
	}

	{
		struct CPUID_0x80000002_0x00 leaf0x80000002 = getCPUID_0x80000002_0x00();
		struct CPUID_0x80000003_0x00 leaf0x80000003 = getCPUID_0x80000003_0x00();
		struct CPUID_0x80000004_0x00 leaf0x80000004 = getCPUID_0x80000004_0x00();
		memcpy(g_Features.Brand + 0, &leaf0x80000002.CPU_BRANDID_0, 4);
		memcpy(g_Features.Brand + 4, &leaf0x80000002.CPU_BRANDID_1, 4);
		memcpy(g_Features.Brand + 8, &leaf0x80000002.CPU_BRANDID_2, 4);
		memcpy(g_Features.Brand + 12, &leaf0x80000002.CPU_BRANDID_3, 4);
		memcpy(g_Features.Brand + 16, &leaf0x80000003.CPU_BRANDID_4, 4);
		memcpy(g_Features.Brand + 20, &leaf0x80000003.CPU_BRANDID_5, 4);
		memcpy(g_Features.Brand + 24, &leaf0x80000003.CPU_BRANDID_6, 4);
		memcpy(g_Features.Brand + 28, &leaf0x80000003.CPU_BRANDID_7, 4);
		memcpy(g_Features.Brand + 32, &leaf0x80000004.CPU_BRANDID_8, 4);
		memcpy(g_Features.Brand + 36, &leaf0x80000004.CPU_BRANDID_9, 4);
		memcpy(g_Features.Brand + 40, &leaf0x80000004.CPU_BRANDID_10, 4);
		memcpy(g_Features.Brand + 44, &leaf0x80000004.CPU_BRANDID_11, 4);
		g_Features.Brand[48] = '\0';
	}

	LogInfoFormatted(
		"CPUFeatures:\n"
		"  Vendor    %s\n"
		"  Brand     %s\n"
		"  XSaveSize %zu Bytes\n"
		"  ERMSB     %b\n"
		"  FMA       %b\n"
		"  SSE:\n"
		"    SSE1    %b\n"
		"    SSE2    %b\n"
		"    SSE3    %b\n"
		"    SSSE3   %b\n"
		"    SSE4.1  %b\n"
		"    SSE4.2  %b\n"
		"    SSE4A   %b\n"
		"  AVX:\n"
		"    AVX     %b\n"
		"    AVX2    %b\n"
		"    AVX512\n"
		"    .F            %b\n"
		"    .DQ           %b\n"
		"    .IFMA         %b\n"
		"    .PF           %b\n"
		"    .ER           %b\n"
		"    .CD           %b\n"
		"    .BW           %b\n"
		"    .VL           %b\n"
		"    .VBMI         %b\n"
		"    .VBMI2        %b\n"
		"    .VNNI         %b\n"
		"    .BITALG       %b\n"
		"    .VPOPCNTDQ    %b\n"
		"    .4VNNIW       %b\n"
		"    .4FMAPS       %b\n"
		"    .VP2INTERSECT %b\n"
		"    .FP16         %b\n"
		"    .BF16         %b\n",
		g_Features.Vendor,
		g_Features.Brand,
		g_Features.XSaveSize,
		g_Features.ERMSB,
		g_Features.FMA,
		g_Features.SSE.SSE1,
		g_Features.SSE.SSE2,
		g_Features.SSE.SSE3,
		g_Features.SSE.SSSE3,
		g_Features.SSE.SSE4_1,
		g_Features.SSE.SSE4_2,
		g_Features.SSE.SSE4A,
		g_Features.AVX.AVX,
		g_Features.AVX.AVX2,
		g_Features.AVX.AVX512F,
		g_Features.AVX.AVX512DQ,
		g_Features.AVX.AVX512IFMA,
		g_Features.AVX.AVX512PF,
		g_Features.AVX.AVX512ER,
		g_Features.AVX.AVX512CD,
		g_Features.AVX.AVX512BW,
		g_Features.AVX.AVX512VL,
		g_Features.AVX.AVX512VBMI,
		g_Features.AVX.AVX512VBMI2,
		g_Features.AVX.AVX512VNNI,
		g_Features.AVX.AVX512BITALG,
		g_Features.AVX.AVX512VPOPCNTDQ,
		g_Features.AVX.AVX5124VNNIW,
		g_Features.AVX.AVX5124FMAPS,
		g_Features.AVX.AVX512VP2INTERSECT,
		g_Features.AVX.AVX512FP16,
		g_Features.AVX.AVX512BF16);
}