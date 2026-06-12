/*
 * macOS compatibility header for native SGS tool builds on Darwin.
 *
 * This header is force-included (via -include) for all native Darwin builds
 * of the SGS tools (ld, libelf, libld, libconv, liblddbg).  It provides:
 *
 *  - Solaris integer type aliases (uint_t, ulong_t, etc.)
 *  - _INT*_TYPE flags required by gelf.h
 *  - Solaris threading types mapped to pthreads
 *  - Lock/unlock function mappings to pthread equivalents
 *  - sysinfo() implementation via uname()
 *
 * This is NOT included in the normal Solaris/illumos build.
 */

#ifndef _SGS_MACOS_COMPAT_H
#define _SGS_MACOS_COMPAT_H

#ifdef __APPLE__
#ifndef __ASSEMBLER__

#include <sys/types.h>
#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <sys/utsname.h>
#include <string.h>
#include <stdlib.h>	/* realpath — needed by resolvepath below */
#include <limits.h>	/* PATH_MAX */

/*
 * resolvepath(3C) — resolves symlinks like realpath(3) but without requiring
 * the path to exist fully.  On macOS, realpath() is close enough for our use.
 *
 * Define BEFORE #include <unistd.h> because the sysroot unistd.h declares
 * resolvepath as 'extern'; in C, a static inline definition preceding an
 * extern declaration is valid, but the reverse (extern then static) is an
 * error.
 */
#ifndef _RESOLVEPATH_DEFINED
#define	_RESOLVEPATH_DEFINED
static inline int
resolvepath(const char *path, char *buf, size_t bufsiz)
{
	char tmp[PATH_MAX];
	char *r = realpath(path, tmp);
	if (r == NULL)
		return (-1);
	size_t len = strlen(tmp);
	if (len >= bufsiz)
		len = bufsiz - 1;
	(void) memcpy(buf, tmp, len);
	buf[len] = '\0';
	return ((int)len);
}
#endif

#include <unistd.h>	/* getpagesize() */
#include <sys/time.h>	/* gettimeofday(), struct timeval */

/*
 * System constants missing from macOS headers.
 */
#ifndef PAGESIZE
#define	PAGESIZE	((int)getpagesize())
#endif
#ifndef MICROSEC
#define	MICROSEC	1000000L
#endif
#ifndef NANOSEC
#define	NANOSEC		1000000000LL
#endif


/*
 * Solaris signal numbers used by ELF corenote parsing (libconv/corenote.c).
 * On macOS, SIGCLD/SIGPOLL don't exist or have different numbers.
 */
#ifndef SIGCLD
#define	SIGCLD		18	/* child status change (Solaris) */
#endif
#ifndef SIGPOLL
#define	SIGPOLL		22	/* pollable event (Solaris) */
#endif
#ifndef MAXSIG
#define	MAXSIG		48
#endif

/* Solaris si_code values not present on macOS */
#ifndef SI_NOINFO
#define	SI_NOINFO	32767
#endif
#ifndef SI_DTRACE
#define	SI_DTRACE	2050
#endif
#ifndef SI_RCTL
#define	SI_RCTL		2049
#endif

/* Solaris fault constants (sys/fault.h) */
#ifndef FLTILL
#define	FLTILL		1
#define	FLTPRIV		2
#define	FLTBPT		3
#define	FLTTRACE	4
#define	FLTACCESS	5
#define	FLTBOUNDS	6
#define	FLTIOVF		7
#define	FLTEXIT		8
#define	FLTPAGE		9
#define	FLTWATCH	10
#define	FLTCPCOVF	11
#define	MAXFAULT	11
typedef int fltset_t;
#endif

/* Solaris pset constants (sys/pset.h) */
#ifndef PS_NONE
#define	PS_NONE		(-1)
#define	PS_QUERY	(-2)
#define	PS_MYID		(-3)
#define	PS_SOFT		(-4)
#define	PS_HARD		(-5)
#define	PS_QUERY_TYPE	(-6)
typedef int psetid_t;
#endif

/* Solaris privilege constants (sys/priv.h) */
#ifndef PRIV_ALL
#define	PRIV_ALL	(-1)
#define	PRIV_MULTIPLE	(-2)
#define	PRIV_NONE_PRIV	(-3)	/* Avoid clash with illumos PRIV_NONE */
#define	PRIV_ALLZONE	(-4)
#define	PRIV_GLOBAL	(-5)
/* Rename to avoid conflict with macOS PRIV_NONE if present */
#ifndef PRIV_NONE
#define	PRIV_NONE	PRIV_NONE_PRIV
#endif
#endif

/* Solaris syscall numbers used as bounds in corenote.c */
#ifndef SYS_umount2
#define	SYS_umount2	255
#endif

