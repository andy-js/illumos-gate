/*
 * Darwin compatibility shim for <_ctype.h>.
 *
 * Two independent problems are solved here:
 *
 * 1. Include path conflict: the localedef build has
 *    -I$(SRC)/lib/libc/port/locale which contains the illumos _ctype.h.
 *    That file does "#define _CTYPE_A _ISALPHA" etc. (aliases to Solaris
 *    _IS* macros that have no numeric value on macOS), breaking macOS
 *    <___wctype.h> which uses _CTYPE_A as a bitmask constant.
 *    Fix: set __CTYPE_H_ (the illumos guard) to suppress the illumos file.
 *
 * 2. Bitmask split: macOS ctype functions (isalpha() etc.) need _CTYPE_*
 *    set to macOS runtime bit values so that _DefaultRuneLocale lookups
 *    are correct.  illumos localedef however must write the ILLUMOS ctype
 *    bit values to locale data files so that illumos libc reads them
 *    correctly.  The two sets of values are DIFFERENT, so _CTYPE_* (macOS)
 *    and _IS*-/_E* (illumos) are defined independently here.
 *
 * This shim sets both guards (_CTYPE_H_ and __CTYPE_H_) so neither the
 * macOS SDK version nor the illumos version of _ctype.h tries to run.
 * It then provides:
 *   - macOS _CTYPE_* bit values  (for __istype / isalpha / isdigit etc.)
 *   - illumos _IS* bit values    (for correct locale data generation)
 *   - Solaris EUC _E* bit values (for illumos extended character classes)
 *   - all inline ctype functions from macOS SDK _ctype.h
 */

#ifndef _DARWIN_COMPAT_CTYPE_H_
#define	_DARWIN_COMPAT_CTYPE_H_

/* Suppress the illumos _ctype.h and the macOS SDK _ctype.h */
#define	__CTYPE_H_
#define	_CTYPE_H_

#include <sys/cdefs.h>
#include <runetype.h>		/* provides _RuneLocale, _DefaultRuneLocale */

/*
 * macOS _CTYPE_* bitmask constants — used by the inline ctype functions
 * below so that isalpha(), isdigit() etc. test the correct bits against
 * _DefaultRuneLocale at runtime.
 */
#define	_CTYPE_A	0x00000100L	/* Alpha */
#define	_CTYPE_C	0x00000200L	/* Control */
#define	_CTYPE_D	0x00000400L	/* Digit */
#define	_CTYPE_G	0x00000800L	/* Graph */
#define	_CTYPE_L	0x00001000L	/* Lower */
#define	_CTYPE_P	0x00002000L	/* Punct */
#define	_CTYPE_S	0x00004000L	/* Space */
#define	_CTYPE_U	0x00008000L	/* Upper */
#define	_CTYPE_X	0x00010000L	/* X digit */
#define	_CTYPE_B	0x00020000L	/* Blank */
#define	_CTYPE_R	0x00040000L	/* Print */
#define	_CTYPE_I	0x00080000L	/* Ideogram (macOS) */
#define	_CTYPE_T	0x00100000L	/* Special (macOS) */
#define	_CTYPE_Q	0x00200000L	/* Phonogram (macOS) */
#define	_CTYPE_SW0	0x20000000U	/* 0 width character */
#define	_CTYPE_SW1	0x40000000U	/* 1 width character */
#define	_CTYPE_SW2	0x80000000U	/* 2 width character */
#define	_CTYPE_SW3	0xc0000000U	/* 3 width character */
#define	_CTYPE_SWM	0xe0000000U	/* Mask for screen width data */
#define	_CTYPE_SWS	30		/* Bits to shift to get width */

/*
 * Illumos _IS* bit values — from usr/src/head/iso/ctype_iso.h.
 * These are the values written into illumos locale data files by localedef.
 * They are intentionally different from the macOS _CTYPE_* values above.
 */
