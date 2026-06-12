/*
 * include_darwin/sys/procfs.h — self-contained Solaris procfs ABI types for
 * macOS native SGS tool builds.
 *
 * All Solaris-specific types (sigset_t, siginfo_t, gregset_t, fpregset_t) are
 * defined here as opaque fixed-size arrays using only <stdint.h> primitives.
 * We do NOT redefine macOS system types.
 */
#ifdef __APPLE__
#ifndef _DARWIN_SGS_SYS_PROCFS_H
#define	_DARWIN_SGS_SYS_PROCFS_H

#include <stdint.h>
#include <sys/types.h>	/* pid_t, uid_t, gid_t */
#include <time.h>	/* struct timespec */

#ifndef	_TIMESTRUC_T
#define	_TIMESTRUC_T
typedef struct timespec	timestruc_t;
#endif

/* upad128_t */
#ifndef _UPAD128_T
#define	_UPAD128_T
typedef struct { uint64_t __p[2]; } upad128_t;
#endif

/* ======================================================================
 * Opaque fixed-size Solaris signal types — correct ABI size, no macOS clash
 * ====================================================================== */

/* Solaris sigset_t = 4 × uint32 (128 bits) */
typedef struct { uint32_t __sigbits[4]; } sol_sigset_t;

/* Solaris siginfo_t = 256 bytes (LP64) */
typedef struct { uint8_t __data[256]; } sol_siginfo_t;
typedef struct { uint8_t __data[128]; } sol_siginfo32_t;

/* ======================================================================
 * x86/amd64 register types (Solaris ABI, opaque fixed-size)
 * ====================================================================== */

#define	_NGREG		28
#define	_NGREG32	19

typedef long		sol_greg_t;
typedef sol_greg_t	prgregset_t[_NGREG];

typedef int32_t		sol_greg32_t;
typedef sol_greg32_t	prgregset32_t[_NGREG32];

/* fpregset_t: LP64 layout = { union { fpchip_state; uint32[130]; } } */
typedef struct {
	union {
		struct {
			uint16_t cw, sw;
			uint8_t  fctw, rsvd;
			uint16_t fop;
			uint64_t rip, rdp;
			uint32_t mxcsr, mxcsr_mask;
			upad128_t st[8];
			upad128_t xmm[16];
			upad128_t ign[6];
			uint32_t status, xstatus;
		} fpchip_state;
		uint32_t f_fpregs[130];
	} fp_reg_set;
} prfpregset_t;

typedef struct {
	union {
		struct {
			uint32_t state[27], status, mxcsr, xstatus;
			uint32_t pad[2], xmm[8][4];
		} fpchip_state;
		uint32_t f_fpregs[95];
	} fp_reg_set;
} prfpregset32_t;

typedef unsigned char	instr_t;
typedef unsigned char	instr32_t;
typedef sol_greg_t	prgreg_t;
typedef sol_greg32_t	prgreg32_t;
#define	NPRGREG		_NGREG
#define	NPRGREG32	_NGREG32

/* PR_MODEL constants */
#define	PR_MODEL_UNKNOWN	0
#define	PR_MODEL_ILP32		1
#define	PR_MODEL_LP64		2
#define	PR_MODEL_NATIVE		PR_MODEL_LP64

/* pr_why values */
#define	PR_REQUESTED	1
#define	PR_SIGNALLED	2
#define	PR_SYSENTRY	3
#define	PR_SYSEXIT	4
#define	PR_JOBCONTROL	5
#define	PR_FAULTED	6
#define	PR_SUSPENDED	7
#define	PR_CHECKPOINT	8

/* PR_SET / PR_UNSET flags */
#define	PR_FORK		0x00000001
#define	PR_RLC		0x00000002
#define	PR_KLC		0x00000004
#define	PR_ASYNC	0x00000008
#define	PR_MSACCT	0x00000010
#define	PR_BPTADJ	0x00000020
#define	PR_PTRACE	0x00000040
#define	PR_MSFORK	0x00000080

