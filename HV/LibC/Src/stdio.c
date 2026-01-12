#include "stdio.h"

#include <DebugCon.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

static void __stdout_lock()
{
}

static void __stdout_unlock()
{
}

static bool __stdout_putc(void* userdata, int ch)
{
#if BUILD_IS_CONFIG_DEBUG
	if (ch < 0 || ch > 0xFF)
		return false;
	DebugCon_WriteChar((char) ch);
	return true;
#else
	return false;
#endif
}

static size_t __stdout_puts(void* userdata, const char* str, size_t count)
{
#if BUILD_IS_CONFIG_DEBUG
	DebugCon_WriteChars(str, count);
	return count;
#else
	return false;
#endif
}

ssize_t printf(const char* restrict format, ...)
{
	struct __pprintf_put put = {
		.putc = __stdout_putc,
		.puts = __stdout_puts
	};
	va_list vlist;
	va_start(vlist, format);
	__stdout_lock();
	ssize_t res = vpprintf(put, nullptr, format, vlist);
	__stdout_unlock();
	va_end(vlist);
	return res;
}

ssize_t vprintf(const char* restrict format, va_list vlist)
{
	struct __pprintf_put put = {
		.putc = __stdout_putc,
		.puts = __stdout_puts
	};
	__stdout_lock();
	ssize_t res = vpprintf(put, nullptr, format, vlist);
	__stdout_unlock();
	return res;
}

struct __buf_data
{
	char*  buf;
	size_t bufSize;
	size_t offset;
};

static bool __buf_putc(void* userdata, int ch)
{
	if (ch < 0 || ch > 0xFF)
		return false;

	struct __buf_data* data = (struct __buf_data*) userdata;
	if (data->offset < data->bufSize)
	{
		data->buf[data->offset++] = (char) ch;
		return true;
	}
	return false;
}

static size_t __buf_puts(void* userdata, const char* str, size_t count)
{
	struct __buf_data* data = (struct __buf_data*) userdata;

	size_t toCopy = count < data->bufSize - data->offset ? count : data->bufSize - data->offset;
	if (toCopy)
	{
		memcpy(data->buf + data->offset, str, toCopy);
		data->offset += toCopy;
	}
	return toCopy;
}

ssize_t snprintf(char* buf, size_t bufSize, const char* restrict format, ...)
{
	struct __pprintf_put put = {
		.putc = __buf_putc,
		.puts = __buf_puts
	};
	struct __buf_data data = {
		.buf     = buf,
		.bufSize = bufSize,
		.offset  = 0
	};
	va_list vlist;
	va_start(vlist, format);
	ssize_t res = vpprintf(put, &data, format, vlist);
	va_end(vlist);
	return res;
}

ssize_t vsnprintf(char* buf, size_t bufSize, const char* restrict format, va_list vlist)
{
	struct __pprintf_put put = {
		.putc = __buf_putc,
		.puts = __buf_puts
	};
	struct __buf_data data = {
		.buf     = buf,
		.bufSize = bufSize,
		.offset  = 0
	};
	return vpprintf(put, &data, format, vlist);
}

ssize_t pprintf(struct __pprintf_put put, void* userdata, const char* restrict format, ...)
{
	va_list vlist;
	va_start(vlist, format);
	ssize_t res = vpprintf(put, userdata, format, vlist);
	va_end(vlist);
	return res;
}

struct FormatOptions
{
	uint32_t FieldWidth;
	int32_t  Precision;
	uint16_t SignMode      : 2;
	uint16_t LeftJustified : 1;
	uint16_t AltMode       : 1;
	uint16_t ZeroPad       : 1;
	uint16_t LengthMode    : 4;
	uint16_t Pad1          : 7;
	char     FormatChar;
	uint8_t  Pad2;
	uint32_t Pad3;
};

