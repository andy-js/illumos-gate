/*
 * include_darwin/thread.h — Solaris thread.h for native macOS SGS builds.
 * On macOS: thread_t comes from macos_compat.h.
 * On Solaris: pass through to the real /usr/include/thread.h.
 */
#ifdef __APPLE__
#include <macos_compat.h>
#else
#include_next <thread.h>
#endif
