/*
 * include_darwin/sys/cmn_err.h — for native macOS SGS builds.
 *
 * Provides the minimal subset of illumos cmn_err.h needed by the SGS tools:
 * CE_* severity codes and panic() (used in avl.c as a last-resort abort).
 * On Solaris: pass through to the real sys/cmn_err.h.
 */
#ifdef __APPLE__

#ifndef _DARWIN_SGS_SYS_CMN_ERR_H
#define	_DARWIN_SGS_SYS_CMN_ERR_H

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

#define	CE_CONT		0
#define	CE_NOTE		1
#define	CE_WARN		2
#define	CE_PANIC	3
#define	CE_IGNORE	4

static inline void __attribute__((noreturn, format(printf, 1, 2)))
panic(const char *fmt, ...)
{
	va_list ap;
	(void) fprintf(stderr, "panic: ");
	va_start(ap, fmt);
	(void) vfprintf(stderr, fmt, ap);
	va_end(ap);
	(void) fprintf(stderr, "\n");
	abort();
}

static inline void __attribute__((format(printf, 2, 3)))
cmn_err(int level, const char *fmt, ...)
{
	va_list ap;
	if (level == CE_PANIC) {
		(void) fprintf(stderr, "panic: ");
		va_start(ap, fmt);
		(void) vfprintf(stderr, fmt, ap);
		va_end(ap);
		(void) fprintf(stderr, "\n");
		abort();
	}
}

#endif	/* _DARWIN_SGS_SYS_CMN_ERR_H */

#else	/* !__APPLE__ */
#include_next <sys/cmn_err.h>
#endif
