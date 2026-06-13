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
# Copyright 2015 RackTop Systems.
# Copyright 2020 Joyent, Inc.
#

include $(SRC)/tools/Makefile.tools
include $(SRC)/cmd/svc/configd/Makefile.shared.com


LIBUUTIL	= $(SRC)/lib/libuutil
LIBSCF		= $(SRC)/lib/libscf
LIBSQLITE	= $(SRC)/lib/libsqlite

CPPFLAGS += -I$(SRC)/cmd/svc/configd \
	-I$(SRC)/cmd/svc/common -I$(SRC)/common/svc \
	-D_REENTRANT -I$(LIBUUTIL)/common -I$(LIBSCF)/inc -I$(LIBSQLITE) \
	-I$(SRC)/tools/svc/libsqlite -I$(SRC)/lib/libnvpair \

CPPFLAGS += -DNATIVE_BUILD

SunOS_OBJS =	backend.o configd.o client.o file_object.o maindoor.o object.o \
	rc_node.o snapshot.o
Darwin_OBJS = configd_darwin_stub.o
OBJS = $($(BUILD_OS)_OBJS)

LDFLAGS += $(BDIRECT)
SunOS_LDLIBS = -L$(NATIVE_ADJUNCT)/lib -R$(NATIVE_ADJUNCT)/lib \
	-lumem -L$(ROOTONBLDLIBMACH) \
	-R '$$ORIGIN/../../lib/$(MACH)' -lsqlite-sys -luutil
Darwin_LDLIBS =
LDLIBS = $($(BUILD_OS)_LDLIBS)

SunOS_NATIVE_LIBS = libumem.so libc.so
Darwin_NATIVE_LIBS = libc.so
NATIVE_LIBS = $($(BUILD_OS)_NATIVE_LIBS)

Darwin_CERRWARN = -_clang=-Wno-implicit-function-declaration \
	-_clang=-Wno-incompatible-pointer-types \
	-_clang=-Wno-int-conversion \
	-_clang=-Wno-format \
	-_clang=-Wno-char-subscripts
CERRWARN += $($(BUILD_OS)_CERRWARN)

include $(SRC)/Makefile.native

.KEEP_STATE:
.PARALLEL: $(OBJS)

all: $(PROG)

$(PROG): $(OBJS)
	$(LINK.c) -o $@ $(OBJS) $(LDLIBS)
	$(POST_PROCESS)

%.o: $(SRC)/cmd/svc/configd/%.c
	$(COMPILE.c) $<
	$(POST_PROCESS_O)

configd_darwin_stub.o: configd_darwin_stub.c
	$(COMPILE.c) $<
	$(POST_PROCESS_O)

install: all $(ROOTONBLDMACHPROG)

clean:

clobber: clean

include $(SRC)/cmd/Makefile.targ
