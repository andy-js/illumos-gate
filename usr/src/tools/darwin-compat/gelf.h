/*
 * Darwin compatibility shim for <gelf.h>.
 *
 * Redirects to the Homebrew portable-libelf GElf header.
 * See libelf.h for details.
 */
#ifndef _GELF_DARWIN_COMPAT_H
#define	_GELF_DARWIN_COMPAT_H
#ifdef __APPLE__
#include </usr/local/opt/libelf/include/libelf/gelf.h>
#endif	/* __APPLE__ */
#endif	/* _GELF_DARWIN_COMPAT_H */
