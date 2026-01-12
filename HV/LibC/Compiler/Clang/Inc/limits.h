#pragma once

#define BOOL_WIDTH __BOOL_WIDTH__
#define BOOL_MAX   __BOOL_MAX__
#define CHAR_BIT   __CHAR_BIT__
#define MB_LEN_MAX 1
#define CHAR_WIDTH CHAR_BIT
#ifdef __CHAR_UNSIGNED__
	#define CHAR_MIN 0
	#define CHAR_MAX (__SCHAR_MAX__ * 2 + 1)
#else
	#define CHAR_MIN (-__SCHAR_MAX__ - 1)
	#define CHAR_MAX __SCHAR_MAX__
#endif

#define SCHAR_WIDTH CHAR_BIT
#define SHRT_WIDTH  __SHRT_WIDTH__
#define INT_WIDTH   __INT_WIDTH__
#define LONG_WIDTH  __LONG_WIDTH__
#define LLONG_WIDTH __LLONG_WIDTH__

#define SCHAR_MIN (-__SCHAR_MAX__ - 1)
#define SHRT_MIN  (-__SHRT_MAX__ - 1)
#define INT_MIN   (-__INT_MAX__ - 1)
#define LONG_MIN  (-__LONG_MAX__ - 1)
#define LLONG_MIN (-__LONG_LONG_MAX__ - 1)

#define SCHAR_MAX __SCHAR_MAX__
#define SHRT_MAX  __SHRT_MAX__
#define INT_MAX   __INT_MAX__
#define LONG_MAX  __LONG_MAX__
#define LLONG_MAX __LONG_LONG_MAX__

#define UCHAR_WIDTH  CHAR_BIT
#define USHRT_WIDTH  __SHRT_WIDTH__
#define UINT_WIDTH   __INT_WIDTH__
#define ULONG_WIDTH  __LONG_WIDTH__
#define ULLONG_WIDTH __LLONG_WIDTH__

#define UCHAR_MAX (__SCHAR_MAX__ * 2 + 1)
#if __SHRT_WIDTH__ < __INT_WIDTH__
	#define USHRT_MAX (__SHRT_MAX__ * 2 + 1)
#else
	#define USHRT_MAX (__SHRT_MAX__ * 2U + 1U)
#endif
#define UINT_MAX   (__INT_MAX__ * 2U + 1U)
#define ULONG_MAX  (__LONG_MAX__ * 2UL + 1UL)
#define ULLONG_MAX (__LONG_LONG_MAX__ * 2ULL + 1ULL)

#define BITINT_MAXWIDTH __BITINT_MAXWIDTH__
