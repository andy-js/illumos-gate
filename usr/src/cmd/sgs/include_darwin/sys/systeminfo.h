/*
 * include_darwin/sys/systeminfo.h — for native macOS SGS builds.
 * On macOS: sysinfo() and SI_* constants come from macos_compat.h.
 * On Solaris: pass through to the real sys/systeminfo.h.
 */
#ifdef __APPLE__
#include <macos_compat.h>
#else
#include_next <sys/systeminfo.h>
#endif
