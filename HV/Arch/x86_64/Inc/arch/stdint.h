#pragma once

typedef signed char    __arch_int8_t;
typedef short          __arch_int16_t;
typedef int            __arch_int32_t;
typedef long           __arch_int64_t;
typedef __arch_int8_t  __arch_int_fast8_t;
typedef __arch_int16_t __arch_int_fast16_t;
typedef __arch_int32_t __arch_int_fast32_t;
typedef __arch_int64_t __arch_int_fast64_t;
typedef __arch_int8_t  __arch_int_least8_t;
typedef __arch_int16_t __arch_int_least16_t;
typedef __arch_int32_t __arch_int_least32_t;
typedef __arch_int64_t __arch_int_least64_t;
typedef __arch_int64_t __arch_intmax_t;
typedef __arch_int64_t __arch_intptr_t;

typedef unsigned char   __arch_uint8_t;
typedef unsigned short  __arch_uint16_t;
typedef unsigned int    __arch_uint32_t;
typedef unsigned long   __arch_uint64_t;
typedef __arch_uint8_t  __arch_uint_fast8_t;
typedef __arch_uint16_t __arch_uint_fast16_t;
typedef __arch_uint32_t __arch_uint_fast32_t;
typedef __arch_uint64_t __arch_uint_fast64_t;
typedef __arch_uint8_t  __arch_uint_least8_t;
typedef __arch_uint16_t __arch_uint_least16_t;
typedef __arch_uint32_t __arch_uint_least32_t;
typedef __arch_uint64_t __arch_uint_least64_t;
typedef __arch_uint64_t __arch_uintmax_t;
typedef __arch_uint64_t __arch_uintptr_t;

#define __ARCH_INT8_C(X)    X
#define __ARCH_INT16_C(X)   X
#define __ARCH_INT32_C(X)   X
#define __ARCH_INT64_C(X)   X##L
#define __ARCH_INTMAX_C(X)  __ARCH_INT64_C(X)
#define __ARCH_UINT8_C(X)   X##U
#define __ARCH_UINT16_C(X)  X##U
#define __ARCH_UINT32_C(X)  X##U
#define __ARCH_UINT64_C(X)  X##UL
#define __ARCH_UINTMAX_C(X) __ARCH_UINT64_C(X)

#define __ARCH_INT8_WIDTH        8
#define __ARCH_INT16_WIDTH       16
#define __ARCH_INT32_WIDTH       32
#define __ARCH_INT64_WIDTH       64
#define __ARCH_INT_FAST8_WIDTH   __ARCH_INT8_WIDTH
#define __ARCH_INT_FAST16_WIDTH  __ARCH_INT16_WIDTH
#define __ARCH_INT_FAST32_WIDTH  __ARCH_INT32_WIDTH
#define __ARCH_INT_FAST64_WIDTH  __ARCH_INT64_WIDTH
#define __ARCH_INT_LEAST8_WIDTH  __ARCH_INT8_WIDTH
#define __ARCH_INT_LEAST16_WIDTH __ARCH_INT16_WIDTH
#define __ARCH_INT_LEAST32_WIDTH __ARCH_INT32_WIDTH
#define __ARCH_INT_LEAST64_WIDTH __ARCH_INT64_WIDTH
#define __ARCH_INTMAX_WIDTH      __ARCH_INT64_WIDTH
#define __ARCH_INTPTR_WIDTH      __ARCH_INT64_WIDTH

#define __ARCH_UINT8_WIDTH        __ARCH_INT8_WIDTH
#define __ARCH_UINT16_WIDTH       __ARCH_INT16_WIDTH
#define __ARCH_UINT32_WIDTH       __ARCH_INT32_WIDTH
#define __ARCH_UINT64_WIDTH       __ARCH_INT64_WIDTH
#define __ARCH_UINT_FAST8_WIDTH   __ARCH_INT_FAST8_WIDTH
#define __ARCH_UINT_FAST16_WIDTH  __ARCH_INT_FAST16_WIDTH
#define __ARCH_UINT_FAST32_WIDTH  __ARCH_INT_FAST32_WIDTH
#define __ARCH_UINT_FAST64_WIDTH  __ARCH_INT_FAST64_WIDTH
#define __ARCH_UINT_LEAST8_WIDTH  __ARCH_INT_LEAST8_WIDTH
#define __ARCH_UINT_LEAST16_WIDTH __ARCH_INT_LEAST16_WIDTH
#define __ARCH_UINT_LEAST32_WIDTH __ARCH_INT_LEAST32_WIDTH
#define __ARCH_UINT_LEAST64_WIDTH __ARCH_INT_LEAST64_WIDTH
#define __ARCH_UINTMAX_WIDTH      __ARCH_INTMAX_WIDTH
#define __ARCH_UINTPTR_WIDTH      __ARCH_INTPTR_WIDTH

