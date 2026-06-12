#
# CDDL HEADER START
#
# The contents of this file are subject to the terms of the
# Common Development and Distribution License (the "License").
# You may not use this file except in compliance with the License.
#
# You can obtain a copy of the license at usr/src/OPENSOLARIS.LICENSE
# or http://www.opensolaris.org/os/licensing.
# See the License for the specific language governing permissions
# and limitations under the License.
#
# When distributing Covered Code, include this CDDL HEADER in each
# file and include the License file at usr/src/OPENSOLARIS.LICENSE.
# If applicable, add the following below this CDDL HEADER, with the
# fields enclosed by brackets "[]" replaced with your own identifying
# information: Portions Copyright [yyyy] [name of copyright owner]
#
# CDDL HEADER END
#
#
# Copyright 2007 Sun Microsystems, Inc.  All rights reserved.
# Use is subject to license terms.
#
# Copyright 2018 Joyent, Inc.

PROG	= cw

MAN1ONBLDFILES=	cw.1onbld

include ../Makefile.tools

# Bootstrap problem -- we have to build cw before we can use it.
# On Darwin, there is no native GCC at NATIVE_GNUC_ROOT; use clang.
NATIVECC_SunOS=		$(NATIVE_GNUC_ROOT)/bin/gcc
NATIVECC_Linux=		$(NATIVE_GNUC_ROOT)/bin/gcc
NATIVECC_Darwin=	/usr/bin/clang
NATIVECC=		$(NATIVECC_$(BUILD_OS))

CFLAGS += $(CCVERBOSE)

# Override CFLAGS.  This is needed only for bootstrap of cw.
# On Darwin, don't use -nodefaultlibs or Solaris linker flags.
CFLAGS_SunOS=	-O -D__sun -Wall -Werror -std=gnu99 -nodefaultlibs
CFLAGS_Linux=	-O -D__sun -Wall -Werror -std=gnu99 -nodefaultlibs
CFLAGS_Darwin=	-O -D__sun -Wall -Werror -std=gnu99
CFLAGS=		$(CFLAGS_$(BUILD_OS))

LDLIBS_SunOS=	-Wl,-zassert-deflib=libc.so -lc
LDLIBS_Linux=	-Wl,-zassert-deflib=libc.so -lc
LDLIBS_Darwin=
LDLIBS +=	$(LDLIBS_$(BUILD_OS))

LDFLAGS_SunOS=	$(MAPFILE.NES:%=-Wl,-M%) -Wl,$(ZDIRECT) -Wl,-zassert-deflib \
		-Wl,-zfatal-warnings -Wl,-zguidance
LDFLAGS_Linux=	$(MAPFILE.NES:%=-Wl,-M%) -Wl,$(ZDIRECT) -Wl,-zassert-deflib \
		-Wl,-zfatal-warnings -Wl,-zguidance
LDFLAGS_Darwin=
LDFLAGS=	$(LDFLAGS_$(BUILD_OS))

ZASSERTDEFLIB=
ZFATALWARNINGS=
ZGUIDANCE=

$(ROOTONBLDMAN1ONBLDFILES) := FILEMODE=      644
CSTD=	$(CSTD_GNU99)

# Assume we don't have the install.bin available yet
INS.file=	$(RM) $@; $(CP) $< $(@D); $(CHMOD) $(FILEMODE) $@

.KEEP_STATE:

all: $(PROG) $(MAN1ONBLDFILES)

# Explicit bootstrap rule: don't rely on the environment CC variable
# (dmake lets env vars override Makefile assignments).  Use NATIVECC_$(BUILD_OS)
# directly so that on Darwin we use clang without Solaris linker flags.
$(PROG): cw.c
	$(NATIVECC_$(BUILD_OS)) $(CFLAGS_$(BUILD_OS)) -o $@ cw.c

install: all .WAIT $(ROOTONBLDMACHPROG) $(ROOTONBLDMAN1ONBLDFILES)

clean:

#
# Not run by default: bootstrap...
check:
	$(ROOTONBLDBINMACH)/mandoc -Tlint -Wwarning $(MAN1ONBLDFILES)

include ../Makefile.targ