/* lwpstatus_t / pstatus_t pr_flags bits */
#define	PR_STOPPED	0x00000001	/* lwp is stopped */
#define	PR_ISTOP	0x00000002	/* lwp stopped on event of interest */
#define	PR_DSTOP	0x00000004	/* lwp has a stop directive in effect */
#define	PR_STEP		0x00000008	/* lwp has single-step directive */
#define	PR_ASLEEP	0x00000010	/* lwp is sleeping in a syscall */
#define	PR_PCINVAL	0x00000020	/* contents of pr_instr undefined */
#define	PR_ASLWP	0x00000040	/* obsolete; never set */
#define	PR_AGENT	0x00000080	/* this is the /proc agent lwp */
#define	PR_DETACH	0x00000100	/* detached lwp */
#define	PR_DAEMON	0x00000200	/* daemon lwp */
#define	PR_IDLE		0x00000400	/* cpu's idle thread */
#define	PR_ISSYS	0x00001000	/* system process */
#define	PR_VFORKP	0x00002000	/* parent of a vfork()d child */
#define	PR_ORPHAN	0x00004000	/* process group is orphaned */
#define	PR_NOSIGCHLD	0x00008000	/* won't generate SIGCHLD on exit */
#define	PR_WAITPID	0x00010000	/* only waitid(P_PID,pid) can reap */

/* ioctl codes */
#define	PCNULL		0L
#define	PCSTOP		1L
#define	PCDSTOP		2L
#define	PCWSTOP		3L
#define	PCTWSTOP	4L
#define	PCRUN		5L
#define	PCSSIG		8L
#define	PCKILL		9L
#define	PCSHOLD		11L
#define	PCSTRACE	12L
#define	PCSFAULT	13L
#define	PCSENTRY	14L
#define	PCSEXIT		15L
#define	PCSET		16L
#define	PCUNSET		17L
#define	PCSREG		18L
#define	PCSFPREG	19L

/* ======================================================================
 * lwpstatus_t — LP64 ABI layout
 * ====================================================================== */
typedef struct lwpstatus {
	int		pr_flags;
	short		pr_why;
	short		pr_what;
	short		pr_cursig;
	short		pr_pad1;
	sol_siginfo_t	pr_info;
	sol_sigset_t	pr_lwppend;
	sol_sigset_t	pr_lwphold;
	uint8_t		pr_action[32];	/* sigaction: sa_flags + sa_handler + sa_mask */
	uint64_t	pr_altstack[3];	/* stack_t = base+size+flags = 24 bytes */
	uint64_t	pr_oldcontext;
	short		pr_syscall;
	short		pr_nsysarg;
	int		pr_errno;
	long		pr_sysarg[8];
	long		pr_rval1;
	long		pr_rval2;
	char		pr_clname[8];
	timestruc_t	pr_tstamp;
	timestruc_t	pr_utime;
	timestruc_t	pr_stime;
	int		pr_filler[4];
	int		pr_errpriv;
	uintptr_t	pr_ustack;
	ulong_t		pr_instr;
	prgregset_t	pr_reg;
	prfpregset_t	pr_fpreg;
} lwpstatus_t;

/* ======================================================================
 * pstatus_t — LP64 ABI layout
 * ====================================================================== */
typedef struct pstatus {
	int		pr_flags;
	int		pr_nlwp;
	pid_t		pr_pid;
	pid_t		pr_ppid;
	pid_t		pr_pgid;
	pid_t		pr_sid;
	uint64_t	pr_aslwpid;
	uint64_t	pr_agentid;
	sol_sigset_t	pr_sigpend;
	uintptr_t	pr_brkbase;
	size_t		pr_brksize;
	uintptr_t	pr_stkbase;
	size_t		pr_stksize;
	timestruc_t	pr_utime;
	timestruc_t	pr_stime;
	timestruc_t	pr_cutime;
	timestruc_t	pr_cstime;
	sol_sigset_t	pr_sigtrace;
	uint32_t	pr_flttrace[4];
	uint32_t	pr_sysentry[16];
	uint32_t	pr_sysexit[16];
	char		pr_dmodel;
	char		pr_pad[3];
	int		pr_taskid;
	int		pr_projid;
	int		pr_nzomb;
	uint64_t	pr_zoneid;
	uint64_t	pr_filler[8];
	lwpstatus_t	pr_lwp;
} pstatus_t;

/* ======================================================================
 * lwpsinfo_t
 * ====================================================================== */
