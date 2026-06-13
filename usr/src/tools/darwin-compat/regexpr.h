/*
 * Darwin compatibility stub for <regexpr.h>.
 *
 * Solaris's regexpr.h provides the old UNIX V8 / libgen regex API:
 *   compile(instring, expbuf, endbuf) -- compile a regex
 *   step(string, expbuf)              -- match a regex
 *
 * It also provides the global arrays:
 *   braslist[] -- pointers to start of each capture group in last match
 *   braelist[] -- pointers past end of each capture group in last match
 *
 * macOS has no regexpr.h.  We map to POSIX <regex.h> using a single
 * static regex_t.  geniconvtbl is the only in-tree user; it calls
 * compile() once and step() in a loop.
 *
 * The Solaris regexpr API uses BRE with \(...\) capture groups and \{n,m\}
 * repetition.  We convert these to POSIX ERE before calling regcomp().
 */

#ifndef _DARWIN_REGEXPR_H
#define	_DARWIN_REGEXPR_H

#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define	_REGEXPR_NSUB	10	/* maximum capture groups */

/* These globals are accessed directly by lex.yy.c generated code. */
char	*braslist[_REGEXPR_NSUB];
char	*braelist[_REGEXPR_NSUB];

static regex_t _darwin_regexpr_re;
static regmatch_t _darwin_regexpr_m[_REGEXPR_NSUB];

/*
 * Convert a Solaris BRE (with \( \) \{ \}) to a POSIX ERE (with ( ) { }).
 * Returns a malloc'd string; caller should free it.
 */
static inline char *
_regexpr_bre_to_ere(const char *pattern)
{
	size_t len = strlen(pattern);
	char *buf = (char *)malloc(len * 2 + 1);
	const char *s = pattern;
	char *d = buf;

	if (buf == NULL)
		return (NULL);
	while (*s) {
		if (*s == '\\' && (s[1] == '(' || s[1] == ')' ||
		    s[1] == '{' || s[1] == '}')) {
			*d++ = s[1];	/* strip the backslash */
			s += 2;
		} else {
			*d++ = *s++;
		}
	}
	*d = '\0';
	return (buf);
}

static inline char *
compile(const char *instring, char *expbuf, const char *endbuf)
{
	char *ere;

	(void) expbuf;
	(void) endbuf;
	ere = _regexpr_bre_to_ere(instring);
	if (ere == NULL)
		return (NULL);
	if (regcomp(&_darwin_regexpr_re, ere, REG_EXTENDED) != 0) {
		free(ere);
		return (NULL);
	}
	free(ere);
	return ((char *)&_darwin_regexpr_re);
}

static inline int
step(const char *string, const char *expbuf)
{
	int i;

	(void) expbuf;
	if (regexec(&_darwin_regexpr_re, string, _REGEXPR_NSUB,
	    _darwin_regexpr_m, 0) != 0)
		return (0);
	/* Populate braslist/braelist for capture groups */
	for (i = 0; i < _REGEXPR_NSUB; i++) {
		if (_darwin_regexpr_m[i + 1].rm_so == -1) {
			braslist[i] = NULL;
			braelist[i] = NULL;
		} else {
			braslist[i] = (char *)string + _darwin_regexpr_m[i + 1].rm_so;
			braelist[i] = (char *)string + _darwin_regexpr_m[i + 1].rm_eo;
		}
	}
	return (1);
}

#endif	/* _DARWIN_REGEXPR_H */