static size_t ParseFormatOptions(const char* restrict format, size_t offset, struct FormatOptions* options, va_list* vlist)
{
	*options = (struct FormatOptions) {
		.FieldWidth    = 0,
		.Precision     = -1,
		.SignMode      = 0,
		.LeftJustified = 0,
		.AltMode       = 0,
		.ZeroPad       = 0,
		.LengthMode    = 0,
		.Pad1          = 0,
		.FormatChar    = '\0',
		.Pad2          = 0,
		.Pad3          = 0
	};

	char c = format[offset];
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
		c = format[++offset];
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
		c = format[++offset];
		continue;
	FIELD_WIDTH_BREAKOUT:
		break;
	}

	if (c == '.')
	{
		options->Precision = 0;
		c                  = format[++offset];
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
			c = format[++offset];
			continue;
		PRECISION_BREAKOUT:
			break;
		}
	}

	switch (c)
	{
	case 'h':
		c = format[++offset];
		switch (c)
		{
		case 'h':
			options->LengthMode = 0;
			c                   = format[++offset];
			break;
		default:
			options->LengthMode = 1;
			break;
		}
		break;
	case 'l':
		c = format[++offset];
		switch (c)
		{
		case 'l':
			options->LengthMode = 4;
			c                   = format[++offset];
			break;
		default:
			options->LengthMode = 3;
			break;
		}
		break;
	case 'j':
		options->LengthMode = 5;
		c                   = format[++offset];
		break;
	case 'z':
		options->LengthMode = 6;
		c                   = format[++offset];
		break;
	case 't':
		options->LengthMode = 7;
		c                   = format[++offset];
		break;
	case 'L':
		options->LengthMode = 8;
		c                   = format[++offset];
		break;
	}

	// switch (c)
	// {
	// case '%':
	// case 'b':
	// case 'c':
	// case 's':
	// case 'd':
	// case 'i':
	// case 'o':
	// case 'x':
	// case 'X':
	// case 'u':
	// case 'f':
	// case 'F':
	// case 'e':
	// case 'E':
	// case 'a':
	// case 'A':
	// case 'g':
	// case 'G':
	// case 'n':
	// case 'p':
	// 	break;
	// }

	options->FormatChar = c;
	++offset;
	return offset;
}

bool __null_putc([[maybe_unused]] void* userdata, [[maybe_unused]] int ch)
{
	return true;
}

size_t __null_puts([[maybe_unused]] void* userdata, [[maybe_unused]] const char* str, size_t count)
{
	return count;
}

struct __overload_putcs
{
	void* Userdata;
	bool (*putc)(void* userdata, int ch);
	size_t (*puts)(void* userdata, const char* str, size_t count);
};

bool __putc_putc(void* userdata, int ch)
{
	struct __overload_putcs* data = (struct __overload_putcs*) userdata;
	return data->putc(data->Userdata, ch);
}

size_t __putc_puts(void* userdata, const char* str, size_t count)
{
	struct __overload_putcs* data    = (struct __overload_putcs*) userdata;
	size_t                   written = 0;
	for (size_t i = 0; i < count; ++i)
		written += data->putc(data->Userdata, str[i]) ? 1 : 0;
	return written;
}

bool __puts_putc(void* userdata, int ch)
{
	if (ch < 0 || ch > 0xFF)
		return false;
	struct __overload_putcs* data = (struct __overload_putcs*) userdata;
	char                     c    = (char) ch;
	return data->puts(data->Userdata, &c, 1) == 1;
}

size_t __puts_puts(void* userdata, const char* str, size_t count)
{
	struct __overload_putcs* data = (struct __overload_putcs*) userdata;
	return data->puts(data->Userdata, str, count);
}

static inline size_t WritePadding(struct __pprintf_put* put, void* userdata, int ch, size_t count)
{
	if (ch < 0 || ch > 0xFF)
		return 0;
	char   Padding[64];
	size_t written = 0;
	if (count < sizeof(Padding))
	{
		for (size_t i = 0; i < count; ++i)
			written += put->putc(userdata, ch) ? 1 : 0;
		return written;
	}
	memset(Padding, ch, sizeof(Padding));
	size_t blockCount = count / sizeof(Padding);
	size_t remainder  = count % sizeof(Padding);
	for (size_t i = 0; i < blockCount; ++i)
		written += put->puts(userdata, Padding, sizeof(Padding));
	if (remainder)
		written += put->puts(userdata, Padding, remainder);
	return written;
}

static inline size_t LeftSpacePad(struct __pprintf_put* put, void* userdata, struct FormatOptions* options, size_t fieldLen)
{
	if (options->LeftJustified || options->FieldWidth <= fieldLen)
		return 0;
	return WritePadding(put, userdata, ' ', options->FieldWidth - fieldLen);
}

static inline size_t RightSpacePad(struct __pprintf_put* put, void* userdata, struct FormatOptions* options, size_t fieldLen)
{
	if (!options->LeftJustified || options->FieldWidth <= fieldLen)
		return 0;
	return WritePadding(put, userdata, ' ', options->FieldWidth - fieldLen);
}

