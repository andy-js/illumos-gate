/*
 * include_darwin/sys/ctype.h — stub for native macOS SGS builds.
 *
 * illumos <sys/ctype.h> provides both uppercase IS* macros (ISDIGIT,
 * ISSPACE, etc.) and __GNU_INLINE function versions that clang does not
 * support.  On macOS provide the macros directly and pull in <ctype.h>
 * for the standard lowercase functions.
 */
#pragma once
#ifdef __APPLE__
#include <ctype.h>

/* Uppercase IS* macros from illumos usr/src/uts/common/sys/ctype.h */
#ifndef ISDIGIT
#define	ISDIGIT(_c)	((_c) >= '0' && (_c) <= '9')
#endif
#ifndef ISXDIGIT
#define	ISXDIGIT(_c)	(ISDIGIT(_c) || \
			((_c) >= 'a' && (_c) <= 'f') || \
			((_c) >= 'A' && (_c) <= 'F'))
#endif
#ifndef ISLOWER
#define	ISLOWER(_c)	((_c) >= 'a' && (_c) <= 'z')
#endif
#ifndef ISUPPER
#define	ISUPPER(_c)	((_c) >= 'A' && (_c) <= 'Z')
#endif
#ifndef ISALPHA
#define	ISALPHA(_c)	(ISUPPER(_c) || ISLOWER(_c))
#endif
#ifndef ISALNUM
#define	ISALNUM(_c)	(ISALPHA(_c) || ISDIGIT(_c))
#endif
#ifndef ISPRINT
#define	ISPRINT(_c)	((_c) >= ' ' && (_c) <= '~')
#endif
#ifndef ISSPACE
#define	ISSPACE(_c)	((_c) == ' ' || (_c) == '\t' || \
			(_c) == '\r' || (_c) == '\n')
#endif

#else
#include_next <sys/ctype.h>
#endif
