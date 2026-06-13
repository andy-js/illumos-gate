/*
 * Darwin compatibility shim for <unistd.h>.
 *
 * Old Solaris K&R code (e.g. tic) declares 'extern long lseek()' where Solaris
 * defines off_t as long.  On macOS x86_64, off_t is long long, causing a
 * "conflicting types for 'lseek'" error when <unistd.h> has already been
 * seen.  We hide the system lseek() prototype, then re-declare it with 'long'
 * return type (safe: both are 64-bit on x86_64) so the K&R redeclaration only
 * produces a -Wdeprecated-non-prototype warning rather than a hard error.
 */
#ifndef _DARWIN_COMPAT_UNISTD_H
#define	_DARWIN_COMPAT_UNISTD_H

/* Rename lseek before the system header declares it with off_t return type. */
#define	lseek __darwin_lseek_hidden
#include_next <unistd.h>
#undef lseek

#include <stdlib.h>

/* Re-declare with Solaris-compatible 'long' return (long == long long == 64-bit). */
extern long lseek(int, long, int);

static inline const char *
getexecname(void)
{
	return (getprogname());
}

#endif /* _DARWIN_COMPAT_UNISTD_H */
