/*
 * include_darwin/sys/time_impl.h — for native macOS SGS builds.
 * On macOS: include macOS time.h and add Solaris timestruc_t alias.
 * On Solaris: pass through to the real sys/time_impl.h.
 */
#ifdef __APPLE__

#ifndef _DARWIN_SGS_SYS_TIME_IMPL_H
#define	_DARWIN_SGS_SYS_TIME_IMPL_H

#include <time.h>
#include <sys/time.h>

#ifndef _TIMESPEC_T
#define	_TIMESPEC_T
typedef struct timespec	timespec_t;
typedef struct timespec	timestruc_t;
#endif

#endif	/* _DARWIN_SGS_SYS_TIME_IMPL_H */

#else	/* !__APPLE__ */
#include_next <sys/time_impl.h>
#endif
