#include "string.h"
#include "stdint.h"

void* memcpy_reverse(void* dest, const void* src, size_t count);

void* memmove(void* dest, const void* src, size_t count)
{
	if (dest < src)
	{
		return memcpy(dest, src, count);
	}
	else
	{
		void*       destEnd = (uint8_t*) dest + count - 1;
		const void* srcEnd  = (const uint8_t*) src + count - 1;
		if (dest <= srcEnd && destEnd >= dest)
			return memcpy_reverse(destEnd, srcEnd, count);
		else
			return memcpy(dest, src, count);
	}
}