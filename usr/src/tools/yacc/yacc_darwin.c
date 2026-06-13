/*
 * Darwin compatibility shims for the illumos yacc(1) host tool.
 *
 * Solaris <widec.h> provides ws* functions as aliases for the standard
 * wcs* wide-string routines, and wsprintf() for wide-char formatted output
 * using a narrow format string.  On macOS <widec.h> does not exist.
 * This file provides the necessary implementations so that yacc's dextern.h
 * extern declarations and wsprintf() calls are satisfied at link time.
 *
 * Using real function definitions (rather than #define macros) avoids
 * conflicts with macOS's __restrict-annotated wcscpy/wcslen/wcscmp
 * prototypes in <wchar.h>.
 */

#ifdef __APPLE__

#include <wchar.h>
#include <stdarg.h>
#include <stdio.h>

wchar_t *
wscpy(wchar_t *dst, const wchar_t *src)
{
	return (wcscpy(dst, src));
}

size_t
wslen(const wchar_t *s)
{
	return (wcslen(s));
}

int
wscmp(const wchar_t *a, const wchar_t *b)
{
	return (wcscmp(a, b));
}

/*
 * wsprintf: Solaris XPG3 wide-character sprintf.
 * Formats into a wchar_t buffer using a narrow (char *) format string.
 * yacc uses this only with simple %d and literal ASCII format strings,
 * so we format to a narrow buffer first, then widen character-by-character.
 */
int
wsprintf(wchar_t *dst, const char *fmt, ...)
{
	char tmp[512];
	va_list ap;
	int n, i;

	va_start(ap, fmt);
	n = vsnprintf(tmp, sizeof (tmp), fmt, ap);
	va_end(ap);

	for (i = 0; i <= n && i < (int)(sizeof (tmp) - 1); i++)
		dst[i] = (wchar_t)(unsigned char)tmp[i];
	dst[n] = L'\0';

	return (n);
}

#endif /* __APPLE__ */
