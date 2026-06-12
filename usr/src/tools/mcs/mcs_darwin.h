/*
 * mcs_darwin.h — macOS compatibility shim for mcs host build.
 *
 * On Solaris, <locale.h> declares textdomain() and gettext().  On macOS
 * those symbols live in <libintl.h>.  This header is force-included at
 * compile time (via -include in the Makefile) to provide the declarations
 * without modifying upstream mcs source files or disturbing the SGS include
 * chain.
 *
 * Placed in the mcs build directory so the -include path is local and the
 * SGS shared include machinery is unaffected.
 */
#ifdef __APPLE__
#ifndef _MCS_DARWIN_H
#define	_MCS_DARWIN_H
#include <libintl.h>
#endif	/* _MCS_DARWIN_H */
#endif	/* __APPLE__ */
