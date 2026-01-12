#pragma once

typedef struct
{
	long long   __clang_max_align_nonce1 __attribute__((__aligned__(__alignof__(long long))));
	long double __clang_max_align_nonce2 __attribute__((__aligned__(__alignof__(long double))));
} max_align_t;

#define NULL ((void*) 0)

typedef typeof(nullptr) nullptr_t;

#define offsetof(t, d) __builtin_offsetof(t, d)

typedef __PTRDIFF_TYPE__ ptrdiff_t;
typedef __PTRDIFF_TYPE__ ssize_t;
typedef __SIZE_TYPE__    uptrdiff_t;
typedef __SIZE_TYPE__    size_t;

#define unreachable() __builtin_unreachable()
