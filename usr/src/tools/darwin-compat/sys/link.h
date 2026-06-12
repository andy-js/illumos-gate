/*
 * Darwin compatibility shim for <sys/link.h>.
 *
 * On macOS there is no <sys/link.h>.  We forward to the illumos version
 * (found via -idirafter $(SRC)/uts/common) so that ELF dynamic linker
 * types such as Elf64_Dyn, Elf64_Verdef, etc. are available.
 *
 * _LONGLONG_TYPE must be defined before sys/link.h is processed so that
 * the #if defined(_LP64) || defined(_LONGLONG_TYPE) guard lets Elf64_Dyn
 * through in -m32 builds.
 */
#ifndef _LONGLONG_TYPE
#define	_LONGLONG_TYPE
#endif
#include_next <sys/link.h>
