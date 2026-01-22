#include "Panic.h"
#include "Build.h"
#include <stdint.h>
#include <stdio.h>

#if BUILD_IS_ARCH_X86_64
	#include <arch/cpuid.h>
#endif

static const char* const s_ReasonStrings[] = {
	"CPU Exception",
	"Bad Boot"
};

extern void CPUHalt(void);

void HVPanic(enum HVPanicReason reason, const char* message)
{
	HVPanicFormatted(reason, "%s", message);
}

void HVPanicFormattedV(enum HVPanicReason reason, const char* format, va_list vlist)
{
	static const char asciiArt[] =
		"  (                                 )           (\n"
		"  )\\ )                           ( /(           )\\ )\n"
		" (()/(   (         (   (      (  )\\()) (   (   (()/(    )        (\n"
		"  /(_)) ))\\  (    ))\\  )(    ))\\((_)\\  )\\  )\\   /(_))( /(   (    )\\   (\n"
		" (_))  /((_) )\\  /((_)(()\\  /((_)_((_)((_)((_) (_))  )(_))  )\\ )((_)  )\\\n"
		" / __|(_))  ((_)(_))(  ((_)(_)) | || |\\ \\ / /  | _ \\((_)_  _(_/( (_) ((_)\n"
		" \\__ \\/ -_)/ _| | || || '_|/ -_)| __ | \\ V /   |  _// _` || ' \\))| |/ _|\n"
		" |___/\\___|\\__|  \\_,_||_|  \\___||_||_|  \\_/    |_|  \\__,_||_||_| |_|\\__|";

#if BUILD_IS_ARCH_X86_64
	char cpuVendor[12];
	cpuid(0, nullptr, (uint32_t*) &cpuVendor[0], (uint32_t*) &cpuVendor[8], (uint32_t*) &cpuVendor[4]);

	char brand[48];
	cpuid(0x8000'0002, (uint32_t*) &brand[0], (uint32_t*) &brand[4], (uint32_t*) &brand[8], (uint32_t*) &brand[12]);
	cpuid(0x8000'0003, (uint32_t*) &brand[16], (uint32_t*) &brand[20], (uint32_t*) &brand[24], (uint32_t*) &brand[28]);
	cpuid(0x8000'0004, (uint32_t*) &brand[32], (uint32_t*) &brand[36], (uint32_t*) &brand[40], (uint32_t*) &brand[44]);
#else
	const char cpuVendor[] = "Unknown";
	const char brand[]     = "Unknown";
#endif

	const char* reasonString = reason >= 0 && reason <= HVPanicBadBoot ? s_ReasonStrings[reason] : "Unknown";

	va_list vlist2;
	va_copy(vlist2, vlist);
	printf(
		"\n%s\n\n"
		"SecureHV Panic...\n"
		"Crash is on CPU %d. Reason %s.\n"
		"Currently running on a %s.\n"
		"Information on the crash is below:\n"
		"  %Ls\n",
		asciiArt,
		0,
		reasonString,
		brand,
		format,
		(va_list*) &vlist2);
	va_end(vlist2);

	struct stack_frame
	{
		struct stack_frame* down;
		uintptr_t           rip;
	};

	struct stack_frame* cur = __builtin_frame_address(0);
	if (cur->down)
		cur = cur->down;
	printf("Stack trace:\n");
	size_t frameIndex = 1;
	while (cur)
	{
		uintptr_t pc = cur->rip;
		printf("%zu %p\n", frameIndex, (void*) pc);
		cur = cur->down;
		++frameIndex;
	}

	while (true)
		CPUHalt();
}
