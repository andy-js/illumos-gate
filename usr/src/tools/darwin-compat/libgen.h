/*
 * Darwin compatibility shim for <libgen.h>.
 * The macOS system <libgen.h> provides basename() and dirname() but not
 * mkdirp(), which is a Solaris/illumos extension.  This shim pulls in
 * the system header and adds the mkdirp() declaration so that tools that
 * depend on it (e.g. install.bin) compile on macOS.
 *
 * mkdirp() itself is compiled directly from usr/src/lib/libgen/common/mkdirp.c
 * in builds that use this shim (rather than linking against -lgen).
 */

#ifndef _DARWIN_COMPAT_LIBGEN_H
#define	_DARWIN_COMPAT_LIBGEN_H

#include_next <libgen.h>

#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

extern int mkdirp(const char *, mode_t);

#ifdef __cplusplus
}
#endif

#endif	/* _DARWIN_COMPAT_LIBGEN_H */
