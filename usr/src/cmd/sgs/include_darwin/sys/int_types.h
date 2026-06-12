/*
 * include_darwin/sys/int_types.h — for native macOS SGS builds.
 *
 * On macOS, pull in <stdint.h> directly.  Using #include_next is unsafe
 * because some SGS tools (e.g. libld) add -I uts/common to their include
 * path; #include_next would then find uts/common/sys/int_types.h (the
 * Solaris kernel header) which defines int8_t as 'char', conflicting with
 * the macOS SDK definition of 'signed char'.  With -idirafter for the
 * sysroot, <stdint.h> resolves to the macOS SDK stdint.h which provides
 * the correct POSIX-compliant definitions.
 *
 * On Solaris: pass through to the real sys/int_types.h.
 */
#ifdef __APPLE__
#include <stdint.h>
#else
#include_next <sys/int_types.h>
#endif
