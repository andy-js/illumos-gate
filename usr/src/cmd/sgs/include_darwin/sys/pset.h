#ifdef __APPLE__
#ifndef _DARWIN_SGS_SYS_PSET_H
#define	_DARWIN_SGS_SYS_PSET_H
typedef int psetid_t;
#define	PS_NONE		(-1)
#define	PS_QUERY	(-2)
#define	PS_MYID		(-3)
#define	PS_SOFT		(-4)
#define	PS_HARD		(-5)
#define	PS_QUERY_TYPE	(-6)
#endif
#else
#include_next <sys/pset.h>
#endif
