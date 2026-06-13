/*
 * Darwin compatibility shim for Solaris <stdio_ext.h>.
 */
#ifndef _DARWIN_COMPAT_STDIO_EXT_H
#define	_DARWIN_COMPAT_STDIO_EXT_H

#include <stdio.h>

#define	FSETLOCKING_QUERY	0
#define	FSETLOCKING_INTERNAL	1
#define	FSETLOCKING_BYCALLER	2

static inline int
__fsetlocking(FILE *fp __attribute__((unused)), int type __attribute__((unused)))
{
	return (FSETLOCKING_INTERNAL);
}

#endif /* _DARWIN_COMPAT_STDIO_EXT_H */
