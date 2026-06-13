/*
 * Darwin compatibility stub for <stdlib.h>.
 *
 * macOS's <stdlib.h> does not declare reallocarray(3) or recallocarray(3)
 * even though reallocarray(3) is available in libSystem.  This stub pulls
 * in the system <stdlib.h> via #include_next and then adds the missing
 * declarations so that illumos-derived code that calls these functions
 * compiles cleanly.
 */

#ifndef _DARWIN_COMPAT_STDLIB_H
#define	_DARWIN_COMPAT_STDLIB_H

#include_next <stdlib.h>

#ifdef __APPLE__

#include <stddef.h>
/* wcslen() and other wide-string functions live in <wchar.h> on macOS
 * but illumos code often only includes <stdlib.h> (which provides wchar_t).
 */
#include <wchar.h>

#ifndef _REALLOCARRAY_DECLARED
#define	_REALLOCARRAY_DECLARED
void	*reallocarray(void *, size_t, size_t);
#endif

#ifndef _RECALLOCARRAY_DECLARED
#define	_RECALLOCARRAY_DECLARED
void	*recallocarray(void *, size_t, size_t, size_t);
#endif

#endif /* __APPLE__ */

#endif /* _DARWIN_COMPAT_STDLIB_H */
