/*
 * include_darwin/procfs.h — for macOS native SGS builds.
 * Wraps sys/procfs.h.
 */
#ifdef __APPLE__
#include <sys/procfs.h>
#else
#include_next <procfs.h>
#endif
