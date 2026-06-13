/*
 * Darwin compatibility shim for Solaris <sys/secflags.h>.
 */
#ifndef _DARWIN_COMPAT_SYS_SECFLAGS_H
#define	_DARWIN_COMPAT_SYS_SECFLAGS_H

#include <sys/types.h>

typedef uint64_t secflagset_t;

typedef struct secflagdelta {
	secflagset_t psd_add;
	secflagset_t psd_rem;
	secflagset_t psd_assign;
	boolean_t psd_ass_active;
} secflagdelta_t;

typedef int secflag_t;

static inline const char *
secflag_to_str(secflag_t flag __attribute__((unused)))
{
	return (NULL);
}

static inline void
secflag_set(secflagset_t *set, secflag_t flag)
{
	if (set != NULL)
		*set |= (1ULL << flag);
}

#endif /* _DARWIN_COMPAT_SYS_SECFLAGS_H */
