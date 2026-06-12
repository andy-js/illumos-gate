/*
 * Darwin compatibility stub for <malloc.h>.
 *
 * On macOS, <malloc.h> does not exist as a top-level header; malloc
 * declarations come from <stdlib.h>.  This stub redirects there so that
 * illumos-derived sources using #include <malloc.h> compile cleanly.
 */
#ifndef _DARWIN_COMPAT_MALLOC_H
#define	_DARWIN_COMPAT_MALLOC_H
#include <stdlib.h>
#endif	/* _DARWIN_COMPAT_MALLOC_H */
