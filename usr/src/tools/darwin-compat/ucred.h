/*
 * Darwin compatibility shim for Solaris ucred(3C).
 */
#ifndef _DARWIN_COMPAT_UCRED_H
#define	_DARWIN_COMPAT_UCRED_H

#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

typedef struct priv_set {
	int ps_full;
} priv_set_t;

typedef struct ucred {
	pid_t uc_pid;
	uid_t uc_euid;
	zoneid_t uc_zoneid;
	priv_set_t uc_privs;
} ucred_t;

static inline size_t
ucred_size(void)
{
	return (sizeof (ucred_t));
}

static inline ucred_t *
ucred_get(pid_t pid)
{
	ucred_t *uc;

	uc = calloc(1, sizeof (*uc));
	if (uc != NULL) {
		uc->uc_pid = pid;
		uc->uc_euid = geteuid();
		uc->uc_zoneid = 0;
		uc->uc_privs.ps_full = (geteuid() == 0);
	}
	return (uc);
}

static inline void
ucred_free(ucred_t *uc)
{
	free(uc);
}

static inline uid_t
ucred_geteuid(const ucred_t *uc)
{
	return (uc != NULL ? uc->uc_euid : geteuid());
}

static inline pid_t
ucred_getpid(const ucred_t *uc)
{
	return (uc != NULL ? uc->uc_pid : getpid());
}

static inline zoneid_t
ucred_getzoneid(const ucred_t *uc)
{
	return (uc != NULL ? uc->uc_zoneid : 0);
}

#define	PRIV_EFFECTIVE	1

static inline const priv_set_t *
ucred_getprivset(const ucred_t *uc, int set __attribute__((unused)))
{
	return (uc != NULL ? &uc->uc_privs : NULL);
}

#endif /* _DARWIN_COMPAT_UCRED_H */
