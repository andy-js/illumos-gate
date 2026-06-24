/*
 * Darwin compatibility stub for <limits.h>.
 *
 * macOS <limits.h> defines COLL_WEIGHTS_MAX as 2 (the POSIX minimum).
 * illumos defines it as 10, matching the value in usr/src/head/limits.h
 * and the COLLATE_WEIGHTS_MAX constant used in libc's collation code.
 * The native illumos localedef uses COLL_WEIGHTS_MAX to size its internal
 * tables; compiling it with the macOS value of 2 produces a binary that
 * rejects locale definitions with more than 2 collation directives.
 *
 * Include the system limits.h first, then override COLL_WEIGHTS_MAX.
 */

#include_next <limits.h>

#undef	COLL_WEIGHTS_MAX
#define	COLL_WEIGHTS_MAX	10
