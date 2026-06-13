/*
 * Darwin compatibility shim for Solaris BSM audit event interfaces.
 */
#ifndef _DARWIN_COMPAT_BSM_ADT_EVENT_H
#define	_DARWIN_COMPAT_BSM_ADT_EVENT_H

#include <stdlib.h>
#include <bsm/adt.h>

typedef int adt_event_id_t;
typedef int adt_status_t;

#define	ADT_SUCCESS		0
#define	ADT_FAILURE		-1
#define	ADT_FAIL_VALUE_AUTH	1

#define	ADT_smf_annotation	1000
#define	ADT_smf_attach_snap	1001
#define	ADT_smf_change_prop	1002
#define	ADT_smf_clear		1003
#define	ADT_smf_create		1004
#define	ADT_smf_create_npg	1005
#define	ADT_smf_create_pg	1006
#define	ADT_smf_create_prop	1007
#define	ADT_smf_create_snap	1008
#define	ADT_smf_degrade		1009
#define	ADT_smf_delete		1010
#define	ADT_smf_delete_npg	1011
#define	ADT_smf_delete_pg	1012
#define	ADT_smf_delete_prop	1013
#define	ADT_smf_delete_snap	1014
#define	ADT_smf_disable		1015
#define	ADT_smf_enable		1016
#define	ADT_smf_immediate_degrade	1017
#define	ADT_smf_immediate_maintenance	1018
#define	ADT_smf_immtmp_maintenance	1019
#define	ADT_smf_maintenance	1020
#define	ADT_smf_milestone	1021
#define	ADT_smf_read_prop	1022
#define	ADT_smf_refresh		1023
#define	ADT_smf_restart		1024
#define	ADT_smf_tmp_disable	1025
#define	ADT_smf_tmp_enable	1026
#define	ADT_smf_tmp_maintenance	1027

typedef struct adt_event_common {
	const char *auth_used;
	const char *fmri;
	const char *type;
	const char *value;
	const char *name;
	const char *old_fmri;
	const char *old_name;
	const char *new_fmri;
	const char *new_name;
	const char *operation;
	const char *file;
} adt_event_common_t;

typedef struct adt_event_data {
	adt_event_common_t adt_smf_annotation;
	adt_event_common_t adt_smf_attach_snap;
	adt_event_common_t adt_smf_change_prop;
	adt_event_common_t adt_smf_clear;
	adt_event_common_t adt_smf_create;
	adt_event_common_t adt_smf_create_npg;
	adt_event_common_t adt_smf_create_pg;
	adt_event_common_t adt_smf_create_prop;
	adt_event_common_t adt_smf_create_snap;
	adt_event_common_t adt_smf_degrade;
	adt_event_common_t adt_smf_delete;
	adt_event_common_t adt_smf_delete_npg;
	adt_event_common_t adt_smf_delete_pg;
	adt_event_common_t adt_smf_delete_prop;
	adt_event_common_t adt_smf_delete_snap;
	adt_event_common_t adt_smf_disable;
	adt_event_common_t adt_smf_enable;
	adt_event_common_t adt_smf_immediate_degrade;
	adt_event_common_t adt_smf_immediate_maintenance;
	adt_event_common_t adt_smf_immtmp_maintenance;
	adt_event_common_t adt_smf_maintenance;
	adt_event_common_t adt_smf_milestone;
	adt_event_common_t adt_smf_read_prop;
	adt_event_common_t adt_smf_refresh;
	adt_event_common_t adt_smf_restart;
	adt_event_common_t adt_smf_tmp_disable;
	adt_event_common_t adt_smf_tmp_enable;
	adt_event_common_t adt_smf_tmp_maintenance;
} adt_event_data_t;

static inline adt_event_data_t *
adt_alloc_event(adt_session_data_t *session __attribute__((unused)),
    adt_event_id_t event_id __attribute__((unused)))
{
	return (calloc(1, sizeof (adt_event_data_t)));
}

static inline void
adt_free_event(adt_event_data_t *event)
{
	free(event);
}

static inline int
adt_put_event(adt_event_data_t *event __attribute__((unused)),
    adt_status_t status __attribute__((unused)),
    adt_status_t ret __attribute__((unused)))
{
	return (0);
}

#endif /* _DARWIN_COMPAT_BSM_ADT_EVENT_H */
