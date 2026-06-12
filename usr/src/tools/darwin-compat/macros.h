/*
 * Darwin compatibility shim for <macros.h>.
 *
 * Solaris <macros.h> (usr/src/head/macros.h) provides simple utility macros
 * (numeric, max, min, abs, compare, equal, etc.).  On macOS this header does
 * not exist.  We provide the same definitions here.
 */
#ifndef _DARWIN_COMPAT_MACROS_H
#define	_DARWIN_COMPAT_MACROS_H

#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>

#define	numeric(c)		((c) >= '0' && (c) <= '9')

#ifndef max
#define	max(a, b)		((a) < (b) ? (b) : (a))
#endif
#ifndef min
#define	min(a, b)		((a) > (b) ? (b) : (a))
#endif

#define	compare(str1, str2)	strcmp((str1), (str2))
#define	equal(str1, str2)	(strcmp((str1), (str2)) == 0)
#define	length(str)		strlen(str)
#define	size(str)		(strlen(str) + 1)

#define	NONBLANK(p)	while (*(p) == ' ' || *(p) == '\t') (p)++

#endif	/* _DARWIN_COMPAT_MACROS_H */
