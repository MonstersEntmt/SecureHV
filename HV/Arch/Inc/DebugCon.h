#pragma once

#include <Build.h>
#include <stddef.h>

#if BUILD_IS_CONFIG_DEBUG
void DebugCon_Init();
void DebugCon_WriteChar(char c);
void DebugCon_WriteChars(const char* str, size_t count);
#endif