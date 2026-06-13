/*
 * Darwin compatibility stub for <widec.h>.
 *
 * Solaris <widec.h> provides XPG3/EUC wide-character utilities (ws* functions,
 * watoi, wcsetno, etc.).  On macOS these are absent; this stub provides:
 *
 *   - watoi() / wcsetno() inline stubs for the illumos lex parser.
 *     Both are only exercised when EUC/wide-char mode (-e/-w) is active,
 *     which is never the case in the illumos cross-build toolchain.
 *     watoi() converts a wide-character string to int (like wcstol).
 *     wcsetno() returns the EUC codeset number; all ASCII input is codeset 0.
 *
 * The ws* function aliases (wslen, wscpy, wscmp, ...) are NOT provided as
 * macros here because doing so would cause dextern.h's
 *   extern wchar_t *wscpy(wchar_t *, const wchar_t *);
 * to expand to a redeclaration of wcscpy with a signature that conflicts
 * with macOS <wchar.h>'s __restrict-annotated prototype.
 *
 * Instead, wslen/wscpy/wscmp are provided as real C functions compiled
 * into a per-tool yacc_darwin.c (or lex_darwin.c) file in the tools/ tree.
 */

#ifndef _DARWIN_COMPAT_WIDEC_H
#define	_DARWIN_COMPAT_WIDEC_H

/*
 * wsncpy: Solaris EUC wide-string copy with count.
 * Used by localedef/collate.c.  On macOS, wcsncpy is equivalent.
 */
#ifndef wsncpy
#define	wsncpy	wcsncpy
#endif

/*
 * wsdup: Solaris EUC wide-string duplication.
 * Used by localedef/scanner.c.  On macOS, wcsdup is equivalent.
 */
#ifndef wsdup
#define	wsdup	wcsdup
#endif

/*
 * Include <ctype.h> before <wchar.h>.  macOS <wchar.h> → <wctype.h> →
 * <___wctype.h> uses _ISALPHA/_ISDIGIT/… macros that are defined by
 * <ctype.h> → <runetype.h>.  Without ctype.h first those macros are absent
 * and compilation fails.
 */
#include <ctype.h>
#include <wchar.h>

/*
 * watoi: convert a wide-character string to int.
 * Used by lex's parser for %t character-table size specifier.
 */
static inline int
watoi(wchar_t *s)
{
	return (int)wcstol(s, NULL, 10);
}

/*
 * wcsetno: return the EUC codeset number for a wide character.
 * All non-EUC (ASCII/UTF-8) characters are in codeset 0.
 */
static inline int
wcsetno(wchar_t wc)
{
	(void)wc;
	return (0);
}

#endif /* _DARWIN_COMPAT_WIDEC_H */