/*
 * _INT*_TYPE flags — required by gelf.h before it is included.
 * On illumos these come from sys/int_types.h; we set them unconditionally
 * here since we're on a 64-bit LP64 platform.
 */
#ifndef _INT64_TYPE
#define	_INT64_TYPE
#endif
#ifndef _INT32_TYPE
#define	_INT32_TYPE
#endif
#ifndef _INT16_TYPE
#define	_INT16_TYPE
#endif
#ifndef _INT8_TYPE
#define	_INT8_TYPE
#endif
#ifndef _LONGLONG_TYPE
#define	_LONGLONG_TYPE
#endif

/*
 * Solaris integer type aliases.
 */
#ifndef _UCHAR_T
#define	_UCHAR_T
typedef unsigned char		uchar_t;
#endif

#ifndef _USHORT_T
#define	_USHORT_T
typedef unsigned short		ushort_t;
#endif

#ifndef _UINT_T
#define	_UINT_T
typedef unsigned int		uint_t;
#endif

#ifndef _ULONG_T
#define	_ULONG_T
typedef unsigned long		ulong_t;
#endif

#ifndef _LONGLONG_T
#define	_LONGLONG_T
typedef long long		longlong_t;
typedef unsigned long long	ulonglong_t;
#endif

#ifndef _U_LONGLONG_T
#define	_U_LONGLONG_T
typedef unsigned long long	u_longlong_t;
#endif

#ifndef _BOOLEAN_T
#define	_BOOLEAN_T
typedef enum { B_FALSE = 0, B_TRUE = 1 } boolean_t;
#endif

#ifndef _OFFSET_T
#define	_OFFSET_T
typedef long long		offset_t;
typedef unsigned long long	u_offset_t;
#endif

#ifndef _OFF64_T
#define	_OFF64_T
typedef long long		off64_t;
#endif

#ifndef _HRTIME_T
#define	_HRTIME_T
typedef long long		hrtime_t;
#endif

/*
 * Solaris threading types, mapped to POSIX pthreads.
 * The SGS tools embed these in ELF descriptor structs but do not
 * serialize them; only correct locking behaviour is required.
 */
#ifndef _MUTEX_T
#define	_MUTEX_T
typedef pthread_mutex_t		mutex_t;
typedef mutex_t			lwp_mutex_t;
#endif

#ifndef _RWLOCK_T
#define	_RWLOCK_T
typedef pthread_rwlock_t	rwlock_t;
typedef rwlock_t		lwp_rwlock_t;
#endif

#ifndef _COND_T
#define	_COND_T
typedef pthread_cond_t		cond_t;
typedef cond_t			lwp_cond_t;
#endif

#ifndef _THREAD_T
#define	_THREAD_T
typedef unsigned int		thread_t;
/*
 * On macOS, pthread_key_t is 'unsigned long'; make thread_key_t match
 * so that &thread_key_t variables are pointer-compatible with pthread_key_t*.
 */
typedef pthread_key_t		thread_key_t;
#endif

/*
 * Static initialisers.
 */
#ifndef DEFAULTMUTEX
#define	DEFAULTMUTEX		PTHREAD_MUTEX_INITIALIZER
#endif
#ifndef DEFAULTCV
#define	DEFAULTCV		PTHREAD_COND_INITIALIZER
#endif
#ifndef DEFAULTRWLOCK
#define	DEFAULTRWLOCK		PTHREAD_RWLOCK_INITIALIZER
#endif

/*
 * Lock/unlock operations — map directly to pthread equivalents.
 * The return values match: 0 on success, errno on failure.
 */
#define	mutex_lock(m)		pthread_mutex_lock(m)
#define	mutex_unlock(m)		pthread_mutex_unlock(m)
#define	rw_rdlock(rw)		pthread_rwlock_rdlock(rw)
#define	rw_wrlock(rw)		pthread_rwlock_wrlock(rw)
#define	rw_unlock(rw)		pthread_rwlock_unlock(rw)

/*
 * Debug predicates — always return 1 (true) on macOS since the native
 * build tools are not multi-threaded.  These are only used inside assert().
 */
#define	MUTEX_HELD(m)		(1)
#define	RW_LOCK_HELD(rw)	(1)
#define	RW_READ_HELD(rw)	(1)
#define	RW_WRITE_HELD(rw)	(1)

/*
 * sysinfo(2) — returns information about the running system.
 * On macOS we satisfy the three callers in the SGS tools:
 *   SI_MACHINE  — hardware class (e.g. "i86pc")
 *   SI_PLATFORM — platform name  (e.g. "i86pc")
 *   SI_ISALIST  — ISA capability list
 *
 * SI_ISALIST is used by libconv to determine whether to report amd64 or i386
 * capability strings.  We hard-code the amd64 list since we only build 64-bit
 * native tools on macOS/x86-64.
 */

