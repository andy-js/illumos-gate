/*
 * Darwin compatibility shim for <synch.h>.
 *
 * Solaris <synch.h> provides the same synchronisation primitives as
 * <thread.h> plus some extras (semaphores, etc.).  For our purposes,
 * redirecting to our thread.h shim is sufficient.
 */
#ifndef _DARWIN_COMPAT_SYNCH_H
#define	_DARWIN_COMPAT_SYNCH_H

#include <thread.h>

#endif	/* _DARWIN_COMPAT_SYNCH_H */
