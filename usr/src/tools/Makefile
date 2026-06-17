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
# Copyright (c) 1999, 2010, Oracle and/or its affiliates. All rights reserved.
# Copyright 2014 Garrett D'Amore <garrett@damore.org>
# Copyright 2016 Toomas Soome <tsoome@me.com>
# Copyright (c) 2016, Chris Fraire <cfraire@me.com>.
# Copyright 2019 Joyent, Inc.
# Copyright 2019 OmniOS Community Edition (OmniOSce) Association.
# Copyright 2021 Jason King
#

include ../Makefile.master

# Bootstrap problem: some utilities are pre-requisites for building everything
# else:
#    - smatch - as it is a shadow compiler
#    - cw - as it is used to drive builds
#    - install.bin - being the 'install' target dependency
#    - ctf - being used to generate CTF data
#
# Anything built before 'install.bin' is present must override binary
# installation rules in their makefiles. This includes the Makefile for
# 'install.bin' itself.
SunOS_BOOT_SUBDIRS=	\
	smatch		\
	.WAIT		\
	cw		\
	.WAIT		\
	install.bin	\
	.WAIT		\
	ctf		\
	yacc		\
	lex

#
# On Darwin, smatch is excluded (requires illumos GCC as a plugin host).
# lex and yacc are now built from source (cmd/sgs/lex and cmd/sgs/yacc)
# using darwin-compat shims for <widec.h>, <values.h>, <malloc.h>, and
# <libintl.h>.  The old flex/bison wrapper scripts are retired.
#
Darwin_BOOT_SUBDIRS=	\
	cw		\
	.WAIT		\
	install.bin	\
	.WAIT		\
	ctf		\
	yacc		\
	lex

Linux_BOOT_SUBDIRS=	$(SunOS_BOOT_SUBDIRS)

BUILD_OS:sh=		uname -s
BOOT_SUBDIRS=		$($(BUILD_OS)_BOOT_SUBDIRS)

COMMON_SUBDIRS=		\
	codesign	\
	cscope-fast	\
	env		\
	find_elf	\
	findunref	\
	lintdump	\
	make		\
	makesoftcore	\
	manlink		\
	ndrgen		\
	onbld		\
	protocmp	\
	protolist	\
	scripts		\
	sgs		\
	svc

#
#  special versions of commands for use only in build
#
UNSHIPPED_SUBDIRS =		\
	$(SGSMSG)		\
	$(SGSLIBCONV)		\
	$(SGSLIBELF)		\
	$(SGSLIBLDDBG)		\
	$(SGSLIBLD)		\
	$(SGSLD)		\
	mcs			\
	geniconvtbl		\
	localedef		\
	mandoc			\
	rpcgen			\
	tic			\
	vtfontcvt		\
	zic

i386_SUBDIRS=			\
	cpcgen			\
	elfextract		\
	mbh_patch		\
	btxld

#
# On Darwin, exclude only tools that require deep Solaris kernel/libc
# integration unavailable on macOS:
#
#   makesoftcore: creates Solaris soft-core format, not relevant on macOS
#
# All other tools now build on Darwin after porting work.
#
Darwin_COMMON_SUBDIRS=	\
	codesign	\
	cscope-fast	\
	elfwrap		\
	env		\
	find_elf	\
	findunref	\
	lintdump	\
	make		\
	manlink		\
	ndrgen		\
	onbld		\
	protocmp	\
	protolist	\
	scripts		\
	sgs		\
	svc

Darwin_UNSHIPPED_SUBDIRS =	\
	$(SGSMSG)		\
	$(SGSLIBCONV)		\
	$(SGSLIBELF)		\
	$(SGSLIBLDDBG)		\
	$(SGSLIBLD)		\
	$(SGSLD)		\
	mcs			\
	geniconvtbl		\
	localedef		\
	mandoc			\
	msgfmt			\
	rpcgen			\
	tic			\
	vtfontcvt		\
	zic

Darwin_i386_SUBDIRS=		\
	cpcgen			\
	elfextract		\
	mbh_patch		\
	btxld

# Select OS-specific overrides when defined, otherwise use the defaults.
EFFECTIVE_COMMON_SUBDIRS=	$($(BUILD_OS)_COMMON_SUBDIRS)
EFFECTIVE_UNSHIPPED_SUBDIRS=	$($(BUILD_OS)_UNSHIPPED_SUBDIRS)
EFFECTIVE_i386_SUBDIRS=		$($(BUILD_OS)_i386_SUBDIRS)

SunOS_COMMON_SUBDIRS=		$(COMMON_SUBDIRS)
SunOS_UNSHIPPED_SUBDIRS=	$(UNSHIPPED_SUBDIRS)
SunOS_i386_SUBDIRS=		$(i386_SUBDIRS)

