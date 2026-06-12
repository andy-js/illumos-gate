#ifdef __APPLE__
#ifndef _DARWIN_SGS_SYS_FAULT_H
#define	_DARWIN_SGS_SYS_FAULT_H
/* Solaris hardware fault constants (used by ELF corenote parsing) */
#define	FLTILL	 1	/* Illegal instruction */
#define	FLTPRIV	 2	/* Privileged instruction */
#define	FLTBPT	 3	/* Breakpoint */
#define	FLTTRACE 4	/* Trace trap */
#define	FLTACCESS 5	/* Memory access fault */
#define	FLTBOUNDS 6	/* Memory bounds violation */
#define	FLTIOVF	 7	/* Integer overflow */
#define	FLTEXIT	 8	/* Process exit fault */
#define	FLTPAGE	 9	/* Recoverable page fault */
#define	FLTWATCH 10	/* Watchpoint trap */
#define	FLTCPCOVF 11	/* CPU performance counter overflow */
#define	MAXFAULT 11
typedef int fltset_t;
#endif
#else
#include_next <sys/fault.h>
#endif
