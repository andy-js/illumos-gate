/*
 * Darwin compatibility stub for <sys/isa_defs.h>.
 *
 * Solaris's isa_defs.h defines byte-order and ABI macros.  On macOS we
 * provide the subset needed by the illumos host tools (geniconvtbl etc.).
 */

#ifndef _SYS_ISA_DEFS_H
#define	_SYS_ISA_DEFS_H

#include <machine/endian.h>

#if BYTE_ORDER == LITTLE_ENDIAN
#define	_LITTLE_ENDIAN
#else
#define	_BIG_ENDIAN
#endif

/* macOS build host is always 64-bit */
#ifndef _LP64
#if defined(__LP64__) || defined(__x86_64__) || defined(__arm64__)
#define	_LP64
#endif
#endif

#endif	/* _SYS_ISA_DEFS_H */