Linux_COMMON_SUBDIRS=		$(COMMON_SUBDIRS)
Linux_UNSHIPPED_SUBDIRS=	$(UNSHIPPED_SUBDIRS)
Linux_i386_SUBDIRS=		$(i386_SUBDIRS)

SUBDIRS=			\
	$(EFFECTIVE_$(MACH)_SUBDIRS)	\
	$(EFFECTIVE_COMMON_SUBDIRS)	\
	$(EFFECTIVE_UNSHIPPED_SUBDIRS)

include Makefile.tools

ROOTDIRS=					\
	$(ROOTOPT)				\
	$(ROOTONBLD)				\
	$(ROOTONBLD)/bin			\
	$(ROOTONBLD)/bin/$(MACH)		\
	$(ROOTONBLD)/bin/$(MACH64)		\
	$(ROOTONBLD)/lib			\
	$(ROOTONBLD)/lib/$(MACH)		\
	$(ROOTONBLD)/lib/$(MACH)/64		\
	$(ROOTONBLD)/lib/perl			\
	$(ROOTONBLD)/env			\
	$(ROOTONBLD)/etc			\
	$(ROOTONBLD)/etc/exception_lists	\
	$(ROOTONBLD)/share			\
	$(ROOTONBLD)/share/lib			\
	$(ROOTONBLD)/share/lib/ccs		\
	$(ROOTONBLD)/man			\
	$(ROOTONBLD)/man/man1onbld

ROOTDIRS +=							\
	$(ROOTONBLD)/lib/python$(PYTHON3_VERSION)				\
	$(ROOTONBLD)/lib/python$(PYTHON3_VERSION)/onbld				\
	$(ROOTONBLD)/lib/python$(PYTHON3_VERSION)/onbld/__pycache__		\
	$(ROOTONBLD)/lib/python$(PYTHON3_VERSION)/onbld/Checks			\
	$(ROOTONBLD)/lib/python$(PYTHON3_VERSION)/onbld/Checks/__pycache__	\
	$(ROOTONBLD)/lib/python$(PYTHON3_VERSION)/onbld/Scm			\
	$(ROOTONBLD)/lib/python$(PYTHON3_VERSION)/onbld/Scm/__pycache__

all :=		TARGET= install
install :=	TARGET= install
clean :=	TARGET= clean
clobber :=	TARGET= clobber
_msg :=		TARGET= _msg

.KEEP_STATE:

#
# Only create directories in the tools proto area when doing an actual
# build, not a clean or clobber.
#
DOROOTDIRS= $(ROOTDIRS)
clobber:= DOROOTDIRS=
clean:= DOROOTDIRS=

clobber:= DOROOTONBLDLIBPY=
clean:= DOROOTONBLDLIBPY=

all install: $(SUBDIRS)

#
# On Darwin, GCC was built with --with-ld=$(ROOTONBLDBINMACH64)/ld.
# After 'make clobber' wipes the tools proto, this symlink is gone and
# the main build fails with 'collect2: cannot find ld'.  Recreate the
# symlink pointing at the bsros cross-toolchain linker as part of install
# so that it is available before any Solaris target linking begins.
#
#if $(BUILD_OS) == Darwin
BSROS_CROSS_LD:sh= ls -1d /opt/bsros/toolchain/*/bin/x86_64-pc-solaris2.11-ld 2>/dev/null | sort -V | tail -1

all install: $(ROOTONBLDBINMACH64)/ld

$(ROOTONBLDBINMACH64)/ld: $(ROOTONBLDBINMACH64) FRC
	$(RM) $@
	$(SYMLINK) $(BSROS_CROSS_LD) $@
#endif

clean: $(SUBDIRS)

clobber: $(SUBDIRS)
	$(RM) -rf $(TOOLS_PROTO)

bootstrap: $(BOOT_SUBDIRS)

_msg: $(MSGSUBDIRS)

.PARALLEL: $(SUBDIRS)

$(SUBDIRS): $(BOOT_SUBDIRS)

#
# On Darwin, mcs links tools/sgs/libconv/libconv.a which is produced by the
# sgs subdirectory.  Without an explicit dependency, dmake may start mcs
# before sgs/libconv finishes, causing the mcs link to fail.
#
#if $(BUILD_OS) == Darwin
mcs: sgs
#endif

$(BOOT_SUBDIRS) $(SUBDIRS): $$(DOROOTDIRS) $$(DOROOTONBLDLIBPY) FRC
	@cd $@; pwd; $(MAKE) $(TARGET)

# Assume we don't have the install.bin available yet
$(ROOTDIRS):
	$(MKDIR) -p -m $(DIRMODE) $@

$(ROOTONBLDLIBPY): $(ROOTDIRS)
	$(RM) -r $@; $(SYMLINK) python$(PYTHON3_VERSION) $@

FRC:
