/*
 * include_darwin/sys/corectl.h — for macOS native SGS builds.
 */
#ifdef __APPLE__
#ifndef _DARWIN_SGS_SYS_CORECTL_H
#define	_DARWIN_SGS_SYS_CORECTL_H
#include <macos_compat.h>
typedef u_longlong_t	core_content_t;
#define	CC_CONTENT_STACK	0x0001ULL
#define	CC_CONTENT_HEAP		0x0002ULL
#define	CC_CONTENT_SHFILE	0x0004ULL
#define	CC_CONTENT_SHANON	0x0008ULL
#define	CC_CONTENT_TEXT		0x0010ULL
#define	CC_CONTENT_DATA		0x0020ULL
#define	CC_CONTENT_RODATA	0x0040ULL
#define	CC_CONTENT_ANON		0x0080ULL
#define	CC_CONTENT_SHM		0x0100ULL
#define	CC_CONTENT_ISM		0x0200ULL
#define	CC_CONTENT_DISM		0x0400ULL
#define	CC_CONTENT_CTF		0x0800ULL
#define	CC_CONTENT_SYMTAB	0x1000ULL
#define	CC_CONTENT_DEFAULT	(CC_CONTENT_STACK | CC_CONTENT_HEAP | \
				CC_CONTENT_SHFILE | CC_CONTENT_TEXT | \
				CC_CONTENT_DATA | CC_CONTENT_RODATA | \
				CC_CONTENT_ANON | CC_CONTENT_SHM)
#define	CC_CONTENT_ALL		0x1fffULL
#define	CC_CONTENT_INVALID	(-1ULL)
#endif
#else
#include_next <sys/corectl.h>
#endif
