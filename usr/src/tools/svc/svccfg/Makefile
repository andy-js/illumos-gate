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
# Copyright (c) 2004, 2010, Oracle and/or its affiliates. All rights reserved.
# Copyright 2020 Joyent, Inc.
# Copyright 2026 Jason King
#

include $(SRC)/tools/Makefile.tools
include $(SRC)/cmd/svc/svccfg/Makefile.shared.com

SRCDIR = $(SRC)/cmd/svc/svccfg
COMDIR = $(SRC)/cmd/svc/common

CPPFLAGS +=	-I. -I$(SRC)/cmd/svc/svccfg -I$(SRC)/cmd/svc/common	\
		-DNATIVE_BUILD						\
		-I$(LIBSCF)/inc						\
		-I$(LIBTECLA)						\
		-I$(LIBUUTIL)/common					\
		-I$(SRC)/lib/libnvpair

LIBSCF		= $(SRC)/lib/libscf
LIBTECLA	= $(SRC)/lib/libtecla		# just for the header
LIBUUTIL	= $(SRC)/lib/libuutil

SunOS_CPPFLAGS = -I$(NATIVE_ADJUNCT)/include/libxml2
Darwin_LIBXML2_PREFIX:sh=	brew --prefix libxml2 2>/dev/null || echo /usr/local/opt/libxml2
Darwin_CPPFLAGS = -I$(Darwin_LIBXML2_PREFIX)/include/libxml2
CPPFLAGS += $($(BUILD_OS)_CPPFLAGS)

SunOS_OBJS = $(SRCS:%.c=%.o) svccfg_grammar.o svccfg_lex.o manifest_find.o \
	manifest_hash.o notify_params.o
Darwin_OBJS = svccfg_darwin_stub.o
OBJS = $($(BUILD_OS)_OBJS)

SunOS_SVCCFG_EXTRA_LIBS = -lxml2 -lscf -ll -luutil -lumem -lmd -lnvpair
SunOS_NATIVE_LIBS = libxml2.so libl.so libumem.so libmd.so libnvpair.so libc.so
Darwin_SVCCFG_EXTRA_LIBS =
Darwin_NATIVE_LIBS = libc.so
SVCCFG_EXTRA_LIBS += $($(BUILD_OS)_SVCCFG_EXTRA_LIBS)
NATIVE_LIBS += $($(BUILD_OS)_NATIVE_LIBS)

SunOS_LDLIBS = \
	-L$(SRC)/tools/svc/libscf -R '$$ORIGIN/../../lib/$(MACH)' \
	-L$(ROOTONBLDLIBMACH) \
	$(SVCCFG_EXTRA_LIBS)
Darwin_LDLIBS =
LDLIBS = $($(BUILD_OS)_LDLIBS)

Darwin_CERRWARN = -_clang=-Wno-deprecated-non-prototype \
	-_clang=-Wno-implicit-function-declaration \
	-_clang=-Wno-incompatible-pointer-types \
	-_clang=-Wno-int-conversion \
	-_clang=-Wno-format
CERRWARN += $($(BUILD_OS)_CERRWARN)

include $(SRC)/Makefile.native

.KEEP_STATE:
.PARALLEL: $(OBJS)

all debug: $(PROG)

$(PROG): $(OBJS) $(MAPFILES)
	$(LINK.c) -o $@ $(OBJS) $(LDLIBS)
	$(POST_PROCESS)

svccfg_darwin_stub.o: svccfg_darwin_stub.c
	$(COMPILE.c) -I. $<
	$(POST_PROCESS_O)

install: all $(ROOTONBLDMACHPROG)

clean:
	$(RM) $(OBJS)

include ../../Makefile.targ
include $(SRC)/cmd/svc/svccfg/Makefile.shared.targ
