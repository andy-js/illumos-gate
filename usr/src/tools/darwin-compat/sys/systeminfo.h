/*
 * Darwin compatibility shim for Solaris <sys/systeminfo.h>.
 */
#ifndef _DARWIN_COMPAT_SYS_SYSTEMINFO_H
#define	_DARWIN_COMPAT_SYS_SYSTEMINFO_H

#include <string.h>
#include <sys/utsname.h>

#ifndef SI_PLATFORM
#define	SI_PLATFORM	513
#endif

#ifndef SYS_NMLN
#define	SYS_NMLN	257
#endif

static inline int
sysinfo(int command, char *buf, long count)
{
	struct utsname uts;
	const char *value = "unknown";
	size_t len;

	if (command == SI_PLATFORM) {
		if (uname(&uts) == 0)
			value = uts.machine;
	}

	len = strlen(value) + 1;
	if (buf != NULL && count > 0) {
		(void) strlcpy(buf, value, (size_t)count);
	}

	return ((int)len);
}

#endif /* _DARWIN_COMPAT_SYS_SYSTEMINFO_H */
