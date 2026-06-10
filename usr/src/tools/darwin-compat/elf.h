/*
 * Darwin compatibility shim for <elf.h>.
 *
 * On Solaris, <elf.h> provides ELF types and libelf entry points.
 * On macOS, the Homebrew portable-libelf package provides a compatible
 * <libelf.h>.  Since Solaris tools typically include <libelf.h> from the
 * same package, redirecting <elf.h> to <libelf.h> is sufficient for the
 * native build tools that use elf_errmsg/elf_errno.
 *
 * Install via:  brew install libelf
 */
#ifndef _ELF_H
#define _ELF_H
#include </usr/local/opt/libelf/include/libelf/libelf.h>
#endif	/* _ELF_H */
