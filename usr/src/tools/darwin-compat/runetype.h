/*
 * Darwin compatibility shim for <runetype.h>.
 *
 * The localedef tool build has -I$(SRC)/lib/libc/port/locale which contains
 * the illumos runetype.h.  That file uses the __nonstring GCC attribute
 * (line 114: char __magic[8] __nonstring) which clang does not support,
 * causing a compile error.
 *
 * This shim intercepts <runetype.h> before the illumos version is found.
 * It provides the _RuneLocale declaration required by darwin-compat/_ctype.h
 * for the __istype()/__isctype() inline functions.  The layout matches the
 * macOS SDK so that references to the runtime _DefaultRuneLocale symbol link
 * correctly.
 */

#ifndef	_RUNETYPE_H_
#define	_RUNETYPE_H_

#include <sys/cdefs.h>
#include <sys/_types.h>

#define	_CACHED_RUNES	(1 << 8)	/* Must be a power of 2 */
#define	_CRMASK		(~(_CACHED_RUNES - 1))

typedef struct {
	__darwin_rune_t		__min;
	__darwin_rune_t		__max;
	__darwin_rune_t		__map;
	__uint32_t		*__types;
} _RuneEntry;

typedef struct {
	int			__nranges;
	_RuneEntry		*__ranges;
} _RuneRange;

typedef struct {
	char			__name[14];
	__uint32_t		__mask;
} _RuneCharClass;

typedef struct {
	char			__magic[8];
	char			__encoding[32];

	__darwin_rune_t		(*__sgetrune)(const char *, __darwin_size_t,
				    const char **);
	int			(*__sputrune)(__darwin_rune_t, char *,
				    __darwin_size_t, char **);
	__darwin_rune_t		__invalid_rune;

	__uint32_t		__runetype[_CACHED_RUNES];
	__darwin_rune_t		__maplower[_CACHED_RUNES];
	__darwin_rune_t		__mapupper[_CACHED_RUNES];

	_RuneRange		__runetype_ext;
	_RuneRange		__maplower_ext;
	_RuneRange		__mapupper_ext;

	void			*__variable;
	int			__variable_len;

	int			__ncharclasses;
	_RuneCharClass		*__charclasses;
} _RuneLocale;

#define	_RUNE_MAGIC_A	"RuneMagA"

__BEGIN_DECLS
extern _RuneLocale	_DefaultRuneLocale;
extern _RuneLocale	*_CurrentRuneLocale;
__END_DECLS

#endif	/* !_RUNETYPE_H_ */
