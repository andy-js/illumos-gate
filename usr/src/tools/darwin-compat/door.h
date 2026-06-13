/*
 * Darwin compatibility shim for Solaris doors.
 */
#ifndef _DARWIN_COMPAT_DOOR_H
#define	_DARWIN_COMPAT_DOOR_H

#include <errno.h>
#include <stdint.h>
#include <stddef.h>
#include <sys/types.h>
#include <unistd.h>

#include <ucred.h>

typedef uint64_t door_id_t;

typedef struct door_desc {
	uint_t d_attributes;
	union {
		struct {
			int d_descriptor;
			int d_id;
		} d_desc;
	} d_data;
} door_desc_t;

typedef struct door_arg {
	void *data_ptr;
	size_t data_size;
	door_desc_t *desc_ptr;
	uint_t desc_num;
	char *rbuf;
	size_t rsize;
} door_arg_t;

typedef struct door_info {
	pid_t di_target;
	door_id_t di_uniquifier;
} door_info_t;

#define	DOOR_DESCRIPTOR	0x0001
#define	DOOR_RELEASE	0x0002
#define	DOOR_UNREF	0x0004
#define	DOOR_REFUSE_DESC	0x0008
#define	DOOR_NO_CANCEL	0x0010
#define	DOOR_PARAM_DATA_MIN	1
#define	DOOR_PARAM_DATA_MAX	2
#define	DOOR_UNREF_DATA	((char *)-1)

static inline int
door_call(int fd __attribute__((unused)), door_arg_t *arg __attribute__((unused)))
{
	errno = ENOTSUP;
	return (-1);
}

static inline int
door_info(int fd, door_info_t *info)
{
	if (info != NULL) {
		info->di_target = getpid();
		info->di_uniquifier = (door_id_t)fd;
	}
	return (0);
}

static inline int
door_create(void (*fn)(void *, char *, size_t, door_desc_t *, uint_t)
    __attribute__((unused)), void *cookie __attribute__((unused)),
    uint_t flags __attribute__((unused)))
{
	errno = ENOTSUP;
	return (-1);
}

static inline int
door_revoke(int fd __attribute__((unused)))
{
	return (0);
}

static inline int
door_return(char *data_ptr __attribute__((unused)),
    size_t data_size __attribute__((unused)),
    door_desc_t *desc_ptr __attribute__((unused)),
    uint_t desc_num __attribute__((unused)))
{
	errno = ENOTSUP;
	return (-1);
}

static inline int
door_setparam(int fd __attribute__((unused)), int param __attribute__((unused)),
    size_t value __attribute__((unused)))
{
	return (0);
}

static inline int
door_server_create(void (*fn)(door_info_t *) __attribute__((unused)))
{
	return (0);
}

#endif /* _DARWIN_COMPAT_DOOR_H */
