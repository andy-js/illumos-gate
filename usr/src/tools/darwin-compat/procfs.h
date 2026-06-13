/*
 * Darwin compatibility shim for Solaris <procfs.h>.
 */
#ifndef _DARWIN_COMPAT_PROCFS_H
#define	_DARWIN_COMPAT_PROCFS_H

typedef struct psinfo {
	char pr_pad[256];
} psinfo_t;

#endif /* _DARWIN_COMPAT_PROCFS_H */
