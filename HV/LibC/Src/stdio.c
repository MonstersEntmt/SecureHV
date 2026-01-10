#include "stdio.h"
#include "stddef.h"
#include "stdint.h"

extern void* g_LogUserdata;

bool logPutc(void* userdata, int ch);

bool pprintf_noop_putc([[maybe_unused]] void* userdata, [[maybe_unused]] int ch)
{
	return true;
}

ssize_t printf(const char* restrict format, ...)
{
	va_list vlist;
	va_start(vlist, format);
	ssize_t res = vpprintf(logPutc, g_LogUserdata, format, vlist);
	va_end(vlist);
	return res;
}

ssize_t vprintf(const char* restrict format, va_list vlist)
{
	return vpprintf(logPutc, g_LogUserdata, format, vlist);
}

struct pprintf_buf
{
	char* Cur;
	char* End;
};

bool pprintf_buf_putc(void* userdata, int ch)
{
	struct pprintf_buf* buf = (struct pprintf_buf*) userdata;
	if (buf->Cur == buf->End)
		return false;
	*buf->Cur++ = (char) (ch & 0x7F);
	return true;
}

ssize_t snprintf(char* buf, size_t bufSize, const char* restrict format, ...)
{
	struct pprintf_buf bufData = {
		.Cur = buf,
		.End = buf + bufSize
	};
	va_list vlist;
	va_start(vlist, format);
	ssize_t res = vpprintf(buf ? &pprintf_buf_putc : pprintf_noop_putc, buf ? &bufData : nullptr, format, vlist);
	va_end(vlist);
	return res;
}

ssize_t vsnprintf(char* buf, size_t bufSize, const char* restrict format, va_list vlist)
{
	struct pprintf_buf bufData = {
		.Cur = buf,
		.End = buf + bufSize
	};
	return vpprintf(buf ? &pprintf_buf_putc : pprintf_noop_putc, buf ? &bufData : nullptr, format, vlist);
}

ssize_t pprintf(__pprintf_putc putc, void* userdata, const char* restrict format, ...)
{
	va_list vlist;
	va_start(vlist, format);
	ssize_t res = vpprintf(putc, userdata, format, vlist);
	va_end(vlist);
	return res;
}

struct FormatOptions
{
	bool     LeftJustified;
	uint8_t  SignMode;
	bool     AltMode;
	bool     ZeroPad;
	uint32_t FieldWidth;
	int32_t  Precision;
	uint8_t  LengthMode;
	char     FormatChar;
};

static inline const char* ParseFormatOptions(const char* restrict fmt, struct FormatOptions* options, va_list* vlist)
{
	*options = (struct FormatOptions) {
		.LeftJustified = false,
		.SignMode      = 0,
		.AltMode       = false,
		.ZeroPad       = false,
		.FieldWidth    = 0,
		.Precision     = -1,
		.LengthMode    = 0,
		.FormatChar    = '\0'
	};

	char c = *fmt;
	while (true)
	{
		switch (c)
		{
		case '-': options->LeftJustified = true; break;
		case '+': options->SignMode = 1; break;
		case ' ': options->SignMode = 2; break;
		case '#': options->AltMode = true; break;
		case '0': options->ZeroPad = true; break;
		default: goto PRIMARY_BREAKOUT;
		}
		c = *++fmt;
		continue;
	PRIMARY_BREAKOUT:
		break;
	}

	while (true)
	{
		switch (c)
		{
		case '0':
		case '1':
		case '2':
		case '3':
		case '4':
		case '5':
		case '6':
		case '7':
		case '8':
		case '9':
			options->FieldWidth *= 10;
			options->FieldWidth += c - '0';
			break;
		case '*':
			options->FieldWidth = (uint32_t) va_arg(*vlist, int);
			break;
		default: goto FIELD_WIDTH_BREAKOUT;
		}
		c = *++fmt;
		continue;
	FIELD_WIDTH_BREAKOUT:
		break;
	}

	if (c == '.')
	{
		options->Precision = 0;
		c                  = *++fmt;
		while (true)
		{
			switch (c)
			{
			case '0':
			case '1':
			case '2':
			case '3':
			case '4':
			case '5':
			case '6':
			case '7':
			case '8':
			case '9':
				options->Precision *= 10;
				options->Precision += c - '0';
				break;
			case '*':
				options->Precision = (uint32_t) va_arg(*vlist, int);
				break;
			default: goto PRECISION_BREAKOUT;
			}
			c = *++fmt;
			continue;
		PRECISION_BREAKOUT:
			break;
		}
	}

	switch (c)
	{
	case 'h':
		c = *++fmt;
		switch (c)
		{
		case 'h':
			options->LengthMode = 0;
			c                   = *++fmt;
			break;
		default:
			options->LengthMode = 1;
			break;
		}
		break;
	case 'l':
		c = *++fmt;
		switch (c)
		{
		case 'l':
			options->LengthMode = 4;
			c                   = *++fmt;
			break;
		default:
			options->LengthMode = 3;
			break;
		}
		break;
	case 'j':
		options->LengthMode = 5;
		c                   = *++fmt;
		break;
	case 'z':
		options->LengthMode = 6;
		c                   = *++fmt;
		break;
	case 't':
		options->LengthMode = 7;
		c                   = *++fmt;
		break;
	case 'L':
		options->LengthMode = 8;
		c                   = *++fmt;
		break;
	}

	switch (c)
	{
	case '%':
	case 'b':
	case 'c':
	case 's':
	case 'd':
	case 'i':
	case 'o':
	case 'x':
	case 'X':
	case 'u':
	case 'f':
	case 'F':
	case 'e':
	case 'E':
	case 'a':
	case 'A':
	case 'g':
	case 'G':
	case 'n':
	case 'p':
		options->FormatChar = c;
		++fmt;
		break;
	}

	return fmt;
}

