#ifdef __APPLE__
#ifndef _DARWIN_SGS_SYS_SYSCALL_H
#define	_DARWIN_SGS_SYS_SYSCALL_H
/* Solaris syscall numbers needed by ELF corenote parsing */
#define	SYS_umount2	255
/* Add others as needed; these are only used as numeric bounds */
#define	SYS_MAX		1024
#endif
#else
#include_next <sys/syscall.h>
#endif
