#pragma once

#include "stddef.h"

void* memset(void* dest, int c, size_t count);
void* memcpy(void* dest, const void* src, size_t count);
void* memmove(void* dest, const void* src, size_t count);