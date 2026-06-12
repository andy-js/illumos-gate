/*
 * Darwin compatibility shim for <libnvpair.h>.
 *
 * On illumos this header lives in /usr/include/libnvpair.h.  For native
 * Darwin tool builds the illumos SDK adjunct is not on the include path,
 * so we provide this shim which forwards to the private copy in
 * lib/libnvpair/ (which has the same content as the public header).
 *
 * The -I$(SRC)/lib/libnvpair entry in CPPFLAGS_Darwin ensures that
 * #include_next finds the private libnvpair.h from that directory.
 */

#ifndef _DARWIN_COMPAT_LIBNVPAIR_H
#define	_DARWIN_COMPAT_LIBNVPAIR_H

#include_next <libnvpair.h>

#endif /* _DARWIN_COMPAT_LIBNVPAIR_H */
