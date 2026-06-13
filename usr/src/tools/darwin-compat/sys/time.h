/*
 * Darwin compatibility shim for <sys/time.h>.
 */
#ifndef _DARWIN_COMPAT_SYS_TIME_H
#define	_DARWIN_COMPAT_SYS_TIME_H

#include_next <sys/time.h>

#include <stdint.h>
#include <time.h>

static inline int64_t
gethrtime(void)
{
	struct timespec ts;

	(void) clock_gettime(CLOCK_MONOTONIC, &ts);
	return ((int64_t)ts.tv_sec * 1000000000LL + ts.tv_nsec);
}

#ifndef MILLISEC
#define	MILLISEC	1000
#endif
#ifndef MICROSEC
#define	MICROSEC	1000000
#endif
#ifndef NANOSEC
#define	NANOSEC		1000000000LL
#endif

#endif /* _DARWIN_COMPAT_SYS_TIME_H */
