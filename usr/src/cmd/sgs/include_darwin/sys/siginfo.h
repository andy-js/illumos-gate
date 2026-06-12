#ifdef __APPLE__
#ifndef _DARWIN_SGS_SYS_SIGINFO_H
#define	_DARWIN_SGS_SYS_SIGINFO_H
#include <signal.h>	/* macOS siginfo_t and SI_* basics */
/* Solaris-specific si_code values not present on macOS */
#ifndef SI_NOINFO
#define	SI_NOINFO	32767	/* no signal information */
#endif
#ifndef SI_DTRACE
#define	SI_DTRACE	2050	/* DTrace action */
#endif
#ifndef SI_RCTL
#define	SI_RCTL		2049	/* rctl action */
#endif
#endif
#else
#include_next <sys/siginfo.h>
#endif
