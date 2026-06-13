/*
 * Darwin compatibility stub for <values.h>.
 *
 * Solaris <values.h> provides numeric limit macros (MAXINT, MAXSHORT, etc.)
 * and bit-count utilities.  On macOS these are absent; this stub maps them
 * to the equivalent C99 <limits.h> / <float.h> constants.
 */

#ifndef _DARWIN_COMPAT_VALUES_H
#define	_DARWIN_COMPAT_VALUES_H

#include <limits.h>
#include <float.h>

#define	BITSPERBYTE	8
#define	BITS(type)	(BITSPERBYTE * (int)sizeof (type))

#define	MAXSHORT	SHRT_MAX
#define	MINSHORT	SHRT_MIN
#define	MAXINT		INT_MAX
#define	MININT		INT_MIN
#define	MAXLONG		LONG_MAX
#define	MINLONG		LONG_MIN

#define	MAXFLOAT	FLT_MAX
#define	MINFLOAT	FLT_MIN
#define	MAXDOUBLE	DBL_MAX
#define	MINDOUBLE	DBL_MIN

#define	DMAXEXP		DBL_MAX_EXP
#define	DMINEXP		DBL_MIN_EXP
#define	FMAXEXP		FLT_MAX_EXP
#define	FMINEXP		FLT_MIN_EXP

/* sign-bit macros */
#define	HIBITS		((short)0x8000)
#define	HIBITL		(1L << (BITS(long) - 1))

#endif /* _DARWIN_COMPAT_VALUES_H */
