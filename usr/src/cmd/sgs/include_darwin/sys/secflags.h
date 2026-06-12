/*
 * include_darwin/sys/secflags.h — minimal stub for macOS SGS builds.
 * Only the types used by libconv (secflagset_t) are provided here.
 * On Solaris: pass through to the real sys/secflags.h.
 */
#ifdef __APPLE__

#ifndef _DARWIN_SGS_SYS_SECFLAGS_H
#define	_DARWIN_SGS_SYS_SECFLAGS_H

#include <macos_compat.h>

/* secflagset_t is a bitmask of process security flags */
typedef uint64_t secflagset_t;

#define	PROC_SEC_ASLR		0
#define	PROC_SEC_FORBIDNULLMAP	1
#define	PROC_SEC_NOEXECSTACK	2

typedef struct psecflags {
	secflagset_t psf_effective;
	secflagset_t psf_inherit;
	secflagset_t psf_lower;
	secflagset_t psf_upper;
} psecflags_t;

typedef struct secflagdelta {
	secflagset_t psd_ass;
	secflagset_t psd_rem;
	secflagset_t psd_add;
} secflagdelta_t;

static inline int secflag_to_bit(int f) { return (1 << f); }

#endif	/* _DARWIN_SGS_SYS_SECFLAGS_H */

#else	/* !__APPLE__ */
#include_next <sys/secflags.h>
#endif
