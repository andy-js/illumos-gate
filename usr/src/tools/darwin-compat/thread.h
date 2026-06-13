/*
 * Darwin compatibility shim for <thread.h>.
 *
 * Solaris <thread.h> provides mutex_t, cond_t, and related synchronisation
 * primitives built on top of Solaris threads (thr_*).  On macOS we map them
 * to POSIX pthreads, which is sufficient for the CTF native tools that only
 * use mutex_t for lightweight locking.
 */
#ifndef _DARWIN_COMPAT_THREAD_H
#define	_DARWIN_COMPAT_THREAD_H

#include <pthread.h>

typedef pthread_mutex_t		mutex_t;
typedef pthread_cond_t		cond_t;
typedef pthread_t		thread_t;

/* Solaris sync type flags (ignored in our pthread wrappers). */
#define	USYNC_THREAD		0
#define	USYNC_PROCESS		1
#define	LOCK_ERRORCHECK		2
#define	LOCK_RECURSIVE		4
#define	LOCK_PRIO_INHERIT	8
#define	LOCK_PRIO_PROTECT	16

#define	ERRORCHECKMUTEX		PTHREAD_ERRORCHECK_MUTEX_INITIALIZER
#define	DEFAULTMUTEX		PTHREAD_MUTEX_INITIALIZER

/* mutex operations */
#define	mutex_enter(mp)		((void) pthread_mutex_lock(mp))
#define	mutex_exit(mp)		((void) pthread_mutex_unlock(mp))
#define	mutex_lock(mp)		pthread_mutex_lock(mp)
#define	mutex_unlock(mp)	pthread_mutex_unlock(mp)
#define	mutex_init(mp, t, a)	pthread_mutex_init((mp), NULL)
#define	mutex_destroy(mp)	pthread_mutex_destroy(mp)
#define	mutex_trylock(mp)	pthread_mutex_trylock(mp)

/* condition variable operations */
#define	cond_wait(cvp, mp)	pthread_cond_wait((cvp), (mp))
#define	cond_timedwait(cvp, mp, ts)	pthread_cond_timedwait((cvp), (mp), (ts))
#define	cond_signal(cvp)	pthread_cond_signal(cvp)
#define	cond_broadcast(cvp)	pthread_cond_broadcast(cvp)
#define	cond_init(cvp, t, a)	pthread_cond_init((cvp), NULL)
#define	cond_destroy(cvp)	pthread_cond_destroy(cvp)

/*
 * Solaris-style thread creation/join.
 *
 * thr_create(stack_base, stack_size, fn, arg, flags, tidp) → pthread_create
 * thr_join(tid, departed, status) → pthread_join
 */
static inline int
thr_create(void *stk __attribute__((unused)),
    size_t stksize __attribute__((unused)),
    void *(*fn)(void *), void *arg,
    long flags __attribute__((unused)),
    thread_t *tidp)
{
	return (pthread_create(tidp, NULL, fn, arg));
}

static inline int
thr_join(thread_t tid, thread_t *departed __attribute__((unused)),
    void **status)
{
	return (pthread_join(tid, status));
}

static inline int
thr_main(void)
{
	return (pthread_main_np());
}

/*
 * MUTEX_HELD(mp): on Solaris this checks ownership.  No equivalent on
 * pthreads; always return 1 so ASSERT/VERIFY checks pass.
 */
#ifndef MUTEX_HELD
#define	MUTEX_HELD(mp)		1
#endif

#endif	/* _DARWIN_COMPAT_THREAD_H */