#define __ARCH_INT8_MIN        __ARCH_INT8_C(-128)
#define __ARCH_INT16_MIN       __ARCH_INT16_C(-32768)
#define __ARCH_INT32_MIN       __ARCH_INT32_C(-2147483648)
#define __ARCH_INT64_MIN       __ARCH_INT64_C(-9223372036854775808)
#define __ARCH_INT_FAST8_MIN   __ARCH_INT8_MIN
#define __ARCH_INT_FAST16_MIN  __ARCH_INT16_MIN
#define __ARCH_INT_FAST32_MIN  __ARCH_INT32_MIN
#define __ARCH_INT_FAST64_MIN  __ARCH_INT64_MIN
#define __ARCH_INT_LEAST8_MIN  __ARCH_INT8_MIN
#define __ARCH_INT_LEAST16_MIN __ARCH_INT16_MIN
#define __ARCH_INT_LEAST32_MIN __ARCH_INT32_MIN
#define __ARCH_INT_LEAST64_MIN __ARCH_INT64_MIN
#define __ARCH_INTMAX_MIN      __ARCH_INT64_MIN
#define __ARCH_INTPTR_MIN      __ARCH_INT64_MIN

#define __ARCH_UINT8_MIN        __ARCH_UINT8_C(0)
#define __ARCH_UINT16_MIN       __ARCH_UINT16_C(0)
#define __ARCH_UINT32_MIN       __ARCH_UINT32_C(0)
#define __ARCH_UINT64_MIN       __ARCH_UINT64_C(0)
#define __ARCH_UINT_FAST8_MIN   __ARCH_UINT8_MIN
#define __ARCH_UINT_FAST16_MIN  __ARCH_UINT16_MIN
#define __ARCH_UINT_FAST32_MIN  __ARCH_UINT32_MIN
#define __ARCH_UINT_FAST64_MIN  __ARCH_UINT64_MIN
#define __ARCH_UINT_LEAST8_MIN  __ARCH_UINT8_MIN
#define __ARCH_UINT_LEAST16_MIN __ARCH_UINT16_MIN
#define __ARCH_UINT_LEAST32_MIN __ARCH_UINT32_MIN
#define __ARCH_UINT_LEAST64_MIN __ARCH_UINT64_MIN
#define __ARCH_UINTMAX_MIN      __ARCH_UINT64_MIN
#define __ARCH_UINTPTR_MIN      __ARCH_UINT64_MIN

#define __ARCH_INT8_MAX        __ARCH_INT8_C(0x7F)
#define __ARCH_INT16_MAX       __ARCH_INT16_C(0x7FFF)
#define __ARCH_INT32_MAX       __ARCH_INT32_C(0x7FFF'FFFF)
#define __ARCH_INT64_MAX       __ARCH_INT64_C(0x7FFF'FFFF'FFFF'FFFF)
#define __ARCH_INT_FAST8_MAX   __ARCH_INT8_MAX
#define __ARCH_INT_FAST16_MAX  __ARCH_INT16_MAX
#define __ARCH_INT_FAST32_MAX  __ARCH_INT32_MAX
#define __ARCH_INT_FAST64_MAX  __ARCH_INT64_MAX
#define __ARCH_INT_LEAST8_MAX  __ARCH_INT8_MAX
#define __ARCH_INT_LEAST16_MAX __ARCH_INT16_MAX
#define __ARCH_INT_LEAST32_MAX __ARCH_INT32_MAX
#define __ARCH_INT_LEAST64_MAX __ARCH_INT64_MAX
#define __ARCH_INTMAX_MAX      __ARCH_INT64_MAX
#define __ARCH_INTPTR_MAX      __ARCH_INT64_MAX

#define __ARCH_UINT8_MAX        __ARCH_UINT8_C(0xFF)
#define __ARCH_UINT16_MAX       __ARCH_UINT16_C(0xFFFF)
#define __ARCH_UINT32_MAX       __ARCH_UINT32_C(0xFFFF'FFFF)
#define __ARCH_UINT64_MAX       __ARCH_UINT64_C(0xFFFF'FFFF'FFFF'FFFF)
#define __ARCH_UINT_FAST8_MAX   __ARCH_UINT8_MAX
#define __ARCH_UINT_FAST16_MAX  __ARCH_UINT16_MAX
#define __ARCH_UINT_FAST32_MAX  __ARCH_UINT32_MAX
#define __ARCH_UINT_FAST64_MAX  __ARCH_UINT64_MAX
#define __ARCH_UINT_LEAST8_MAX  __ARCH_UINT8_MAX
#define __ARCH_UINT_LEAST16_MAX __ARCH_UINT16_MAX
#define __ARCH_UINT_LEAST32_MAX __ARCH_UINT32_MAX
#define __ARCH_UINT_LEAST64_MAX __ARCH_UINT64_MAX
#define __ARCH_UINTMAX_MAX      __ARCH_UINT64_MAX
#define __ARCH_UINTPTR_MAX      __ARCH_UINT64_MAX