/*
 * Darwin compatibility shims for mandoc.
 *
 * macOS does not expose reallocarray(3) or recallocarray(3) in its SDK
 * headers, even though reallocarray(3) is available in libSystem.  Provide
 * both here so that mandoc_aux.c compiles without modification.
 */

#ifdef __APPLE__

#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

void *
reallocarray(void *ptr, size_t nmemb, size_t size)
{
	if (nmemb != 0 && size > SIZE_MAX / nmemb) {
		errno = ENOMEM;
		return (NULL);
	}
	return (realloc(ptr, nmemb * size));
}

void *
recallocarray(void *ptr, size_t oldnmemb, size_t nmemb, size_t size)
{
	size_t oldsize, newsize;
	void *newptr;

	if (nmemb != 0 && size > SIZE_MAX / nmemb) {
		errno = ENOMEM;
		return (NULL);
	}
	newsize = nmemb * size;
	oldsize = oldnmemb * size;

	newptr = realloc(ptr, newsize);
	if (newptr == NULL)
		return (NULL);

	if (newsize > oldsize)
		memset((char *)newptr + oldsize, 0, newsize - oldsize);

	return (newptr);
}

#endif /* __APPLE__ */
