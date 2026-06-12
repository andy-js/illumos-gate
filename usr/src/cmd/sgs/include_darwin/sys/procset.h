/*
 * include_darwin/sys/procset.h — for macOS SGS builds.
 * Provides the illumos idtype_t (with all values) needed by procfs.h.
 * macOS's sys/wait.h defines a minimal idtype_t; we undefine and replace.
 */
#ifdef __APPLE__

#ifndef _DARWIN_SGS_SYS_PROCSET_H
#define	_DARWIN_SGS_SYS_PROCSET_H

#include <macos_compat.h>

/* Remove macOS's minimal idtype_t if already defined via sys/wait.h */
#undef P_ALL
#undef P_PID
#undef P_PGID

typedef enum idtype {
	P_PID	= 0,
	P_PPID	= 1,
	P_PGID	= 2,
	P_SID	= 3,
	P_CID	= 4,
	P_UID	= 5,
	P_GID	= 6,
	P_ALL	= 7,
	P_LWPID	= 8,
	P_TASKID = 9,
	P_PROJID = 10,
	P_POOLID = 11,
	P_ZONEID = 12,
	P_CTID	= 13,
	P_CPUID = 14,
	P_PSETID = 15
} idtype_t;

typedef	int	id_t;

#endif	/* _DARWIN_SGS_SYS_PROCSET_H */

#else	/* !__APPLE__ */
#include_next <sys/procset.h>
#endif
