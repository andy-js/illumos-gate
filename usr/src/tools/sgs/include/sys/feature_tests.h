/*
 * Minimal sys/feature_tests.h stub for native macOS builds of SGS tools.
 * On Solaris this header defines POSIX/XPG feature test macros and pulls in
 * sys/isa_defs.h and sys/ccompile.h.  For the native (host) tool builds we
 * just need it to exist so that sys/elftypes.h compiles; the compiler already
 * defines _LP64 on 64-bit macOS with -m64.
 */

#ifndef _SYS_FEATURE_TESTS_H
#define	_SYS_FEATURE_TESTS_H

#ifdef	__cplusplus
extern "C" {
#endif

/*
 * The illumos stdio.h uses _RESTRICT_KYWD as a qualifier keyword in function
 * prototype parameter lists (e.g. fopen(const char *_RESTRICT_KYWD, ...)).
 * Without a definition clang treats it as a literal parameter name, causing
 * "redefinition of parameter" errors when the same name appears twice in one
 * prototype.  Native SGS tools are compiled in C17 mode where restrict is
 * valid, so define it unconditionally here.
 */
#define	_RESTRICT_KYWD	restrict

/*
 * When sgs/include is placed before the illumos proto-area include path,
 * this stub is picked up instead of the real sys/feature_tests.h which
 * normally includes sys/ccompile.h.  Tools like elfcap.chk also include
 * illumos system headers (stdio.h, stdlib.h) that rely on the compiler-
 * attribute macros (__PRINTFLIKE, __NORETURN, etc.) defined in ccompile.h.
 * Provide equivalent definitions here so those headers compile correctly
 * under macOS Clang.
 */
#if defined(__GNUC__) || defined(__ATTRIBUTE_IMPLEMENTED)
#define	__PRINTFLIKE(__n)	__attribute__((__format__(printf, __n, (__n)+1)))
#define	__VPRINTFLIKE(__n)	__attribute__((__format__(printf, __n, 0)))
#define	__KPRINTFLIKE(__n)	__attribute__((__format__(printf, __n, (__n)+1)))
#define	__KVPRINTFLIKE(__n)	__attribute__((__format__(printf, __n, 0)))
#ifndef	__NORETURN
#define	__NORETURN		__attribute__((__noreturn__))
#endif
#else
#define	__PRINTFLIKE(__n)
#define	__VPRINTFLIKE(__n)
#define	__KPRINTFLIKE(__n)
#define	__KVPRINTFLIKE(__n)
#ifndef	__NORETURN
#define	__NORETURN
#endif
#endif	/* __GNUC__ || __ATTRIBUTE_IMPLEMENTED */

/* _NORETURN_KYWD is used in illumos stdlib.h for abort() etc. */
#ifndef	_NORETURN_KYWD
#define	_NORETURN_KYWD	/* nothing — C89 compat */
#endif

#ifdef	__cplusplus
}
#endif

#endif	/* _SYS_FEATURE_TESTS_H */
