/*
 * include_darwin/sys/types.h — Solaris sys/types.h for native macOS SGS builds.
 *
 * On macOS: provide Solaris type aliases via macos_compat.h, then chain to
 * the macOS SDK's sys/types.h via #include_next.  This works correctly
 * because cw.c converts all -I.../uts/... paths to -idirafter, so
 * #include_next will find the macOS SDK version before uts/common.
 *
 * On Solaris: pass through to the real sys/types.h.
 */
#ifdef __APPLE__
#include <macos_compat.h>
#include_next <sys/types.h>
#else
#include_next <sys/types.h>
#endif
