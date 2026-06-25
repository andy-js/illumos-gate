#!/bin/sh

# Copyright (c) 1999 by Sun Microsystems, Inc.
# All rights reserved.
#

# On macOS, mv/rm/cmp live in /bin rather than /usr/bin
PATH=/usr/bin:/bin; export PATH

# When cross-compiling on macOS for illumos, always use Solaris 5.11 version
if [ "`uname -s`" = "Darwin" ]; then
	UNAME_R="5.11"
else
	UNAME_R=`uname -r`
fi

OS_MAJOR=`echo $UNAME_R | sed -e 's/^\([^.]*\).*/\1/'`
OS_MINOR=`echo $UNAME_R | sed -e 's/^[^.]*\.\([^.]*\).*/\1/'`
OS_VERSION=`echo $UNAME_R | tr '.' '_'`

cat <<EOF > new_os_version.h
#ifndef OS_VERSION_H
#define OS_VERSION_H

#define SUNOS_$OS_VERSION
#define OS_MAJOR $OS_MAJOR
#define OS_MINOR $OS_MINOR

#endif
EOF

if [ -f os_version.h ]; then
	if cmp -s new_os_version.h os_version.h; then
		rm -f new_os_version.h
	else
		rm -f os_version.h
		mv new_os_version.h os_version.h
	fi
else
	mv new_os_version.h os_version.h
fi
