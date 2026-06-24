#
# CDDL HEADER START
#
# The contents of this file are subject to the terms of the
# Common Development and Distribution License, Version 1.0 only
# (the "License").  You may not use this file except in compliance
# with the License.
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
# Copyright (c) 1996 by Sun Microsystems, Inc.
# All rights reserved.

include		../../Makefile.tools
include		$(SRC)/cmd/sgs/ld/Makefile.com
include		../Makefile.com

#
# libumem (Solaris arena allocator) is not available on macOS; macOS
# provides its own malloc.  Use the platform variable to conditionally
# include it only on SunOS.
#
SunOS_UMEM_LDLIB =	-lumem
LDLIBS =	$($(UNAME_S)_UMEM_LDLIB) -L../libconv \
		-L$(ROOTONBLDLIBMACH64) -lld -lelf -lconv
LDLIBS +=	$($(UNAME_S)_INTL_LDLIBS)
NATIVE_LIBS +=	libc.so $($(UNAME_S)_UMEM_NATIVELIB)
SunOS_UMEM_NATIVELIB =	libumem.so
MAPFILES =	$(SRCDIR)/common/mapfile-intf
RPATH =		'-R$$ORIGIN/../../lib/$(MACH)/64'

include		$(SRC)/Makefile.master.64
include		$(SRC)/Makefile.native

CERRWARN +=	-_clang=-Wno-switch -_clang=-Wno-dangling-else

#if $(BUILD_OS) == Darwin
MAPFILES=
#endif

#
# On Darwin, also install the native SGS ld binary as 'ld.sgs' so that
# LD_ALTEXEC can point kernel-module link steps to it directly, bypassing
# the Python wrapper (x86_64-pc-solaris2.11-ld) which falls back to GNU ld
# and does not understand Solaris linker flags such as -ztype=kmod.
#
#if $(BUILD_OS) == Darwin
install: $(ROOTONBLDMACH64PROG) $(ROOTONBLDBINMACH64)/ld.sgs

$(ROOTONBLDBINMACH64)/ld.sgs: $(PROG)
	$(RM) $@
	$(INS) -s -m $(FILEMODE) -f $(@D) $(PROG)
	$(MV) $(@D)/$(PROG) $@
#else
install: $(ROOTONBLDMACH64PROG)
#endif

.KEEP_STATE:

include		$(SGSHOME)/ld/Makefile.targ
