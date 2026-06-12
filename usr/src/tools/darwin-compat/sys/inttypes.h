/*
 * Darwin compatibility shim for <sys/inttypes.h>.
 * illumos code uses <sys/inttypes.h> for kernel/driver fixed-size types.
 * On macOS the equivalent is the standard <stdint.h> + <inttypes.h>.
 * Define _SYS_INTTYPES_H to block the illumos version via -idirafter.
 */
#ifndef _SYS_INTTYPES_H
#define	_SYS_INTTYPES_H
#include <stdint.h>
#include <inttypes.h>
#endif	/* _SYS_INTTYPES_H */
