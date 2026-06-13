/*
 * Darwin compatibility stub for <sys/stropts.h>.
 *
 * macOS does not have STREAMS.  This stub satisfies includes in illumos source
 * files (e.g. common/nvpair/nvpair.c) that include stropts.h but do not
 * actually use any STREAMS functionality when compiled for user-space.
 */

#ifndef _DARWIN_COMPAT_SYS_STROPTS_H
#define	_DARWIN_COMPAT_SYS_STROPTS_H

/* Prevent the illumos uts/common/sys/stropts.h from being included. */
#define	_SYS_STROPTS_H

#include <errno.h>

static inline int
fattach(int fd __attribute__((unused)), const char *path __attribute__((unused)))
{
	errno = ENOTSUP;
	return (-1);
}

static inline int
fdetach(const char *path __attribute__((unused)))
{
	errno = ENOTSUP;
	return (-1);
}

#endif /* _DARWIN_COMPAT_SYS_STROPTS_H */
