/*
 * Darwin compatibility shim for <locale.h>.
 *
 * On Solaris/illumos, <locale.h> includes <libintl.h> which declares
 * gettext(), dgettext(), ngettext(), textdomain(), bindtextdomain().
 * On macOS, <locale.h> does not include <libintl.h>.  This shim pulls
 * in the real <locale.h> then adds the gettext declarations that illumos
 * code expects.
 */

#ifndef _DARWIN_COMPAT_LOCALE_H
#define	_DARWIN_COMPAT_LOCALE_H

#include_next <locale.h>

#include <libintl.h>

#endif /* _DARWIN_COMPAT_LOCALE_H */
