/*
 * include_darwin/sys/int_types.h — for native macOS SGS builds.
 * On macOS: set _INT*_TYPE flags and pull in <stdint.h> for int32_t etc.
 * On Solaris: pass through to the real sys/int_types.h.
 */
#ifdef __APPLE__
#include <macos_compat.h>
#include <stdint.h>
#else
#include_next <sys/int_types.h>
#endif