#ifndef	_ISUPPER
#define	_ISUPPER	0x00000001	/* Upper case */
#endif
#ifndef	_ISLOWER
#define	_ISLOWER	0x00000002	/* Lower case */
#endif
#ifndef	_ISDIGIT
#define	_ISDIGIT	0x00000004	/* Digit */
#endif
#ifndef	_ISSPACE
#define	_ISSPACE	0x00000008	/* Space */
#endif
#ifndef	_ISPUNCT
#define	_ISPUNCT	0x00000010	/* Punctuation */
#endif
#ifndef	_ISCNTRL
#define	_ISCNTRL	0x00000020	/* Control */
#endif
#ifndef	_ISBLANK
#define	_ISBLANK	0x00000040	/* Blank */
#endif
#ifndef	_ISXDIGIT
#define	_ISXDIGIT	0x00000080	/* Hex digit */
#endif
#ifndef	_ISGRAPH
#define	_ISGRAPH	0x00002000	/* Graph */
#endif
#ifndef	_ISALPHA
#define	_ISALPHA	0x00004000	/* Alpha */
#endif
#ifndef	_ISPRINT
#define	_ISPRINT	0x00008000	/* Print */
#endif

/*
 * Solaris/illumos EUC extended character-class bits.
 * These fill the "gaps" between 0x80 and 0x2000 in the illumos ctype table.
 * They are written into the locale data by localedef and read back by
 * illumos libc — the values must match what illumos expects.
 */
#ifndef	_E1
#define	_E1	0x00000100	/* Phonogram */
#endif
#ifndef	_E2
#define	_E2	0x00000200	/* Ideogram */
#endif
#ifndef	_E3
#define	_E3	0x00000400	/* English (Solaris extended) */
#endif
#ifndef	_E4
#define	_E4	0x00000800	/* Number (Solaris extended) */
#endif
#ifndef	_E5
#define	_E5	0x00001000	/* Special */
#endif

#define	__DARWIN_CTYPE_inline		__header_inline
#define	__DARWIN_CTYPE_TOP_inline	__header_inline

#if !defined(_DONT_USE_CTYPE_INLINE_) && \
    (defined(_USE_CTYPE_INLINE_) || defined(__GNUC__) || defined(__cplusplus))

__BEGIN_DECLS
unsigned long		___runetype(__darwin_ct_rune_t);
__darwin_ct_rune_t	___tolower(__darwin_ct_rune_t);
__darwin_ct_rune_t	___toupper(__darwin_ct_rune_t);
__END_DECLS

__DARWIN_CTYPE_TOP_inline int
isascii(int _c)
{
	return ((_c & ~0x7F) == 0);
}

__BEGIN_DECLS
int __maskrune(__darwin_ct_rune_t, unsigned long);
__END_DECLS

__DARWIN_CTYPE_inline int
__istype(__darwin_ct_rune_t _c, unsigned long _f)
{
	return (isascii(_c) ?
	    !!(_DefaultRuneLocale.__runetype[_c] & _f) :
	    !!__maskrune(_c, _f));
}

__DARWIN_CTYPE_inline __darwin_ct_rune_t
__isctype(__darwin_ct_rune_t _c, unsigned long _f)
{
	return (_c < 0 || _c >= _CACHED_RUNES) ? 0 :
	    !!(_DefaultRuneLocale.__runetype[_c] & _f);
}

__BEGIN_DECLS
__darwin_ct_rune_t	__toupper(__darwin_ct_rune_t);
__darwin_ct_rune_t	__tolower(__darwin_ct_rune_t);
__END_DECLS

__DARWIN_CTYPE_inline int
__wcwidth(__darwin_ct_rune_t _c)
{
	unsigned int _x;
	if (_c == 0)
		return (0);
	_x = (unsigned int)__maskrune(_c, _CTYPE_SWM | _CTYPE_R);
	if ((_x & _CTYPE_SWM) != 0)
		return ((_x & _CTYPE_SWM) >> _CTYPE_SWS);
	return ((_x & _CTYPE_R) != 0 ? 1 : -1);
}

#ifndef	_EXTERNALIZE_CTYPE_INLINES_

