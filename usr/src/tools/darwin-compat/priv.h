/*
 * Darwin compatibility shim for Solaris privileges.
 */
#ifndef _DARWIN_COMPAT_PRIV_H
#define	_DARWIN_COMPAT_PRIV_H

#include <ucred.h>

static inline int
priv_isfullset(const priv_set_t *ps)
{
	return (ps != NULL && ps->ps_full != 0);
}

static inline int
priv_issubset(const priv_set_t *a, const priv_set_t *b)
{
	if (a == NULL || b == NULL)
		return (0);
	return (!a->ps_full || b->ps_full);
}

static inline int
priv_ismember(const priv_set_t *ps, const char *name __attribute__((unused)))
{
	return (priv_isfullset(ps));
}

#endif /* _DARWIN_COMPAT_PRIV_H */
