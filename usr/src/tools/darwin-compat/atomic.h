/*
 * Darwin compatibility shim for Solaris <atomic.h>.
 */
#ifndef _DARWIN_COMPAT_ATOMIC_H
#define	_DARWIN_COMPAT_ATOMIC_H

#include <stdint.h>
#include <sys/types.h>

static inline void
atomic_inc_uint(uint_t *target)
{
	(void)__sync_add_and_fetch(target, 1);
}

static inline uint32_t
atomic_add_32_nv(uint32_t *target, int32_t value)
{
	return (__sync_add_and_fetch(target, value));
}

static inline void
atomic_add_32(uint32_t *target, int32_t value)
{
	(void)__sync_add_and_fetch(target, value);
}

#endif /* _DARWIN_COMPAT_ATOMIC_H */
