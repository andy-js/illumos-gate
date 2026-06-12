/*
 * include_darwin/sys/mman.h — Solaris sys/mman.h for native macOS SGS builds.
 * On macOS: include macOS mman.h and add mmapobj_result_t.
 * On Solaris: pass through to the real sys/mman.h.
 */
#ifdef __APPLE__

#ifndef _DARWIN_SGS_SYS_MMAN_H
#define	_DARWIN_SGS_SYS_MMAN_H

#include_next <sys/mman.h>
#include <macos_compat.h>

#ifndef _MMAPOBJ_RESULT_T
#define	_MMAPOBJ_RESULT_T
typedef struct mmapobj_result {
	caddr_t		mr_addr;
	size_t		mr_msize;
	size_t		mr_fsize;
	size_t		mr_offset;
	uint_t		mr_prot;
	uint_t		mr_flags;
} mmapobj_result_t;
#endif

#define	MR_PADDING	0x1
#define	MR_HDR_ELF	0x2
#define	MR_TYPE_MASK	0x0000ffff
#define	MR_GET_TYPE(val)	((val) & MR_TYPE_MASK)

#endif	/* _DARWIN_SGS_SYS_MMAN_H */

#else	/* !__APPLE__ */
#include_next <sys/mman.h>
#endif
