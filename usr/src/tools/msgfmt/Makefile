#
# This file and its contents are supplied under the terms of the
# Common Development and Distribution License ("CDDL"), version 1.0.
# You may only use this file in accordance with the terms of version
# 1.0 of the CDDL.
#
# A full copy of the text of the CDDL should have accompanied this
# source.  A copy of the CDDL is also available via the Internet at
# http://www.illumos.org/license/CDDL.
#

#
# Copyright 2025 illumos-gate contributors.  All rights reserved.
#

#
# Build the illumos msgfmt and xgettext tools as host (Darwin) binaries.
#
# On Solaris/illumos these are installed as /usr/bin/msgfmt and
# /usr/bin/xgettext.  On Darwin we build them as build-host tools so that
# the illumos build system can produce .mo message-object files without
# relying on a GNU msgfmt that lacks the Solaris -s flag or the Python
# fallback previously used.
#

CMDDIR=		$(SRC)/cmd/msgfmt

include		$(SRC)/tools/Makefile.tools

PROGS=		msgfmt xgettext

MSGFMT_OBJS=	msgfmt.o check_header.o option.o util.o
XGETTEXT_OBJS=	xgettext.o xgettext.lx.o

#
# TEXTDOMAINMAX is defined in usr/src/head/libintl.h, which we cannot
# include here without pulling in illumos's stdlib.h chain.  Define it
# directly; the value has been 256 since Solaris 2.
#
# __NORETURN is defined in <sys/ccompile.h> (in darwin-compat/) but
# common.h does not include that header, so define it explicitly.
#
CPPFLAGS +=	-I$(CMDDIR) \
		-I$(SRC)/lib/libc/inc \
		-I$(SRC)/tools/darwin-compat \
		-DTEXTDOMAINMAX=256 \
		-D'__NORETURN=__attribute__((__noreturn__))'

# Suppress warnings from generated/old code
CERRWARN +=	-_clang=-Wno-deprecated-declarations \
		-_clang=-Wno-format \
		-_clang=-Wno-incompatible-pointer-types-discards-qualifiers \
		-_gnu=-Wno-parentheses

ROOTPROG=	$(PROGS:%=$(ROOTONBLDBINMACH)/%)

.KEEP_STATE:

all:		$(PROGS)

install:	all $(ROOTPROG)

clean:
		$(RM) $(MSGFMT_OBJS) $(XGETTEXT_OBJS) gnu_po.c y.tab.h xgettext.lx.c

msgfmt:		$(MSGFMT_OBJS)
		$(LINK.c) $(MSGFMT_OBJS) -o $@ $(LDLIBS)
		$(POST_PROCESS)

xgettext:	$(XGETTEXT_OBJS)
		$(LINK.c) $(XGETTEXT_OBJS) -o $@ $(LDLIBS)
		$(POST_PROCESS)

%.o:		$(CMDDIR)/%.c
		$(COMPILE.c) -o $@ $<

xgettext.lx.c:	$(CMDDIR)/xgettext.lx.l
		$(LEX) $(LFLAGS) -t $(CMDDIR)/xgettext.lx.l > $@

xgettext.lx.o:	xgettext.lx.c
		$(COMPILE.c) -_clang=-Wno-unused-label -o $@ xgettext.lx.c

$(ROOTONBLDBINMACH)/%:	%
		$(INS.file)

include		$(SRC)/tools/Makefile.targ
