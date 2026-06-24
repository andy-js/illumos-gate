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

#ifdef	__cplusplus
}
#endif

#endif	/* _SYS_FEATURE_TESTS_H */
