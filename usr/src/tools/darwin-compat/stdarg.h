/*
 * Darwin compatibility shim for <stdarg.h>.
 * Provides __va_list as a typedef for va_list (Solaris uses __va_list in
 * some public headers like curses.h).
 */
#ifndef _DARWIN_COMPAT_STDARG_H
#define	_DARWIN_COMPAT_STDARG_H

#include_next <stdarg.h>

#ifndef __va_list
typedef va_list __va_list;
#endif

#endif /* _DARWIN_COMPAT_STDARG_H */
