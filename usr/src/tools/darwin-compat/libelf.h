/*
 * Darwin compatibility shim for <libelf.h>.
 *
 * Native build tools (e.g. setdynflag) use the Solaris libelf API to
 * manipulate ELF files.  On macOS the portable-libelf Homebrew package
 * provides a compatible API; its headers live in a subdirectory so we
 * redirect there here.
 *
 * Install via:  brew install libelf
 */
#ifndef _LIBELF_DARWIN_COMPAT_H
#define	_LIBELF_DARWIN_COMPAT_H
#ifdef __APPLE__
#include </usr/local/opt/libelf/include/libelf/libelf.h>
#include </usr/local/opt/libelf/include/libelf/gelf.h>

/*
 * Solaris-specific type used by setdynflag.c and other ELF tools.
 * Not defined on macOS.
 */
#ifndef _ULONG_T
#define	_ULONG_T
typedef unsigned long	ulong_t;
#endif
#endif	/* __APPLE__ */
#endif	/* _LIBELF_DARWIN_COMPAT_H */
