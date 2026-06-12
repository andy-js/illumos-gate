/*
 * include_darwin/sys/stddef.h — for native macOS SGS builds.
 * On macOS: macOS has no sys/stddef.h; the types live in <stddef.h>.
 * On Solaris: pass through.
 */
#ifdef __APPLE__
#include <stddef.h>
#else
#include_next <sys/stddef.h>
#endif
