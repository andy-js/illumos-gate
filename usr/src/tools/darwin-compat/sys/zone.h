/*
 * Darwin compatibility shim for <sys/zone.h>.
 */
#ifndef _DARWIN_COMPAT_SYS_ZONE_H
#define	_DARWIN_COMPAT_SYS_ZONE_H

#include <sys/types.h>

#ifndef GLOBAL_ZONEID
#define	GLOBAL_ZONEID	0
#endif

#ifndef ALL_ZONES
#define	ALL_ZONES	(-1)
#endif

#endif /* _DARWIN_COMPAT_SYS_ZONE_H */
