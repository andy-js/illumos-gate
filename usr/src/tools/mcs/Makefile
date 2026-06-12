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
# Copyright 2009 Sun Microsystems, Inc.  All rights reserved.
# Use is subject to license terms.
#
# Copyright 2019 OmniOS Community Edition (OmniOSce) Association.
#

#
# Host (native) build of mcs(1) for the tools proto area.
#
# Delivering mcs via tools/ means the build no longer depends on a
# pre-installed /usr/bin/mcs on the build host, breaking the bootstrapping
# cycle where mcs is used to build illumos but is itself an illumos
# deliverable.
#
# mcs is installed to $(ONBLD_TOOLS)/bin/$(MACH)/mcs so that it is available
# as soon as the tools build completes, before any cmd/ or lib/ targets run.
#

PROG =		mcs

SGSHOME =	$(SRC)/cmd/sgs
SGSCOMMON =	$(SGSHOME)/common
SRCDIR =	$(SGSHOME)/mcs
ELFCAP =	$(SRC)/common/elfcap

COMOBJS =	main.o		file.o		utils.o		global.o \
		message.o
SGSCOMMONOBJ =	alist.o

OBJS =		$(COMOBJS) $(SGSCOMMONOBJ)

include		$(SRC)/tools/Makefile.tools
#
# Tools outside tools/sgs/ cannot rely on -I../include resolving to
# tools/sgs/include/ (which is the case for all tools under tools/sgs/).
# EXTRA_SGS_INCLUDES is inserted by tools/sgs/Makefile.com at the correct
# position — after -I../include but before $(CPPFLAGS.native) — so that
# the host-adapted headers in tools/sgs/include/ shadow sysroot headers
# when #include_next chains are followed.
#
EXTRA_SGS_INCLUDES =	-I$(SRC)/tools/sgs/include

include		$(SRC)/tools/sgs/Makefile.com

#
# tools/sgs/Makefile.com sets CPPFLAGS = (not +=), providing the Darwin
# include_darwin/ compat layer and the SGS include paths.  Add the mcs
# common source directory so that mcs.h and extern.h are found.
#
CPPFLAGS +=	-I$(SRCDIR)/common

#
# On macOS, textdomain()/gettext() live in <libintl.h>, not <locale.h>.
# Force-include mcs_darwin.h to provide these declarations without modifying
# upstream mcs sources or disturbing the shared SGS include chain.
#
Darwin_EXTRA_INCLUDE=	-include $(SRC)/tools/mcs/mcs_darwin.h
CPPFLAGS +=		$($(BUILD_OS)_EXTRA_INCLUDE)

LDLIBS +=	-lelf $(SRC)/tools/sgs/libconv/libconv.a
NATIVE_LIBS +=	libelf.so libc.so
LDFLAGS =	\
	-L$(ROOTONBLDLIBMACH) \
	'-R$$ORIGIN/../../lib/$(MACH)' \
	$(BDIRECT) $(ZLAZYLOAD)

#
# macOS-specific warning suppressions:
#  - tempnam() is deprecated on macOS; the Solaris source uses it safely
#  - off_t is 64-bit on macOS but %ld is used; suppress format mismatch
#  - string-concatenation in the generated message table is intentional
#
CERRWARN +=	-_clang=-Wno-deprecated-declarations
CERRWARN +=	-_clang=-Wno-format
CERRWARN +=	-_clang=-Wno-string-concatenation

#
# mcs is used via POST_PROCESS to stamp .comment sections, but mcs itself
# cannot run POST_PROCESS during its own build — it doesn't exist yet.
#
POST_PROCESS=

.KEEP_STATE:

.PARALLEL: $(OBJS)

all:	$(PROG)

install: all .WAIT $(ROOTONBLDMACHPROG)

clean:
	$(RM) $(OBJS)

$(PROG): $(OBJS)
	$(LINK.c) $(OBJS) -o $@ $(LDLIBS)
	$(POST_PROCESS)

%.o: $(SRCDIR)/common/%.c
	$(COMPILE.c) -o $@ $<
	$(POST_PROCESS_O)

%.o: $(SGSCOMMON)/%.c
	$(COMPILE.c) -o $@ $<
	$(POST_PROCESS_O)

include		$(SRC)/tools/Makefile.targ
