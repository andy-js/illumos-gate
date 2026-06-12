/*
 * include_darwin/sys/types.h — Solaris sys/types.h for native macOS SGS builds.
 *
 * On macOS: provide Solaris type aliases via macos_compat.h, then chain to
 * the macOS SDK's sys/types.h via #include_next.  With -idirafter for the
 * sysroot, #include_next finds the macOS SDK version first.
 *
 * On Solaris: pass through to the real sys/types.h.
 */
#ifdef __APPLE__
#include <macos_compat.h>
#include_next <sys/types.h>
#else
#include_next <sys/types.h>
#endif
