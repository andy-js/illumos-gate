/*
 * Compatibility stub for macOS builds — sys/sysmacros.h
 * On macOS, makedev/major/minor are in sys/types.h
 * Also define the illumos bit-order macro for x86 (little-endian).
 * Define _SYS_SYSMACROS_H to block the illumos version via -idirafter.
 */
#ifndef _SYS_SYSMACROS_H
#define _SYS_SYSMACROS_H
/* x86 / x86_64 is always little-endian (LSB first) */
#ifndef _BIT_FIELDS_LTOH
#define	_BIT_FIELDS_LTOH
#endif
#include <sys/types.h>

/*
 * Power-of-2 rounding macros from illumos sys/sysmacros.h.
 */
#define	P2ALIGN(x, align)		((x) & -(align))
#define	P2PHASE(x, align)		((x) & ((align) - 1))
#define	P2NPHASE(x, align)		(-(x) & ((align) - 1))
#define	P2ROUNDUP(x, align)		(-(-(x) & -(align)))
#define	P2END(x, align)			(-(~(x) & -(align)))
#define	P2PHASEUP(x, align, phase)	((phase) - (((phase) - (x)) & -(align)))
#define	P2CROSS(x, y, align)		(((x) ^ (y)) > (align) - 1)
#define	P2SAMEHIGHBIT(x, y)		(((x) ^ (y)) < ((x) & (y)))

#define	IS_P2ALIGNED(v, a)		((((uintptr_t)(v)) & ((uintptr_t)(a) - 1)) == 0)

#if !defined(ARRAY_SIZE)
#define	ARRAY_SIZE(x)	(sizeof (x) / sizeof (x[0]))
#endif

#if !defined(MIN)
#define	MIN(a, b)	((a) < (b) ? (a) : (b))
#endif

#if !defined(MAX)
#define	MAX(a, b)	((a) > (b) ? (a) : (b))
#endif

#endif /* _SYS_SYSMACROS_H */
