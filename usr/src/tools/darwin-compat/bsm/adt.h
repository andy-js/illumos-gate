/*
 * Darwin compatibility shim for Solaris BSM audit interfaces.
 */
#ifndef _DARWIN_COMPAT_BSM_ADT_H
#define	_DARWIN_COMPAT_BSM_ADT_H

#include <stdlib.h>
#include <ucred.h>

typedef unsigned int au_asid_t;
typedef uid_t au_id_t;

typedef struct adt_session_data {
	au_asid_t asid;
	au_id_t auid;
} adt_session_data_t;

#define	ADT_NEW		1
#define	AUC_AUDITING	1

static inline int
adt_audit_state(int state __attribute__((unused)))
{
	return (0);
}

static inline int
adt_start_session(adt_session_data_t **session, void *cookie __attribute__((unused)),
    uint_t flags __attribute__((unused)))
{
	if (session == NULL)
		return (-1);
	*session = calloc(1, sizeof (**session));
	return (*session == NULL ? -1 : 0);
}

static inline int
adt_end_session(adt_session_data_t *session)
{
	free(session);
	return (0);
}

static inline int
adt_set_from_ucred(adt_session_data_t *session, const ucred_t *cred, int flags
    __attribute__((unused)))
{
	if (session != NULL && cred != NULL)
		session->auid = ucred_geteuid(cred);
	return (0);
}

static inline int
adt_get_asid(const adt_session_data_t *session, au_asid_t *asid)
{
	if (session != NULL && asid != NULL)
		*asid = session->asid;
	return (0);
}

static inline int
adt_set_asid(adt_session_data_t *session, au_asid_t asid)
{
	if (session != NULL)
		session->asid = asid;
	return (0);
}

static inline int
adt_get_auid(const adt_session_data_t *session, au_id_t *auid)
{
	if (session != NULL && auid != NULL)
		*auid = session->auid;
	return (0);
}

static inline au_asid_t
adt_get_unique_id(au_id_t auid)
{
	return ((au_asid_t)auid + 1);
}

#endif /* _DARWIN_COMPAT_BSM_ADT_H */
