/*
 * include_darwin/malloc.h — Solaris malloc.h for native macOS SGS builds.
 * On macOS: use <stdlib.h> (macOS has no separate malloc.h).
 * On Solaris: pass through to the real /usr/include/malloc.h.
 */
#ifdef __APPLE__
#include <stdlib.h>
#else
#include_next <malloc.h>
#endif