typedef struct lwpsinfo {
	int		pr_flag;
	int		pr_lwpid;
	uintptr_t	pr_addr;
	uintptr_t	pr_wchan;
	char		pr_stype;
	char		pr_state;
	char		pr_sname;
	char		pr_nice;
	short		pr_syscall;
	char		pr_oldpri;
	char		pr_cpu;
	int		pr_pri;
	uint16_t	pr_pctcpu;
	uint16_t	pr_pad;
	timestruc_t	pr_start;
	timestruc_t	pr_time;
	char		pr_clname[8];
	char		pr_name[16];
	int		pr_onpro;
	int		pr_bindpro;
	int		pr_bindpset;
	int		pr_lgrp;
	int64_t		pr_last_onproc;
} lwpsinfo_t;

/* ======================================================================
 * psinfo_t
 * ====================================================================== */
typedef struct psinfo {
	int		pr_flag;
	int		pr_nlwp;
	pid_t		pr_pid;
	pid_t		pr_ppid;
	pid_t		pr_pgid;
	pid_t		pr_sid;
	uid_t		pr_uid;
	uid_t		pr_euid;
	gid_t		pr_gid;
	gid_t		pr_egid;
	uintptr_t	pr_addr;
	size_t		pr_size;
	size_t		pr_rssize;
	size_t		pr_pad1;
	dev_t		pr_ttydev;
	uint16_t	pr_pctcpu;
	uint16_t	pr_pctmem;
	timestruc_t	pr_start;
	timestruc_t	pr_time;
	timestruc_t	pr_ctime;
	char		pr_fname[16];
	char		pr_psargs[80];
	int		pr_wstat;
	int		pr_argc;
	uintptr_t	pr_argv;
	uintptr_t	pr_envp;
	char		pr_dmodel;
	char		pr_pad2[3];
	int		pr_taskid;
	int		pr_projid;
	int		pr_nzomb;
	int		pr_poolid;
	int		pr_zoneid;
	int		pr_contract;
	int		pr_filler[1];
	lwpsinfo_t	pr_lwp;
} psinfo_t;

/* prlwpname_t */
typedef struct prlwpname {
	uint64_t	pr_lwpid;
	char		pr_lwpname[16];
} prlwpname_t;

/* prupanic_t */
typedef struct prupanic {
	uint32_t	pru_version;
	uint32_t	pru_flags;
#define	PRUPANIC_FLAG_MSG_VALID	0x01
#define	PRUPANIC_FLAG_MSG_TRUNC	0x02
	uint8_t		pru_data[1024];
} prupanic_t;

/* ======================================================================
 * 32-bit variants
 * ====================================================================== */
typedef struct lwpstatus32 {
	int		pr_flags;
	short		pr_why;
	short		pr_what;
	short		pr_cursig;
	short		pr_pad1;
	sol_siginfo32_t	pr_info;
	sol_sigset_t	pr_lwppend;
	sol_sigset_t	pr_lwphold;
	uint8_t		pr_action[28];
	uint32_t	pr_altstack[3];
	uint32_t	pr_oldcontext;
	short		pr_syscall;
	short		pr_nsysarg;
	int		pr_errno;
	int		pr_sysarg[8];
	int		pr_rval1;
	int		pr_rval2;
	char		pr_clname[8];
	uint32_t	pr_tstamp[2];
	uint32_t	pr_utime[2];
	uint32_t	pr_stime[2];
	int		pr_filler[4];
	int		pr_errpriv;
	uint32_t	pr_ustack;
	uint32_t	pr_instr;
	prgregset32_t	pr_reg;
	prfpregset32_t	pr_fpreg;
} lwpstatus32_t;

typedef struct pstatus32 {
	int		pr_flags;
	int		pr_nlwp;
	int32_t		pr_pid;
	int32_t		pr_ppid;
	int32_t		pr_pgid;
	int32_t		pr_sid;
	int32_t		pr_aslwpid;
	int32_t		pr_agentid;
	sol_sigset_t	pr_sigpend;
	uint32_t	pr_brkbase;
	uint32_t	pr_brksize;
	uint32_t	pr_stkbase;
	uint32_t	pr_stksize;
	uint32_t	pr_utime[2];
	uint32_t	pr_stime[2];
	uint32_t	pr_cutime[2];
	uint32_t	pr_cstime[2];
	sol_sigset_t	pr_sigtrace;
	uint32_t	pr_flttrace[4];
	uint32_t	pr_sysentry[16];
	uint32_t	pr_sysexit[16];
	char		pr_dmodel;
	char		pr_pad[3];
	int32_t		pr_taskid;
	int32_t		pr_projid;
	int		pr_nzomb;
	int32_t		pr_zoneid;
	uint32_t	pr_filler[8];
	lwpstatus32_t	pr_lwp;
} pstatus32_t;