static size_t WriteFloatFf(struct __pprintf_put* put, void* userdata, struct FormatOptions* options, long double value)
{
	return 0;
}

static ssize_t FloatEeExponent(struct FormatOptions* options, long double value)
{
	return 0;
}

static size_t WriteFloatEe(struct __pprintf_put* put, void* userdata, struct FormatOptions* options, long double value)
{
	return 0;
}

ssize_t vpprintf(struct __pprintf_put put, void* userdata, const char* restrict format, va_list vlist)
{
	const char c_HexLowercase[] = "0123456789abcdef";
	const char c_HexUppercase[] = "0123456789ABCDEF";

	if (!format)
		return -1;

	struct __overload_putcs data;
	if (!put.puts && !put.putc)
	{
		put.putc = &__null_putc;
		put.puts = &__null_puts;
	}
	else if (!put.puts && put.putc)
	{
		data.Userdata = userdata;
		data.putc     = put.putc;
		put.putc      = &__putc_putc;
		put.puts      = &__putc_puts;
		userdata      = &data;
	}
	else if (!put.putc && put.puts)
	{
		data.Userdata = userdata;
		data.puts     = put.puts;
		put.putc      = &__puts_putc;
		put.puts      = &__puts_puts;
		userdata      = &data;
	}

	size_t outLen = 0;
	size_t offset = 0;

	while (format[offset])
	{
		size_t strStart = offset;
		while (format[offset] && format[offset] != '%')
			++offset;
		size_t strLen = offset - strStart;
		if (strLen == 1)
			outLen += put.putc(userdata, format[strStart]) ? 1 : 0;
		else if (strLen > 1)
			outLen += put.puts(userdata, format + strStart, strLen);

		if (!format[offset])
			break;
		++offset;

		struct FormatOptions options;
		offset = ParseFormatOptions(format, offset, &options, (va_list*) &vlist);

		switch (options.FormatChar)
		{
		case '%': outLen += put.putc(userdata, '%') ? 1 : 0; break;
		case 'b':
		{
			int b = -1;
			switch (options.LengthMode)
			{
			case 0:
			case 1:
			case 2: b = va_arg(vlist, int); break;
			}
			b       = !!b;
			outLen += LeftSpacePad(&put, userdata, &options, b ? 4 : 5);
			outLen += put.puts(userdata, b ? "true" : "false", b ? 4 : 5);
			outLen += RightSpacePad(&put, userdata, &options, b ? 4 : 5);
			break;
		}
		case 'c':
		{
			int ch = -1;
			switch (options.LengthMode)
			{
			case 0:
			case 1:
			case 2: ch = va_arg(vlist, int); break;
			}
			bool valid = ch >= 0 && ch <= 0xFF;
			outLen    += LeftSpacePad(&put, userdata, &options, valid ? 1 : 0);
			if (valid)
				outLen += put.putc(userdata, ch) ? 1 : 0;
			outLen += RightSpacePad(&put, userdata, &options, valid ? 1 : 0);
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
				const char* str = va_arg(vlist, const char*);
				size_t      len = strlen(str);
				if (options.Precision >= 0)
					len = len < options.Precision ? len : options.Precision;
				outLen += LeftSpacePad(&put, userdata, &options, len);
				outLen += put.puts(userdata, str, len);
				outLen += RightSpacePad(&put, userdata, &options, len);
				break;
			}
			case 8:
			{
				const char* subFmt   = va_arg(vlist, const char*);
				va_list*    subVlist = va_arg(vlist, va_list*);
				outLen              += vpprintf(put, userdata, subFmt, *subVlist);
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
			if (options.Precision < 0)
			{
				options.Precision = 1;
			}
			else if (options.Precision == 0 && v == 0)
			{
				if (options.FieldWidth)
					outLen += WritePadding(&put, userdata, options.FieldWidth, ' ');
				break;
			}

			char buf[20];
			bool isNegative = v < 0;
			if (isNegative)
				v = -v;
			size_t start = 20;
			while (v)
			{
				intmax_t rem = v % 10;
				v           /= 10;
				buf[--start] = '0' + rem;
			}
			size_t buflen = 20 - start;

			size_t fieldLen     = buflen;
			size_t zeroPadCount = 0;
			if (options.Precision >= 0)
			{
				if (fieldLen < options.Precision)
				{
					zeroPadCount = options.Precision - fieldLen;
					fieldLen     = options.Precision;
				}
			}
			else if (options.ZeroPad & !options.LeftJustified)
			{
				if (fieldLen < options.FieldWidth)
				{
					zeroPadCount = options.FieldWidth - fieldLen;
					fieldLen     = options.FieldWidth;
				}
			}

			char signChar = '\0';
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

			outLen += LeftSpacePad(&put, userdata, &options, fieldLen);
			if (signChar != '\0')
				outLen += put.putc(userdata, signChar) ? 1 : 0;
			if (zeroPadCount)
				outLen += WritePadding(&put, userdata, '0', zeroPadCount);
			if (buflen)
				outLen += put.puts(userdata, buf + start, buflen);
			outLen += RightSpacePad(&put, userdata, &options, fieldLen);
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
			if (options.Precision < 0)
			{
				options.Precision = 1;
			}
			else if (options.Precision == 0 && v == 0)
			{
				if (options.FieldWidth)
					outLen += WritePadding(&put, userdata, options.FieldWidth, ' ');
				break;
			}

			char buf[20];
			bool isNegative = v < 0;
			if (isNegative)
				v = -v;
			size_t start = 20;
			while (v)
			{
				intmax_t rem = v % 10;
				v           /= 10;
				buf[--start] = '0' + rem;
			}
			size_t buflen = 20 - start;

			size_t fieldLen     = buflen;
			size_t zeroPadCount = 0;
			if (options.Precision >= 0)
			{
				if (fieldLen < options.Precision)
				{
					zeroPadCount = options.Precision - fieldLen;
					fieldLen     = options.Precision;
				}
			}
			else if (options.ZeroPad & !options.LeftJustified)
			{
				if (fieldLen < options.FieldWidth)
				{
					zeroPadCount = options.FieldWidth - fieldLen;
					fieldLen     = options.FieldWidth;
				}
			}

			outLen += LeftSpacePad(&put, userdata, &options, fieldLen);
			if (zeroPadCount)
				outLen += WritePadding(&put, userdata, '0', zeroPadCount);
			if (buflen)
				outLen += put.puts(userdata, buf + start, buflen);
			outLen += RightSpacePad(&put, userdata, &options, fieldLen);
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
			if (options.Precision < 0)
			{
				options.Precision = 1;
			}
			else if (options.Precision == 0 && v == 0)
			{
				if (options.FieldWidth)
					outLen += WritePadding(&put, userdata, options.FieldWidth, ' ');
				break;
			}

			char buf[22];
			bool isNegative = v < 0;
			if (isNegative)
				v = -v;
			size_t start = 22;
			while (v)
			{
				intmax_t rem = v % 8;
				v           /= 8;
				buf[--start] = '0' + rem;
			}
			size_t buflen = 22 - start;

			size_t fieldLen     = buflen;
			size_t zeroPadCount = 0;
			if (options.Precision >= 0)
			{
				if (fieldLen < options.Precision)
				{
					zeroPadCount = options.Precision - fieldLen;
					fieldLen     = options.Precision;
				}
			}
			else if (options.ZeroPad & !options.LeftJustified)
			{
				if (fieldLen < options.FieldWidth)
				{
					zeroPadCount = options.FieldWidth - fieldLen;
					fieldLen     = options.FieldWidth;
				}
			}

			if (options.AltMode && zeroPadCount == 0)
			{
				++zeroPadCount;
				++fieldLen;
			}

			outLen += LeftSpacePad(&put, userdata, &options, fieldLen);
			if (zeroPadCount)
				outLen += WritePadding(&put, userdata, '0', zeroPadCount);
			if (buflen)
				outLen += put.puts(userdata, buf + start, buflen);
			outLen += RightSpacePad(&put, userdata, &options, fieldLen);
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
			if (options.Precision < 0)
			{
				options.Precision = 1;
			}
			else if (options.Precision == 0 && v == 0)
			{
				if (options.FieldWidth)
					outLen += WritePadding(&put, userdata, options.FieldWidth, ' ');
				break;
			}

			char buf[16];
			bool isNegative = v < 0;
			if (isNegative)
				v = -v;
			size_t start = 16;
			while (v)
			{
				intmax_t rem = v % 16;
				v           /= 16;
				buf[--start] = uppercase ? c_HexUppercase[rem] : c_HexLowercase[rem];
			}
			size_t buflen = 16 - start;

			size_t fieldLen     = buflen;
			size_t zeroPadCount = 0;
			if (options.Precision >= 0)
			{
				if (fieldLen < options.Precision)
				{
					zeroPadCount = options.Precision - fieldLen;
					fieldLen     = options.Precision;
				}
			}
			else if (options.ZeroPad & !options.LeftJustified)
			{
				if (fieldLen < options.FieldWidth)
				{
					zeroPadCount = options.FieldWidth - fieldLen;
					fieldLen     = options.FieldWidth;
				}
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

			outLen += LeftSpacePad(&put, userdata, &options, fieldLen);
			if (options.AltMode)
				outLen += put.puts(userdata, uppercase ? "0X" : "0x", 2);
			if (zeroPadCount)
				outLen += WritePadding(&put, userdata, '0', zeroPadCount);
			if (buflen)
				outLen += put.puts(userdata, buf + start, buflen);
			outLen += RightSpacePad(&put, userdata, &options, fieldLen);
			break;
		}
		case 'f':
		case 'F':
		{
			long double v = 0.0;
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
			case 8: v = va_arg(vlist, long double); break;
			}
			if (options.Precision < 0)
				options.Precision = 6;
			outLen += WriteFloatFf(&put, userdata, &options, v);
			break;
		}
		case 'e':
		case 'E':
		{
			long double v = 0.0;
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
			case 8: v = va_arg(vlist, long double); break;
			}
			if (options.Precision < 0)
				options.Precision = 6;
			outLen += WriteFloatEe(&put, userdata, &options, v);
			break;
		}
		case 'a':
		case 'A':
		{
			long double v = 0.0;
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
			case 8: v = va_arg(vlist, long double); break;
			}
			break;
		}
		case 'g':
		case 'G':
		{
			long double v = 0.0;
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
			case 8: v = va_arg(vlist, long double); break;
			}
			size_t  P = options.Precision < 0 ? 6 : (options.Precision > 0 ? options.Precision : 1);
			ssize_t X = FloatEeExponent(&options, v);
			if (P > X && X >= -4)
			{
				switch (options.FormatChar)
				{
				case 'g': options.FormatChar = 'f'; break;
				case 'G': options.FormatChar = 'F'; break;
				}
				options.Precision = P - 1 - X;
				outLen           += WriteFloatFf(&put, userdata, &options, v);
			}
			else
			{
				switch (options.FormatChar)
				{
				case 'g': options.FormatChar = 'e'; break;
				case 'G': options.FormatChar = 'E'; break;
				}
				options.Precision = P - 1;
				outLen           += WriteFloatEe(&put, userdata, &options, v);
			}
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
					*pn = (signed char) outLen;
				break;
			}
			case 1:
			{
				short* pn = va_arg(vlist, short*);
				if (pn)
					*pn = (short) outLen;
				break;
			}
			case 2:
			{
				int* pn = va_arg(vlist, int*);
				if (pn)
					*pn = (int) outLen;
				break;
			}
			case 3:
			{
				long* pn = va_arg(vlist, long*);
				if (pn)
					*pn = (long) outLen;
				break;
			}
			case 4:
			{
				long long* pn = va_arg(vlist, long long*);
				if (pn)
					*pn = (long long) outLen;
				break;
			}
			case 5:
			{
				intmax_t* pn = va_arg(vlist, intmax_t*);
				if (pn)
					*pn = (intmax_t) outLen;
				break;
			}
			case 6:
			{
				ssize_t* pn = va_arg(vlist, ssize_t*);
				if (pn)
					*pn = (ssize_t) outLen;
				break;
			}
			case 7:
			{
				ptrdiff_t* pn = va_arg(vlist, ptrdiff_t*);
				if (pn)
					*pn = (ptrdiff_t) outLen;
				break;
			}
			}
			break;
		}
		case 'p':
		{
			uintptr_t v = 0;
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
			case 8: v = (uintptr_t) va_arg(vlist, void*); break;
			}
			if (options.Precision == 0 && v == 0)
				break;

			char buf[16];
			for (size_t i = 0; i < 16; ++i)
				buf[15 - i] = c_HexUppercase[(v >> (i * 4)) & 0xF];
			outLen += LeftSpacePad(&put, userdata, &options, 18);
			outLen += put.puts(userdata, "0x", 2);
			outLen += put.puts(userdata, buf, 16);
			outLen += RightSpacePad(&put, userdata, &options, 18);
			break;
		}
		default:
			break;
		}
	}

	return (ssize_t) outLen;
}