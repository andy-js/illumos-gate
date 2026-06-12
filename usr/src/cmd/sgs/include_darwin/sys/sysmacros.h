/*
 * include_darwin/sys/sysmacros.h — Solaris sys/sysmacros.h for macOS SGS builds.
 * On macOS: provide howmany(), roundup(), and Solaris device macros.
 * On Solaris: pass through to the real sys/sysmacros.h.
 */
#ifdef __APPLE__

#ifndef _DARWIN_SGS_SYS_SYSMACROS_H
#define	_DARWIN_SGS_SYS_SYSMACROS_H

#include <macos_compat.h>

#ifndef howmany
#define	howmany(x, y)	(((x)+((y)-1))/(y))
#endif
#ifndef roundup
#define	roundup(x, y)	((((x)+((y)-1))/(y))*(y))
#endif

#define	O_BITSMAJOR	7
#define	O_BITSMINOR	8
#define	O_MAXMAJ	0x7f
#define	O_MAXMIN	0xff

#define	L_BITSMAJOR32	14
#define	L_BITSMINOR32	18
#define	L_MAXMAJ32	0x3fff
#define	L_MAXMIN32	0x3ffff

#define	L_BITSMAJOR	32
#define	L_BITSMINOR	32
#define	L_MAXMAJ	0xfffffffful
#define	L_MAXMIN	0xfffffffful

#ifndef _MAJOR_T
#define	_MAJOR_T
typedef	uint_t	major_t;
#endif
#ifndef _MINOR_T
#define	_MINOR_T
typedef	uint_t	minor_t;
#endif

#undef major
#define	major(x)	(major_t)((((unsigned)(x)) >> O_BITSMINOR) & O_MAXMAJ)
#undef minor
#define	minor(x)	(minor_t)((x) & O_MAXMIN)
#undef makedev
#define	makedev(x, y)	(dev_t)(((x) << O_BITSMINOR) | ((y) & O_MAXMIN))
#define	getmajor(x)	(major_t)((((dev_t)(x)) >> L_BITSMINOR) & L_MAXMAJ)
#define	getminor(x)	(minor_t)((dev_t)(x) & L_MAXMIN)

#endif	/* _DARWIN_SGS_SYS_SYSMACROS_H */

#else	/* !__APPLE__ */
#include_next <sys/sysmacros.h>
#endif