static inline void WritePadding(__pprintf_putc putc, void* userdata, size_t toPad, int ch, size_t* len)
{
	for (size_t i = 0; i < toPad; ++i)
	{
		if (putc(userdata, ch))
			++*len;
	}
}

static inline void WriteZeroPadding(__pprintf_putc putc, void* userdata, size_t toPad, size_t* len)
{
	WritePadding(putc, userdata, toPad, '0', len);
}

static inline void LeftSpacePad(__pprintf_putc putc, void* userdata, struct FormatOptions* options, size_t fieldLen, size_t* len)
{
	if (options->LeftJustified || options->FieldWidth <= fieldLen)
		return;
	WritePadding(putc, userdata, options->FieldWidth - fieldLen, ' ', len);
}

static inline void RightSpacePad(__pprintf_putc putc, void* userdata, struct FormatOptions* options, size_t fieldLen, size_t* len)
{
	if (!options->LeftJustified || options->FieldWidth <= fieldLen)
		return;
	WritePadding(putc, userdata, options->FieldWidth - fieldLen, ' ', len);
}

ssize_t vpprintf(__pprintf_putc putc, void* userdata, const char* restrict format, va_list vlist)
{
	static const char s_HexLowercase[] = "0123456789abcdef";
	static const char s_HexUppercase[] = "0123456789ABCDEF";

	size_t len = 0;

	const char* restrict fmtIter = format;

	while (*fmtIter)
	{
		if (*fmtIter != '%')
		{
			if (putc(userdata, *fmtIter++))
				++len;
			continue;
		}
		++fmtIter;
		if (*fmtIter == '\0')
			break;

		struct FormatOptions options;
		fmtIter = ParseFormatOptions(fmtIter, &options, (va_list*) &vlist);

		switch (options.FormatChar)
		{
		case '%': putc(userdata, '%'); break;
		case 'b':
		{
			int b = -1;
			switch (options.LengthMode)
			{
			case 0:
			case 1:
			case 2: b = va_arg(vlist, int); break;
			}
			b = !!b;
			LeftSpacePad(putc, userdata, &options, b ? 4 : 5, &len);
			if (b)
			{
				if (putc(userdata, 't'))
					++len;
				if (putc(userdata, 'r'))
					++len;
				if (putc(userdata, 'u'))
					++len;
				if (putc(userdata, 'e'))
					++len;
			}
			else
			{
				if (putc(userdata, 'f'))
					++len;
				if (putc(userdata, 'a'))
					++len;
				if (putc(userdata, 'l'))
					++len;
				if (putc(userdata, 's'))
					++len;
				if (putc(userdata, 'e'))
					++len;
			}
			RightSpacePad(putc, userdata, &options, b ? 4 : 5, &len);
			break;
		}
		case 'c':
		{
			int c = -1;
			switch (options.LengthMode)
			{
			case 0:
			case 1:
			case 2: c = va_arg(vlist, int); break;
			}
			bool valid = c >= 0 && c <= 0x7F;
			LeftSpacePad(putc, userdata, &options, valid, &len);
			if (valid)
			{
				if (putc(userdata, c))
					++len;
			}
			RightSpacePad(putc, userdata, &options, valid, &len);
			break;
		}
		case 's':
		{
			switch (options.LengthMode)
			{
			case 0:
			case 1:
			case 2:
			{
				const char* str     = va_arg(vlist, const char*);
				size_t      toWrite = 0;
				while (str[toWrite] != '\0') ++toWrite;
				if (options.Precision >= 0)
					toWrite = toWrite < options.Precision ? toWrite : options.Precision;
				LeftSpacePad(putc, userdata, &options, toWrite, &len);
				for (size_t i = 0; i < toWrite; ++i)
				{
					if (putc(userdata, str[i]))
						++len;
				}
				RightSpacePad(putc, userdata, &options, toWrite, &len);
				break;
			}
			case 8:
			{
				const char* subFormat = va_arg(vlist, const char*);
				va_list*    subVlist  = va_arg(vlist, va_list*);
				len                  += vpprintf(putc, userdata, subFormat, *subVlist);
				break;
			}
			}
			break;
		}
		case 'd':
		case 'i':
		{
			intmax_t v = 0;
			switch (options.LengthMode)
			{
			case 0:
			case 1:
			case 2: v = (intmax_t) va_arg(vlist, int); break;
			case 3: v = (intmax_t) va_arg(vlist, long); break;
			case 4: v = (intmax_t) va_arg(vlist, long long); break;
			case 5: v = (intmax_t) va_arg(vlist, intmax_t); break;
			case 6: v = (intmax_t) va_arg(vlist, ssize_t); break;
			case 7: v = (intmax_t) va_arg(vlist, ptrdiff_t); break;
			}
			if (options.Precision == 0 && v == 0)
			{
				if (options.FieldWidth)
					WritePadding(putc, userdata, options.FieldWidth, ' ', &len);
				break;
			}

			char   buf[21];
			bool   isNegative = v < 0;
			size_t start      = 20;
			buf[20]           = '\0';
			if (isNegative)
				v = -v;
			while (v)
			{
				intmax_t rem = v % 10;
				v           /= 10;
				buf[--start] = '0' + rem;
			}

			char signChar = '\0';

			size_t fieldLen     = 20 - start;
			size_t zeroPadCount = 0;
			if (options.Precision >= 0)
			{
				if (fieldLen < options.Precision)
				{
					zeroPadCount = options.Precision - fieldLen;
					fieldLen     = options.Precision;
				}
			}
			else if (options.ZeroPad & !options.LeftJustified && fieldLen < options.FieldWidth)
			{
				zeroPadCount = options.FieldWidth - fieldLen;
				fieldLen     = options.FieldWidth;
			}
			else if (fieldLen == 0)
			{
				zeroPadCount = 1;
				fieldLen     = 1;
			}

			switch (options.SignMode)
			{
			case 0:
				if (isNegative)
				{
					signChar = '-';
					if (zeroPadCount > 0)
						--zeroPadCount;
					else
						++fieldLen;
				}
				break;
			case 1:
				signChar = isNegative ? '-' : '+';
				if (zeroPadCount > 0)
					--zeroPadCount;
				else
					++fieldLen;
				break;
			case 2:
				signChar = isNegative ? '-' : ' ';
				if (zeroPadCount > 0)
					--zeroPadCount;
				else
					++fieldLen;
				break;
			}

			LeftSpacePad(putc, userdata, &options, fieldLen, &len);
			if (signChar != '\0')
			{
				if (putc(userdata, signChar))
					++len;
			}
			WriteZeroPadding(putc, userdata, zeroPadCount, &len);
			for (size_t i = 0; i < 20 - start; ++i)
			{
				if (putc(userdata, buf[start + i]))
					++len;
			}
			RightSpacePad(putc, userdata, &options, fieldLen, &len);
			break;
		}
		case 'u':
		{
			uintmax_t v = 0;
			switch (options.LengthMode)
			{
			case 0:
			case 1:
			case 2: v = (uintmax_t) va_arg(vlist, unsigned int); break;
			case 3: v = (uintmax_t) va_arg(vlist, unsigned long); break;
			case 4: v = (uintmax_t) va_arg(vlist, unsigned long long); break;
			case 5: v = (uintmax_t) va_arg(vlist, uintmax_t); break;
			case 6: v = (uintmax_t) va_arg(vlist, size_t); break;
			case 7: v = (uintmax_t) va_arg(vlist, uptrdiff_t); break;
			}
			if (options.Precision == 0 && v == 0)
			{
				if (options.FieldWidth)
					WritePadding(putc, userdata, options.FieldWidth, ' ', &len);
				break;
			}

			char   buf[21];
			size_t start = 20;
			buf[20]      = '\0';
			while (v)
			{
				intmax_t rem = v % 10;
				v           /= 10;
				buf[--start] = '0' + rem;
			}

			size_t fieldLen     = 20 - start;
			size_t zeroPadCount = 0;
			if (options.Precision >= 0)
			{
				if (fieldLen < options.Precision)
				{
					zeroPadCount = options.Precision - fieldLen;
					fieldLen     = options.Precision;
				}
			}
			else if (options.ZeroPad & !options.LeftJustified && fieldLen < options.FieldWidth)
			{
				zeroPadCount = options.FieldWidth - fieldLen;
				fieldLen     = options.FieldWidth;
			}
			else if (fieldLen == 0)
			{
				zeroPadCount = 1;
				fieldLen     = 1;
			}

			LeftSpacePad(putc, userdata, &options, fieldLen, &len);
			WriteZeroPadding(putc, userdata, zeroPadCount, &len);
			for (size_t i = 0; i < 20 - start; ++i)
			{
				if (putc(userdata, buf[start + i]))
					++len;
			}
			RightSpacePad(putc, userdata, &options, fieldLen, &len);
			break;
		}
		case 'o':
		{
			uintmax_t v = 0;
			switch (options.LengthMode)
			{
			case 0:
			case 1:
			case 2: v = (uintmax_t) va_arg(vlist, unsigned int); break;
			case 3: v = (uintmax_t) va_arg(vlist, unsigned long); break;
			case 4: v = (uintmax_t) va_arg(vlist, unsigned long long); break;
			case 5: v = (uintmax_t) va_arg(vlist, uintmax_t); break;
			case 6: v = (uintmax_t) va_arg(vlist, size_t); break;
			case 7: v = (uintmax_t) va_arg(vlist, uptrdiff_t); break;
			}
			if (options.Precision == 0 && v == 0)
			{
				if (options.FieldWidth)
					WritePadding(putc, userdata, options.FieldWidth, ' ', &len);
				break;
			}

			char   buf[23];
			size_t start = 22;
			buf[22]      = '\0';
			while (v)
			{
				intmax_t rem = v % 8;
				v           /= 8;
				buf[--start] = '0' + rem;
			}

			size_t fieldLen     = 22 - start;
			size_t zeroPadCount = 0;
			if (options.Precision >= 0)
			{
				if (fieldLen < options.Precision)
				{
					zeroPadCount = options.Precision - fieldLen;
					fieldLen     = options.Precision;
				}
			}
			else if (options.ZeroPad & !options.LeftJustified && fieldLen < options.FieldWidth)
			{
				zeroPadCount = options.FieldWidth - fieldLen;
				fieldLen     = options.FieldWidth;
			}
			else if (fieldLen == 0)
			{
				zeroPadCount = 1;
				fieldLen     = 1;
			}

			if (options.AltMode && zeroPadCount == 0)
			{
				++zeroPadCount;
				++fieldLen;
			}

			LeftSpacePad(putc, userdata, &options, fieldLen, &len);
			WriteZeroPadding(putc, userdata, zeroPadCount, &len);
			for (size_t i = 0; i < 22 - start; ++i)
			{
				if (putc(userdata, buf[start + i]))
					++len;
			}
			RightSpacePad(putc, userdata, &options, fieldLen, &len);
			break;
		}
		case 'x':
		case 'X':
		{
			bool      uppercase = options.FormatChar == 'X';
			uintmax_t v         = 0;
			switch (options.LengthMode)
			{
			case 0:
			case 1:
			case 2: v = (uintmax_t) va_arg(vlist, unsigned int); break;
			case 3: v = (uintmax_t) va_arg(vlist, unsigned long); break;
			case 4: v = (uintmax_t) va_arg(vlist, unsigned long long); break;
			case 5: v = (uintmax_t) va_arg(vlist, uintmax_t); break;
			case 6: v = (uintmax_t) va_arg(vlist, size_t); break;
			case 7: v = (uintmax_t) va_arg(vlist, uptrdiff_t); break;
			}
			if (options.Precision == 0 && v == 0)
			{
				if (options.FieldWidth)
					WritePadding(putc, userdata, options.FieldWidth, ' ', &len);
				break;
			}

			char   buf[17];
			size_t start = 16;
			buf[16]      = '\0';
			while (v)
			{
				intmax_t rem = v % 16;
				v           /= 16;
				buf[--start] = uppercase ? s_HexUppercase[rem] : s_HexLowercase[rem];
			}

			size_t fieldLen     = 16 - start;
			size_t zeroPadCount = 0;
			if (options.Precision >= 0)
			{
				if (fieldLen < options.Precision)
				{
					zeroPadCount = options.Precision - fieldLen;
					fieldLen     = options.Precision;
				}
			}
			else if (options.ZeroPad & !options.LeftJustified && fieldLen < options.FieldWidth)
			{
				zeroPadCount = options.FieldWidth - fieldLen;
				fieldLen     = options.FieldWidth;
			}
			else if (fieldLen == 0)
			{
				zeroPadCount = 1;
				fieldLen     = 1;
			}

			if (options.AltMode)
			{
				switch (zeroPadCount)
				{
				case 0:
					fieldLen += 2;
					break;
				case 1:
					--zeroPadCount;
					++fieldLen;
					break;
				case 2:
					zeroPadCount -= 2;
					break;
				}
			}

			LeftSpacePad(putc, userdata, &options, fieldLen, &len);
			if (options.AltMode)
			{
				if (putc(userdata, '0'))
					++len;
				if (putc(userdata, uppercase ? 'X' : 'x'))
					++len;
			}
			WriteZeroPadding(putc, userdata, zeroPadCount, &len);
			for (size_t i = 0; i < 16 - start; ++i)
			{
				if (putc(userdata, buf[start + i]))
					++len;
			}
			RightSpacePad(putc, userdata, &options, fieldLen, &len);
			break;
		}
		case 'f':
		case 'F':
		case 'e':
		case 'E':
		case 'a':
		case 'A':
		case 'g':
		case 'G':
		{
			double v = 0;
			switch (options.LengthMode)
			{
			case 0:
			case 1:
			case 2:
			case 3: v = va_arg(vlist, double); break;
			case 4:
			case 5:
			case 6:
			case 7: break;
			case 8: v = va_arg(vlist, double); break;
			}
			if (options.Precision < 0)
				options.Precision = 6;
			break;
		}
		case 'n':
		{
			switch (options.LengthMode)
			{
			case 0:
			{
				signed char* pn = va_arg(vlist, signed char*);
				if (pn)
					*pn = (signed char) len;
				break;
			}
			case 1:
			{
				short* pn = va_arg(vlist, short*);
				if (pn)
					*pn = (short) len;
				break;
			}
			case 2:
			{
				int* pn = va_arg(vlist, int*);
				if (pn)
					*pn = (int) len;
				break;
			}
			case 3:
			{
				long* pn = va_arg(vlist, long*);
				if (pn)
					*pn = (long) len;
				break;
			}
			case 4:
			{
				long long* pn = va_arg(vlist, long long*);
				if (pn)
					*pn = (long long) len;
				break;
			}
			case 5:
			{
				intmax_t* pn = va_arg(vlist, intmax_t*);
				if (pn)
					*pn = (intmax_t) len;
				break;
			}
			case 6:
			{
				ssize_t* pn = va_arg(vlist, ssize_t*);
				if (pn)
					*pn = (ssize_t) len;
				break;
			}
			case 7:
			{
				ptrdiff_t* pn = va_arg(vlist, ptrdiff_t*);
				if (pn)
					*pn = (ptrdiff_t) len;
				break;
			}
			}
			break;
		}
		case 'p':
		{
			uintmax_t v = 0;
			switch (options.LengthMode)
			{
			case 0:
			case 1:
			case 2:
			case 3:
			case 4:
			case 5:
			case 6:
			case 7:
			case 8: v = (uintmax_t) va_arg(vlist, void*); break;
			}
			if (options.Precision == 0 && v == 0)
				break;

			char buf[17];
			buf[16] = '\0';
			for (size_t i = 0; i < 16; ++i)
				buf[15 - i] = s_HexUppercase[(v >> (i * 4)) & 0xF];
			LeftSpacePad(putc, userdata, &options, 18, &len);
			if (putc(userdata, '0'))
				++len;
			if (putc(userdata, 'x'))
				++len;
			for (size_t i = 0; i < 16; ++i)
			{
				if (putc(userdata, buf[i]))
					++len;
			}
			RightSpacePad(putc, userdata, &options, 18, &len);
			break;
		}
		}
	}
	return len;
}