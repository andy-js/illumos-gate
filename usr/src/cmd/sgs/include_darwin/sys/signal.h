#ifdef __APPLE__
#ifndef _DARWIN_SGS_SYS_SIGNAL_H
#define	_DARWIN_SGS_SYS_SIGNAL_H
#include_next <sys/signal.h>
/* Solaris signal numbers that differ or are absent on macOS */
#ifndef SIGCLD
#define	SIGCLD		18	/* child status change (Solaris SIGCHLD alias) */
#endif
#ifndef SIGPOLL
#define	SIGPOLL		22	/* pollable event */
#endif
#ifndef MAXSIG
#define	MAXSIG		48
#endif
#endif
#else
#include_next <sys/signal.h>
#endif
