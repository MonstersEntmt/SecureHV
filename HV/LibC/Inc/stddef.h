#pragma once

#include <arch/stddef.h>

typedef __arch_size_t      size_t;
typedef __arch_uptrdiff_t  uptrdiff_t;
typedef __arch_ssize_t     ssize_t;
typedef __arch_ptrdiff_t   ptrdiff_t;
typedef __arch_max_align_t max_align_t;

#define SIZE_C(X)     __ARCH_SIZE_C(X)
#define UPTRDIFF_C(X) __ARCH_UPTRDIFF_C(X)
#define SSIZE_C(X)    __ARCH_SSIZE_C(X)
#define PTRDIFF_C(X)  __ARCH_PTRDIFF_C(X)

#define SIZE_WIDTH     __ARCH_SIZE_WIDTH
#define UPTRDIFF_WIDTH __ARCH_UPTRDIFF_WIDTH
#define SSIZE_WIDTH    __ARCH_SSIZE_WIDTH
#define PTRDIFF_WIDTH  __ARCH_PTRDIFF_WIDTH

#define SIZE_MIN     __ARCH_SIZE_MIN
#define UPTRDIFF_MIN __ARCH_UPTRDIFF_MIN
#define SSIZE_MIN    __ARCH_SSIZE_MIN
#define PTRDIFF_MIN  __ARCH_PTRDIFF_MIN

#define SIZE_MAX     __ARCH_SIZE_MAX
#define UPTRDIFF_MAX __ARCH_UPTRDIFF_MAX
#define SSIZE_MAX    __ARCH_SSIZE_MAX
#define PTRDIFF_MAX  __ARCH_PTRDIFF_MAX

#define NULL           nullptr
#define offsetof(s, m) __builtin_offsetof(s, m)