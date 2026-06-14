/*
 * Darwin compatibility stub for smatch: <sys/procfs.h>.
 *
 * smatch_mem_tracker.c uses sys/procfs.h under #ifdef __sun to read memory
 * usage via /proc/self/psinfo.  On macOS neither the header nor /proc exist,
 * so provide just enough of the struct to allow the code to compile; the
 * pread() call will fail and get_mem_kb() will return 0.
 */

#ifndef _SMATCH_COMPAT_PROCFS_H
#define	_SMATCH_COMPAT_PROCFS_H

#include <sys/types.h>

typedef struct prpsinfo {
	unsigned long	pr_rssize;	/* resident set size (KB) */
} prpsinfo_t;

#endif /* _SMATCH_COMPAT_PROCFS_H */
