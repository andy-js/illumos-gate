/*
 * Darwin compatibility replacement for <sys/cmn_err.h>.
 *
 * On macOS there is no cmn_err() or panic() in user-space headers.  This
 * header provides minimal inline definitions suitable for host tool builds
 * that pull in illumos kernel code (e.g. common/avl/avl.c).
 */

#ifndef _DARWIN_COMPAT_SYS_CMN_ERR_H
#define	_DARWIN_COMPAT_SYS_CMN_ERR_H

#define	_SYS_CMN_ERR_H

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

#define	CE_NOTE		1
#define	CE_WARN		2
#define	CE_PANIC	3

static __attribute__((unused)) void
_illumos_cmn_err(int level, const char *fmt, ...)
{
	va_list ap;

	va_start(ap, fmt);
	(void) vfprintf(stderr, fmt, ap);
	va_end(ap);
	(void) fprintf(stderr, "\n");
	if (level == CE_PANIC)
		abort();
}

static __attribute__((unused, noreturn)) void
_illumos_panic(const char *fmt, ...)
{
	va_list ap;

	va_start(ap, fmt);
	(void) vfprintf(stderr, fmt, ap);
	va_end(ap);
	(void) fprintf(stderr, "\n");
	abort();
}

#define	cmn_err	_illumos_cmn_err
#define	panic	_illumos_panic

#endif /* _DARWIN_COMPAT_SYS_CMN_ERR_H */
