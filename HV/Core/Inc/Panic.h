#pragma once

enum HVPanicReason
{
	HVPanicCPUException,
	HVPanicMissingFeatures
};

[[noreturn]] void CPUHalt(void);
[[noreturn]] void HVPanic(enum HVPanicReason reason, const char* format, ...);