#define	_tolower(c)	__tolower(c)
#define	_toupper(c)	__toupper(c)

__DARWIN_CTYPE_TOP_inline int
isalnum(int _c)
{
	return (__istype(_c, _CTYPE_A | _CTYPE_D));
}

__DARWIN_CTYPE_TOP_inline int
isalpha(int _c)
{
	return (__istype(_c, _CTYPE_A));
}

__DARWIN_CTYPE_TOP_inline int
isblank(int _c)
{
	return (__istype(_c, _CTYPE_B));
}

__DARWIN_CTYPE_TOP_inline int
iscntrl(int _c)
{
	return (__istype(_c, _CTYPE_C));
}

__DARWIN_CTYPE_TOP_inline int
isdigit(int _c)
{
	return (__isctype(_c, _CTYPE_D));
}

__DARWIN_CTYPE_TOP_inline int
isgraph(int _c)
{
	return (__istype(_c, _CTYPE_G));
}

__DARWIN_CTYPE_TOP_inline int
islower(int _c)
{
	return (__istype(_c, _CTYPE_L));
}

__DARWIN_CTYPE_TOP_inline int
isprint(int _c)
{
	return (__istype(_c, _CTYPE_R));
}

__DARWIN_CTYPE_TOP_inline int
ispunct(int _c)
{
	return (__istype(_c, _CTYPE_P));
}

__DARWIN_CTYPE_TOP_inline int
isspace(int _c)
{
	return (__istype(_c, _CTYPE_S));
}

__DARWIN_CTYPE_TOP_inline int
isupper(int _c)
{
	return (__istype(_c, _CTYPE_U));
}

__DARWIN_CTYPE_TOP_inline int
isxdigit(int _c)
{
	return (__isctype(_c, _CTYPE_X));
}

__DARWIN_CTYPE_TOP_inline int
toascii(int _c)
{
	return (_c & 0x7F);
}

__DARWIN_CTYPE_TOP_inline int
tolower(int _c)
{
	return (__tolower(_c));
}

__DARWIN_CTYPE_TOP_inline int
toupper(int _c)
{
	return (__toupper(_c));
}

#if !defined(_ANSI_SOURCE) && \
    (!defined(_POSIX_C_SOURCE) || defined(_DARWIN_C_SOURCE))
__DARWIN_CTYPE_TOP_inline int
digittoint(int _c)
{
	return (__maskrune(_c, 0x0F));
}

__DARWIN_CTYPE_TOP_inline int
ishexnumber(int _c)
{
	return (__istype(_c, _CTYPE_X));
}

__DARWIN_CTYPE_TOP_inline int
isideogram(int _c)
{
	return (__istype(_c, _CTYPE_I));
}

__DARWIN_CTYPE_TOP_inline int
isnumber(int _c)
{
	return (__istype(_c, _CTYPE_D));
}

__DARWIN_CTYPE_TOP_inline int
isphonogram(int _c)
{
	return (__istype(_c, _CTYPE_Q));
}

__DARWIN_CTYPE_TOP_inline int
isrune(int _c)
{
	return (__istype(_c, 0xFFFFFFF0L));
}

__DARWIN_CTYPE_TOP_inline int
isspecial(int _c)
{
	return (__istype(_c, _CTYPE_T));
}
#endif /* !_ANSI_SOURCE && (!_POSIX_C_SOURCE || _DARWIN_C_SOURCE) */

#endif /* !_EXTERNALIZE_CTYPE_INLINES_ */

#else /* not using inlines */

__BEGIN_DECLS
int	isalnum(int);
int	isalpha(int);
int	isblank(int);
int	iscntrl(int);
int	isdigit(int);
int	isgraph(int);
int	islower(int);
int	isprint(int);
int	ispunct(int);
int	isspace(int);
int	isupper(int);
int	isxdigit(int);
int	tolower(int);
int	toupper(int);
int	isascii(int);
int	toascii(int);
__END_DECLS

#endif /* not using inlines */

#endif	/* _DARWIN_COMPAT_CTYPE_H_ */
