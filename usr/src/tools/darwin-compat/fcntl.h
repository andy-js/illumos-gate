/*
 * Darwin compatibility shim for <fcntl.h>.
 */
#ifndef _DARWIN_COMPAT_FCNTL_H
#define	_DARWIN_COMPAT_FCNTL_H

#include_next <fcntl.h>

#ifndef O_NOFOLLOW
#define	O_NOFOLLOW	0
#endif

#endif /* _DARWIN_COMPAT_FCNTL_H */
