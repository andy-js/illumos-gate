/*
 * Darwin compatibility shim for <libelf.h>.
 *
 * Native build tools (e.g. setdynflag) use the Solaris libelf API to
 * manipulate ELF files.  On macOS the portable-libelf Homebrew package
 * provides a compatible API.
 *
 * The include path for the libelf headers is injected by Makefile.tools
 * via Darwin_LIBELF_PREFIX (computed with `brew --prefix libelf`).
 * This shim just includes the headers and patches a few portability issues.
 *
 * Install via:  brew install libelf
 */
#ifndef _LIBELF_DARWIN_COMPAT_H
#define	_LIBELF_DARWIN_COMPAT_H
#ifdef __APPLE__

/*
 * Tell brew's sys_elf.h to use our darwin-compat/elf.h (which provides
 * illumos ELF types with correct 64-bit widths) instead of its elf_repl.h
 * (which defines ELF64 types as 'unsigned long', only 32 bits in -m32).
 * This must be set before any inclusion of libelf.h or sys_elf.h.
 */
#ifndef __LIBELF_HEADER_ELF_H
#define	__LIBELF_HEADER_ELF_H <elf.h>
#endif

#include_next <libelf.h>
#include_next <gelf.h>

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
