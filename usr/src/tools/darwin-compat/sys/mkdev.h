/*
 * Darwin compatibility stub for <sys/mkdev.h>.
 *
 * On illumos, sys/mkdev.h declares makedev/major/minor as functions backed
 * by __makedev/__major/__minor (kernel helpers).  On macOS those helpers do
 * not exist; the macOS sys/types.h provides major/minor as inline macros.
 * This stub provides the Solaris type aliases and keeps the macOS macro
 * definitions, blocking the illumos version via _SYS_MKDEV_H.
 */

#ifndef _DARWIN_COMPAT_SYS_MKDEV_H
#define	_DARWIN_COMPAT_SYS_MKDEV_H

#define	_SYS_MKDEV_H

#include <sys/types.h>

/* Solaris device number field widths (32-bit / 64-bit). */
#define	ONBITSMAJOR	7
#define	ONBITSMINOR	8
#define	OMAXMAJ		0x7f
#define	OMAXMIN		0xff

#define	NBITSMAJOR32	14
#define	NBITSMINOR32	18
#define	MAXMAJ32	0x3ffful
#define	MAXMIN32	0x3fffful

#define	NBITSMAJOR64	32
#define	NBITSMINOR64	32
#define	MAXMAJ64	0xfffffffful
#define	MAXMIN64	0xfffffffful

#define	NBITSMAJOR	NBITSMAJOR64
#define	NBITSMINOR	NBITSMINOR64
#define	MAXMAJ		MAXMAJ64
#define	MAXMIN		MAXMIN64

/*
 * Keep macOS's own major()/minor()/makedev() definitions by including
 * the system types header which provides them as macros via sys/types.h.
 * major_t/minor_t are defined in darwin-compat/sys/types.h.
 */

#endif /* _DARWIN_COMPAT_SYS_MKDEV_H */