#define	SI_SYSNAME	1
#define	SI_HOSTNAME	2
#define	SI_RELEASE	3
#define	SI_VERSION	4
#define	SI_MACHINE	5
#define	SI_ARCHITECTURE	6
#define	SI_HW_SERIAL	7
#define	SI_HW_PROVIDER	8
#define	SI_SRPC_DOMAIN	9
#define	SI_SET_HOSTNAME	10
#define	SI_SET_SRPC_DOMAIN 11
#define	SI_PLATFORM	513
#define	SI_ISALIST	514
#define	SI_DHCP_CACHE	515

#define	SYS_NMLN	257

static inline long
sysinfo(int cmd, char *buf, long count)
{
	struct utsname u;
	const char *src;

	switch (cmd) {
	case SI_MACHINE:
	case SI_PLATFORM:
		/*
		 * Return "i86pc" — the illumos platform string for x86.
		 * This is used only in ELF note sections and diagnostics.
		 */
		src = "i86pc";
		break;
	case SI_ISALIST:
		/*
		 * The amd64 ISA list as returned by a 64-bit illumos kernel.
		 * libconv uses this to decide whether to display amd64 or
		 * i386 capability strings.
		 */
		src = "amd64 pentium_pro+mmx pentium_pro pentium+mmx "
		    "pentium i486 i386 i86";
		break;
	default:
		if (uname(&u) < 0)
			return (-1);
		switch (cmd) {
		case SI_SYSNAME:   src = u.sysname;  break;
		case SI_HOSTNAME:  src = u.nodename; break;
		case SI_RELEASE:   src = u.release;  break;
		case SI_VERSION:   src = u.version;  break;
		default:           return (-1);
		}
		break;
	}

	(void) strncpy(buf, src, (size_t)count - 1);
	buf[count - 1] = '\0';
	return ((long)(strlen(src) + 1));
}

/*
 * Solaris threading extras needed by libelf.
 */

/* USYNC_THREAD: Solaris synchronization scope (process-private) */
#define	USYNC_THREAD	0

/* Explicit initializers (called when elf_threaded is set) */
#define	mutex_init(m, type, arg)	pthread_mutex_init(m, NULL)
#define	mutex_destroy(m)		pthread_mutex_destroy(m)
#define	rwlock_init(rw, type, arg)	pthread_rwlock_init(rw, NULL)
#define	rwlock_destroy(rw)		pthread_rwlock_destroy(rw)

/*
 * Thread-specific data: map Solaris thr_* calls to pthread equivalents.
 *
 * THR_ONCE_KEY is the Solaris sentinel meaning "key not yet created".
 * thr_keycreate_once() creates the key atomically if it has the sentinel value.
 * Use (pthread_key_t)-1 — valid keys on macOS start at 0, so this is safe.
 */
#define	THR_ONCE_KEY		((pthread_key_t)-1UL)

static inline int
thr_keycreate_once(pthread_key_t *keyp, void (*dtor)(void *))
{
	/*
	 * The native build tools are single-threaded in practice; a simple
	 * check-and-create is sufficient.  We compare against THR_ONCE_KEY
	 * which is an invalid key value on macOS (valid keys start at 0).
	 */
	if (*keyp == THR_ONCE_KEY)
		return (pthread_key_create(keyp, dtor));
	return (0);
}

#define	thr_setspecific(key, val)	pthread_setspecific(key, val)
#define	thr_getspecific(key, valp)	(*(valp) = pthread_getspecific(key), 0)

/* thr_main(): non-zero if called from the main thread. */
static inline int
thr_main(void)
{
	return (1);	/* native build tools are effectively single-threaded */
}

/* MIN/MAX macros — macOS has them in sys/param.h but not always visible */
#ifndef MAX
#define	MAX(a, b)	((a) > (b) ? (a) : (b))
#endif
#ifndef MIN
#define	MIN(a, b)	((a) < (b) ? (a) : (b))
#endif

/*
 * __libc_threaded — Solaris libc private symbol indicating multiple threads
 * exist in the process.  On macOS, macOS always has full pthread support;
 * provide the symbol as a weak definition so that libelf's data.c can take
 * its address (int *_elf_libc_threaded = &__libc_threaded).
 *
 * Using __attribute__((weak)) allows multiple translation units to define
 * it; the linker deduplicates and keeps one copy.
 */
__attribute__((visibility("hidden"))) __attribute__((weak)) int __libc_threaded = 1;

#endif /* __ASSEMBLER__ */
#endif /* __APPLE__ */
#endif /* _SGS_MACOS_COMPAT_H */
