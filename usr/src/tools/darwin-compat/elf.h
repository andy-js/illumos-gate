/*
 * Darwin compatibility shim for <elf.h>.
 *
 * When brew's portable-libelf sys_elf.h sees __LIBELF_HEADER_ELF_H defined
 * it includes this file instead of its own elf_repl.h.  We redirect to the
 * illumos sys/elf.h (via -idirafter $(SRC)/uts/common in HDRDIRS_Darwin)
 * which correctly defines Elf64_Xword and friends as 64-bit types even in
 * -m32 builds — brew's elf_repl.h would define them as 'unsigned long'
 * which is only 32 bits in a -m32 build, breaking 64-bit ELF processing.
 *
 * We also include sys/link.h to provide Elf64_Dyn, Elf64_Verdef, etc.
 * which brew's gelf.h expects.
 */
#ifndef _ELF_H
#define	_ELF_H
#include <sys/elf.h>
#include <sys/link.h>
#endif	/* _ELF_H */
