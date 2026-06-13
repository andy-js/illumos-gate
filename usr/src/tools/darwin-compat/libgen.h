/*
 * Darwin compatibility shim for <libgen.h>.
 * The macOS system <libgen.h> provides basename() and dirname() but not
 * mkdirp() (a Solaris/illumos extension) or regcmp()/regex() (old AT&T
 * regex functions from libgen).  This shim pulls in the system header
 * and adds the missing declarations/implementations.
 *
 * mkdirp() is compiled directly from usr/src/lib/libgen/common/mkdirp.c
 * in builds that use this shim (rather than linking against -lgen).
 *
 * regcmp()/regex() are provided as static inlines backed by POSIX <regex.h>.
 * cscope-fast is the primary consumer; it uses one compiled regex at a time.
 */

#ifndef _DARWIN_COMPAT_LIBGEN_H
#define	_DARWIN_COMPAT_LIBGEN_H

#include_next <libgen.h>

#include <sys/types.h>
#include <regex.h>
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

extern int mkdirp(const char *, mode_t);

#ifdef __cplusplus
}
#endif

/*
 * regcmp()/regex() -- Solaris AT&T regex API, not present on macOS.
 * Backed by a static cache of one POSIX regex_t.
 */
static regex_t  _darwin_regcmp_re;
static int      _darwin_regcmp_valid;

static inline char *
regcmp(const char *pat, ...)
{
	if (_darwin_regcmp_valid) {
		regfree(&_darwin_regcmp_re);
		_darwin_regcmp_valid = 0;
	}
	if (regcomp(&_darwin_regcmp_re, pat, REG_EXTENDED | REG_NEWLINE) != 0)
		return (NULL);
	_darwin_regcmp_valid = 1;
	return ((char *)pat);	/* non-NULL sentinel; value ignored by regex() */
}

static inline char *
regex(const char *compiled, const char *subject, ...)
{
	regmatch_t pm;
	(void) compiled;
	if (!_darwin_regcmp_valid)
		return (NULL);
	if (regexec(&_darwin_regcmp_re, subject, 1, &pm, 0) != 0)
		return (NULL);
	return ((char *)subject + pm.rm_eo);
}

#endif	/* _DARWIN_COMPAT_LIBGEN_H */
