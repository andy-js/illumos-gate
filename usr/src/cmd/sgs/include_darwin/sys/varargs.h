/*
 * include_darwin/sys/varargs.h — for native macOS SGS builds.
 * On macOS: macOS has no sys/varargs.h; map to <stdarg.h>.
 * On Solaris: pass through to the real sys/varargs.h.
 */
#ifdef __APPLE__
#include <stdarg.h>
#else
#include_next <sys/varargs.h>
#endif
