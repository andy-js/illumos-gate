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

include $(SRC)/tools/Makefile.tools

LIBRARY = libnvpair.a
VERS = .1
DYNLIB = libnvpair.so$(VERS)
LIBS = $(DYNLIB)
LIBLINKS = libnvpair.so
OBJECTS = libnvpair.o nvpair_alloc_system.o nvpair.o fnvpair.o

CPPFLAGS += -I$(SRC)/lib/libnvpair -DTEXT_DOMAIN=\"SUNW_OST_OSLIB\" \
	-D_REENTRANT
CSTD = $(CSTD_GNU99)
LDLIBS = -lc
NATIVE_LIBS += libc.so

Darwin_CERRWARN = -_clang=-Wno-format \
	-_clang=-Wno-void-pointer-to-int-cast \
	-_clang=-Wno-gcc-compat \
	-_clang=-Wno-cast-function-type-mismatch \
	-_clang=-Wno-macro-redefined
CERRWARN += $($(BUILD_OS)_CERRWARN)

include $(SRC)/Makefile.native

.KEEP_STATE:

all: $(LIBS)

$(DYNLIB): $(OBJECTS)
	$(CC) $(CFLAGS) $(CPPFLAGS) -shared \
	    -Wl,-install_name,@rpath/libnvpair.so.1 \
	    -o $@ $(OBJECTS) $(LDLIBS)
	$(POST_PROCESS_SO)

%.o: $(SRC)/common/nvpair/%.c
	$(COMPILE.c) -o $@ $<
	$(POST_PROCESS_O)

%.o: $(SRC)/lib/libnvpair/%.c
	$(COMPILE.c) -o $@ $<
	$(POST_PROCESS_O)

install: all $(ROOTONBLDLIBMACH)/$(DYNLIB) $(ROOTONBLDLIBMACH)/$(LIBLINKS)

$(ROOTONBLDLIBMACH)/$(DYNLIB): $(ROOTONBLDLIBMACH) $(DYNLIB)
	$(INS.file) $(DYNLIB)

$(ROOTONBLDLIBMACH)/$(LIBLINKS): $(ROOTONBLDLIBMACH)/$(DYNLIB)
	@$(RM) $(ROOTONBLDLIBMACH)/$(LIBLINKS)
	$(SYMLINK) $(DYNLIB) $(ROOTONBLDLIBMACH)/$(LIBLINKS)

clean:
	$(RM) $(OBJECTS) $(LIBS)

include $(SRC)/tools/Makefile.targ
