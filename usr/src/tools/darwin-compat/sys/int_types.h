/*
 * Darwin compatibility shim for <sys/int_types.h>.
 * illumos code uses <sys/int_types.h> for primitive fixed-width types.
 * On macOS those types are provided by <stdint.h>.
 * Define _SYS_INT_TYPES_H to block the illumos version via -idirafter.
 */
#ifndef _SYS_INT_TYPES_H
#define	_SYS_INT_TYPES_H
#include <stdint.h>
#endif	/* _SYS_INT_TYPES_H */
