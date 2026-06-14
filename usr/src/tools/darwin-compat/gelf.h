/*
 * Darwin compatibility shim for <gelf.h>.
 *
 * The include path for the libelf/GElf headers is injected by Makefile.tools.
 * See darwin-compat/libelf.h for details.
 */
#ifndef _GELF_DARWIN_COMPAT_H
#define	_GELF_DARWIN_COMPAT_H
#ifdef __APPLE__
#include_next <gelf.h>
#endif	/* __APPLE__ */
#endif	/* _GELF_DARWIN_COMPAT_H */
