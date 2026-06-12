#ifdef __APPLE__
#ifndef _DARWIN_SGS_SYS_PRIV_H
#define	_DARWIN_SGS_SYS_PRIV_H
#include <stdint.h>
typedef uint64_t priv_set_t;
#define	PRIV_ALL	(-1)	/* All privileges */
#define	PRIV_MULTIPLE	(-2)	/* More than one */
#define	PRIV_NONE	(-3)	/* No value */
#define	PRIV_ALLZONE	(-4)	/* All privileges in zone */
#define	PRIV_GLOBAL	(-5)	/* Must be in global zone */
#endif
#else
#include_next <sys/priv.h>
#endif
