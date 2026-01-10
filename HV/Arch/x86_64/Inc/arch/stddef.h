#pragma once

typedef unsigned long __arch_size_t;
typedef unsigned long __arch_uptrdiff_t;
typedef long          __arch_ssize_t;
typedef long          __arch_ptrdiff_t;
typedef long double   __arch_max_align_t;

#define __ARCH_SIZE_C(X)     X##UL
#define __ARCH_UPTRDIFF_C(X) X##UL
#define __ARCH_SSIZE_C(X)    X##L
#define __ARCH_PTRDIFF_C(X)  X##L

#define __ARCH_SIZE_WIDTH     64
#define __ARCH_UPTRDIFF_WIDTH 64
#define __ARCH_SSIZE_WIDTH    64
#define __ARCH_PTRDIFF_WIDTH  64

#define __ARCH_SIZE_MIN     __ARCH_SIZE_C(0)
#define __ARCH_UPTRDIFF_MIN __ARCH_UPTRDIFF_C(0)
#define __ARCH_SSIZE_MIN    __ARCH_SSIZE_C(-9223372036854775808)
#define __ARCH_PTRDIFF_MIN  __ARCH_PTRDIFF_C(-9223372036854775808)

#define __ARCH_SIZE_MAX     __ARCH_SIZE_C(0xFFFF'FFFF'FFFF'FFFF)
#define __ARCH_UPTRDIFF_MAX __ARCH_UPTRDIFF_C(0xFFFF'FFFF'FFFF'FFFF)
#define __ARCH_SSIZE_MAX    __ARCH_SSIZE_C(0x7FFF'FFFF'FFFF'FFFF)
#define __ARCH_PTRDIFF_MAX  __ARCH_PTRDIFF_C(0x7FFF'FFFF'FFFF'FFFF)