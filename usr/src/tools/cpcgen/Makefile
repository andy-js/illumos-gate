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
# Copyright (c) 2018, Joyent, Inc.
#

PROG	= cpcgen
OBJS	= cpcgen.o json_nvlist.o custr.o

include ../Makefile.tools

#
# On SunOS/Linux, link against the system libnvpair.  On Darwin, libnvpair
# is not available as a native library; compile the nvpair sources directly.
#
LDLIBS_SunOS	+= -lnvpair
LDLIBS_Linux	+= -lnvpair
LDLIBS		+= $(LDLIBS_$(BUILD_OS))
NATIVE_LIBS_SunOS += libnvpair.so
NATIVE_LIBS_Linux += libnvpair.so
NATIVE_LIBS	+= $(NATIVE_LIBS_$(BUILD_OS))

OBJS_Darwin	 = nvpair.o nvpair_alloc_system.o libnvpair.o
OBJS		+= $(OBJS_$(BUILD_OS))

CPPFLAGS	+= -I$(SRC)/lib/json_nvlist/ -I$(SRC)/lib/libcustr/common
CPPFLAGS_Darwin	+= -I$(SRC)/lib/libnvpair \
		   -DTEXT_DOMAIN=\"SUNW_OST_OSLIB\"
CERRWARN_Darwin  = -_gnu=-Wno-format-security \
		   -_clang=-Wno-void-pointer-to-int-cast \
		   -_clang=-Wno-gcc-compat \
		   -_clang=-Wno-cast-function-type-mismatch
CERRWARN	+= $(CERRWARN_$(BUILD_OS))
# Link libintl statically to avoid recording the Homebrew keg path in the binary.
# libintl.a on macOS references CoreFoundation for locale preferences.
Darwin_CPCGEN_GETTEXT:sh=	brew --prefix gettext 2>/dev/null || echo /usr/local/opt/gettext
LDLIBS_Darwin	+= $(Darwin_CPCGEN_GETTEXT)/lib/libintl.a -framework CoreFoundation -liconv
CPPFLAGS	+= $(CPPFLAGS_$(BUILD_OS))

#
# While cpcgen doesn't do 64-bit I/O, builds on NFS in particular have
# failed due to what is probably the use of 64-bit inodes.
#
CPPFLAGS += -D_LARGEFILE_SOURCE -D_FILE_OFFSET_BITS=64

all: $(PROG)

install: all .WAIT $(ROOTONBLDMACHPROG)

$(PROG): $(OBJS)
	$(LINK.c) -o $@ $(OBJS) $(LDLIBS)
	$(POST_PROCESS)

%.o: %.c
	$(COMPILE.c) $<

%.o: $(SRC)/lib/json_nvlist/%.c
	$(COMPILE.c) $<

%.o: $(SRC)/lib/libcustr/common/%.c
	$(COMPILE.c) $<

%.o: $(SRC)/common/nvpair/%.c
	$(COMPILE.c) $<

%.o: $(SRC)/lib/libnvpair/%.c
	$(COMPILE.c) $<

clean:
	$(RM) $(OBJS)

include ../Makefile.targ