typedef struct lwpsinfo32 {
	int		pr_flag;
	int		pr_lwpid;
	uint32_t	pr_addr;
	uint32_t	pr_wchan;
	char		pr_stype;
	char		pr_state;
	char		pr_sname;
	char		pr_nice;
	short		pr_syscall;
	char		pr_oldpri;
	char		pr_cpu;
	int		pr_pri;
	uint16_t	pr_pctcpu;
	uint16_t	pr_pad;
	uint32_t	pr_start[2];
	uint32_t	pr_time[2];
	char		pr_clname[8];
	char		pr_name[16];
	int		pr_onpro;
	int		pr_bindpro;
	int		pr_bindpset;
	int		pr_lgrp;
	int64_t		pr_last_onproc;
} lwpsinfo32_t;

typedef struct psinfo32 {
	int		pr_flag;
	int		pr_nlwp;
	int32_t		pr_pid;
	int32_t		pr_ppid;
	int32_t		pr_pgid;
	int32_t		pr_sid;
	uint32_t	pr_uid;
	uint32_t	pr_euid;
	uint32_t	pr_gid;
	uint32_t	pr_egid;
	uint32_t	pr_addr;
	uint32_t	pr_size;
	uint32_t	pr_rssize;
	uint32_t	pr_pad1;
	uint32_t	pr_ttydev;
	uint16_t	pr_pctcpu;
	uint16_t	pr_pctmem;
	uint32_t	pr_start[2];
	uint32_t	pr_time[2];
	uint32_t	pr_ctime[2];
	char		pr_fname[16];
	char		pr_psargs[80];
	int		pr_wstat;
	int		pr_argc;
	uint32_t	pr_argv;
	uint32_t	pr_envp;
	char		pr_dmodel;
	char		pr_pad2[3];
	int32_t		pr_taskid;
	int32_t		pr_projid;
	int		pr_nzomb;
	int32_t		pr_poolid;
	int32_t		pr_zoneid;
	int32_t		pr_contract;
	int		pr_filler[1];
	lwpsinfo32_t	pr_lwp;
} psinfo32_t;

/* prpsinfo_t (old format, for old_procfs consumers) */
typedef struct prpsinfo {
	char		pr_state;
	char		pr_sname;
	char		pr_zomb;
	char		pr_nice;
	uint32_t	pr_flag;
	uid_t		pr_uid;
	gid_t		pr_gid;
	pid_t		pr_pid;
	pid_t		pr_ppid;
	pid_t		pr_pgrp;
	pid_t		pr_sid;
	uintptr_t	pr_addr;
	size_t		pr_size;
	size_t		pr_rssize;
	char		pr_clname[8];
	timestruc_t	pr_start;
	timestruc_t	pr_time;
	timestruc_t	pr_ctime;
	short		pr_syscall;
	char		pr_fname[16];
	char		pr_psargs[80];
	int		pr_argc;
	uintptr_t	pr_argv;
	uintptr_t	pr_envp;
	int		pr_wstat;
	uint16_t	pr_pctcpu;
	uint16_t	pr_pctmem;
	int		pr_filler[4];
	lwpsinfo_t	pr_lwp;
} prpsinfo_t;

/* Bit-manipulation macros for sol_sigset_t */
#define	prfillset(sp)	\
	{ int _i = 4; while (_i-- > 0) (sp)->__sigbits[_i] = 0xFFFFFFFFU; }
#define	premptyset(sp)	\
	{ int _i = 4; while (_i-- > 0) (sp)->__sigbits[_i] = 0; }
#define	praddset(sp, flag) \
	((sp)->__sigbits[((unsigned)((flag)-1) >> 5)] |= \
	    (1U << (((unsigned)((flag)-1)) & 0x1f)))
#define	prdelset(sp, flag) \
	((sp)->__sigbits[((unsigned)((flag)-1) >> 5)] &= \
	    ~(1U << (((unsigned)((flag)-1)) & 0x1f)))
#define	prismember(sp, flag) \
	(((sp)->__sigbits[((unsigned)((flag)-1) >> 5)] >> \
	    (((unsigned)((flag)-1)) & 0x1f)) & 1)

#endif	/* _DARWIN_SGS_SYS_PROCFS_H */
#else
#include_next <sys/procfs.h>
#endif
