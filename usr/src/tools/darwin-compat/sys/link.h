/*
 * Darwin compatibility stub for <sys/link.h>.
 *
 * On Solaris, sys/link.h provides ELF dynamic linker types and DT_FLAGS_1
 * values.  On macOS (Mach-O), there is no sys/link.h.
 *
 * setdynflag.c already provides #ifndef fallbacks for the specific
 * DF_1_* flags it needs, so an empty stub is sufficient here.
 */
#ifndef _SYS_LINK_H
#define	_SYS_LINK_H
#endif	/* _SYS_LINK_H */
