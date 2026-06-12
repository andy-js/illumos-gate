/*
 * include_darwin/sys/va_list.h — for native macOS SGS builds.
 * On macOS: __va_list is defined by the compiler; map to va_list.
 */
#ifdef __APPLE__
#ifndef _SYS_VA_LIST_H
#define	_SYS_VA_LIST_H
#include <stdarg.h>
typedef va_list __va_list;
#endif
#else
#include_next <sys/va_list.h>
#endif
