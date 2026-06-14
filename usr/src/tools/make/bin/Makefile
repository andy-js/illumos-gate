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

# Copyright 2015, Richard Lowe.
# Copyright 2019 RackTop Systems.

PROG=	make
CMDDIR=	$(SRC)/cmd/make/bin
OBJS=	ar.o		\
	depvar.o	\
	doname.o	\
	dosys.o		\
	files.o		\
	globals.o	\
	implicit.o	\
	macro.o		\
	main.o		\
	misc.o		\
	nse_printdep.o	\
	parallel.o	\
	pmake.o		\
	read.o		\
	read2.o		\
	rep.o		\
	state.o

include ../../Makefile.tools
include ../Makefile.com

LDLIBS += ../lib/mksh/libmksh.a ../lib/vroot/libvroot.a
LDLIBS += ../lib/bsd/libbsd.a -lc
SunOS_EXTRA_LDLIBS = -lnsl -lumem
Linux_EXTRA_LDLIBS = -lnsl
# Link libintl statically to avoid recording the Homebrew keg path in the binary.
# libintl.a on macOS references CoreFoundation for locale preferences.
Darwin_GETTEXT:sh=	brew --prefix gettext 2>/dev/null || echo /usr/local/opt/gettext
Darwin_EXTRA_LDLIBS = $(Darwin_GETTEXT)/lib/libintl.a -framework CoreFoundation -liconv
LDLIBS += $($(BUILD_OS)_EXTRA_LDLIBS)
NATIVE_LIBS += libnsl.so libumem.so

CPPFLAGS += -D_FILE_OFFSET_BITS=64

CCERRWARN += -_gnu=-Wno-unused-variable
CCERRWARN += -_gnu=-Wno-switch
CCERRWARN += -_gnu=-Wno-parentheses
CCERRWARN += -_gnu=-Wno-unused-function
CCERRWARN += -_gcc=-Wno-clobbered
CCERRWARN += -_gnu=-Wno-uninitialized
CCERRWARN += -_clang=-Wno-format
CCERRWARN += -_clang=-Wno-deprecated-declarations

ROOTLINKS = $(ROOTONBLDBINMACH)/dmake
ROOTRULES = $(ROOTONBLDSHARE)/make.rules

all:	$(PROG)

install: all $(ROOTONBLDMACHPROG) $(ROOTLINKS) $(ROOTRULES)

$(PROG):	$(OBJS)
	$(LINK.cc) $(OBJS) -o $@ $(LDLIBS)
	$(POST_PROCESS)

%.o:	$(CMDDIR)/%.cc
	$(COMPILE.cc) -o $@ $<

$(ROOTONBLDBINMACH)/dmake:
	-$(RM) $@; $(SYMLINK) ./make $@

$(ROOTRULES) := FILEMODE = 0444

$(ROOTONBLDSHARE)/%: $(CMDDIR)/%.file
	$(INS.rename)


lint:

clean:
	$(RM) $(OBJS)

include $(SRC)/tools/Makefile.targ

