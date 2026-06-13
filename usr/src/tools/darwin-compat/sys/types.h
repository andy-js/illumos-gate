/*
 * Darwin compatibility: provides Solaris-specific type aliases on top of
 * the macOS system types.  Intercepts <sys/types.h> angle-bracket includes
 * so that when illumos CTF headers pull it in, they get macOS types first
 * (via #include_next, which finds the macOS SDK sys/types.h because
 * $(SRC)/uts/common is added via -idirafter and thus comes AFTER the SDK
 * in the search order) followed by Solaris-specific aliases.
 *
 * This header must appear in an include path BEFORE $(SRC)/uts/common so
 * it is found first on an unqualified <sys/types.h> lookup.
 *
 * The CTF tools preamble in ctf_headers.h sets _SYS_TYPES_H (the illumos
 * guard) before any includes, so if #include_next somehow encounters the
 * illumos uts/common/sys/types.h, it will be skipped.
 */

#ifndef _DARWIN_COMPAT_SYS_TYPES_H
#define	_DARWIN_COMPAT_SYS_TYPES_H

/*
 * Reach the macOS SDK sys/types.h via #include_next.
 * Because $(SRC)/uts/common is listed via -idirafter (after the SDK),
 * #include_next skips darwin-compat and finds the macOS SDK version first.
 */
#include_next <sys/types.h>

/*
 * stdint.h provides uint64_t, int64_t etc. which the Solaris aliases below
 * depend on.  Include it here so the typedefs compile regardless of whether
 * the caller has already included it.
 * stddef.h provides NULL which kernel-shared code (e.g. common/list/list.c)
 * relies on sys/types.h defining.
 */
#include <stdint.h>
#include <stddef.h>

/* Solaris-specific type aliases not present in macOS. */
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

/* Solaris 64-bit pad type. */
#ifndef _UPAD64_T
#define	_UPAD64_T
typedef uint64_t		upad64_t;
#endif

/* Solaris explicit 64-bit file offset (illumos off64_t is always int64_t). */
#ifndef _OFF64_T
#define	_OFF64_T
typedef int64_t			off64_t;
#endif

/* Solaris page-frame and page-count types. */
#ifndef _PFN_T
#define	_PFN_T
typedef ulong_t		pfn_t;
typedef ulong_t		pgcnt_t;
#endif

/* boolean_t and B_TRUE/B_FALSE: illumos boolean type. */
/*
 * macOS defines boolean_t as 'unsigned int' via mach/boolean.h.  We use
 * the same underlying type so that macOS mach headers can safely include
 * their boolean_t afterwards without a typedef conflict.
 * B_FALSE/B_TRUE are defined as macros (not enum) for the same reason.
 */
#ifndef _BOOLEAN_T
#define	_BOOLEAN_T
typedef unsigned int	boolean_t;
#endif
#ifndef B_FALSE
#define	B_FALSE	0
#endif
#ifndef B_TRUE
#define	B_TRUE	1
#endif

/* hrtime_t: Solaris high-resolution time (nanoseconds since boot). */
#ifndef _HRTIME_T
#define	_HRTIME_T
typedef int64_t		hrtime_t;
#endif

/*
 * timestruc_t: Solaris alias for struct timespec.
 * Used by illumos source (e.g. make) that includes <sys/time.h> expecting
 * this typedef, which macOS does not provide.
 */
#ifndef _TIMESTRUC_T
#define	_TIMESTRUC_T
#include <sys/time.h>
typedef struct timespec	timestruc_t;
#endif

/* id_t: numeric identifier type (commonly used by Solaris). */
#ifndef _ID_T
#define	_ID_T
typedef int		id_t;
#endif

/* Solaris zone type. */
#ifndef _ZONEID_T
#define	_ZONEID_T
typedef int		zoneid_t;
#endif

/* Solaris long long convenience aliases. */
#ifndef _LONGLONG_T
#define	_LONGLONG_T
typedef long long		longlong_t;
#endif
#ifndef _U_LONGLONG_T
#define	_U_LONGLONG_T
typedef unsigned long long	u_longlong_t;
#endif

/*
 * Pull in ccompile.h so that __NORETURN and other GCC-attribute macros
 * are defined for code that includes <sys/types.h> without explicitly
 * including <sys/ccompile.h>.  This mirrors what illumos sys/types.h
 * does transitively (via sys/feature_tests.h -> sys/ccompile.h).
 */
#include <sys/ccompile.h>

/* major_t / minor_t: Solaris device number component types. */
#ifndef _MAJOR_T
#define	_MAJOR_T
typedef unsigned int	major_t;
#endif
#ifndef _MINOR_T
#define	_MINOR_T
typedef unsigned int	minor_t;
#endif

#ifndef MAXPATHLEN
#define	MAXPATHLEN	1024
#endif

/*
 * Define _SYS_TYPES_H so that the illumos uts/common/sys/types.h
 * (found via -idirafter) is skipped.  Its heavy include chain (isa_defs,
 * stream types, etc.) is not compatible with macOS headers.
 */
#define	_SYS_TYPES_H

#endif /* _DARWIN_COMPAT_SYS_TYPES_H */
