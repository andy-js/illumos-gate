/*
 * Darwin compatibility replacement for <sys/debug.h>.
 *
 * On macOS there is no assfail()/assfail3() in the system libraries.  This
 * header provides inline definitions of those functions and then redefines
 * the ASSERT/VERIFY macro family to use them, completely replacing the
 * illumos sys/debug.h (whose guard _SYS_DEBUG_H we set below to prevent it
 * from being included via the -idirafter path).
 */

#ifndef _DARWIN_COMPAT_SYS_DEBUG_H
#define	_DARWIN_COMPAT_SYS_DEBUG_H

/* Block the illumos uts/common/sys/debug.h from being pulled in. */
#define	_SYS_DEBUG_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/ccompile.h>
#include <sys/note.h>

static __inline__ void __attribute__((noreturn))
assfail(const char *assertion, const char *file, int line)
{
	(void) fprintf(stderr, "assertion failed: %s, file %s, line %d\n",
	    assertion, file, line);
	abort();
}

static __inline__ void __attribute__((noreturn))
assfail3(const char *assertion, uintmax_t lv,
    const char *op, uintmax_t rv, const char *file, int line)
{
	(void) fprintf(stderr,
	    "assertion failed: %s (0x%jx %s 0x%jx), file %s, line %d\n",
	    assertion, (uintmax_t)lv, op, (uintmax_t)rv, file, line);
	abort();
}

#define	VERIFY(EX) ((void)((EX) || (assfail(#EX, __FILE__, __LINE__), 0)))
#define	ASSERT(EX) ((void)0)

#if defined(_LP64)
#define	ASSERT64(x)	ASSERT(x)
#define	ASSERT32(x)
#else
#define	ASSERT64(x)
#define	ASSERT32(x)	ASSERT(x)
#endif

#define	IMPLY(A, B)  ((void)0)
#define	EQUIV(A, B)  ((void)0)

#define	VERIFY3_IMPL(LEFT, OP, RIGHT, TYPE) do { \
	const TYPE __left = (TYPE)(LEFT); \
	const TYPE __right = (TYPE)(RIGHT); \
	if (!(__left OP __right)) \
		assfail3(#LEFT " " #OP " " #RIGHT, \
		    (uintmax_t)__left, #OP, (uintmax_t)__right, \
		    __FILE__, __LINE__); \
_NOTE(CONSTCOND) } while (0)

#define	VERIFY3B(x, y, z)	VERIFY3_IMPL(x, y, z, boolean_t)
#define	VERIFY3S(x, y, z)	VERIFY3_IMPL(x, y, z, int64_t)
#define	VERIFY3U(x, y, z)	VERIFY3_IMPL(x, y, z, uint64_t)
#define	VERIFY3P(x, y, z)	VERIFY3_IMPL(x, y, z, uintptr_t)
#define	VERIFY0(x)		VERIFY3_IMPL(x, ==, 0, uintmax_t)

#define	ASSERT3B(x, y, z)	((void)0)
#define	ASSERT3S(x, y, z)	((void)0)
#define	ASSERT3U(x, y, z)	((void)0)
#define	ASSERT3P(x, y, z)	((void)0)
#define	ASSERT0(x)		((void)0)

/* CTASSERT: compile-time assertion (C11 _Static_assert). */
#ifndef CTASSERT
#define	CTASSERT(x)		_Static_assert(x, #x)
#endif

#endif /* _DARWIN_COMPAT_SYS_DEBUG_H */
