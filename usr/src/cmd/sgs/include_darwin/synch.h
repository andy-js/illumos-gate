/*
 * include_darwin/synch.h — Solaris synch.h for native macOS SGS builds.
 * On macOS: mutex_t, rwlock_t, cond_t come from macos_compat.h (pthread-based).
 * On Solaris: pass through to the real /usr/include/synch.h.
 */
#ifdef __APPLE__
#include <macos_compat.h>
#else
#include_next <synch.h>
#endif
