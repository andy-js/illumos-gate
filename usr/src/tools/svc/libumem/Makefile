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

LIBRARY = libumem.a
VERS = .1
DYNLIB = libumem.so$(VERS)
LIBS = $(DYNLIB)
LIBLINKS = libumem.so
OBJECTS = umem_stub.o

CPPFLAGS += -DNATIVE_BUILD
LDLIBS = -lc
NATIVE_LIBS += libc.so

include $(SRC)/Makefile.native

.KEEP_STATE:

all: $(LIBS)

$(DYNLIB): $(OBJECTS)
	$(CC) $(CFLAGS) $(CPPFLAGS) -shared \
	    -Wl,-install_name,@rpath/libumem.so.1 \
	    -o $@ $(OBJECTS) $(LDLIBS)
	$(POST_PROCESS_SO)

install: all $(ROOTONBLDLIBMACH)/$(DYNLIB) $(ROOTONBLDLIBMACH)/$(LIBLINKS)

$(ROOTONBLDLIBMACH)/$(DYNLIB): $(ROOTONBLDLIBMACH) $(DYNLIB)
	$(INS.file) $(DYNLIB)

$(ROOTONBLDLIBMACH)/$(LIBLINKS): $(ROOTONBLDLIBMACH)/$(DYNLIB)
	@$(RM) $(ROOTONBLDLIBMACH)/$(LIBLINKS)
	$(SYMLINK) $(DYNLIB) $(ROOTONBLDLIBMACH)/$(LIBLINKS)

clean:
	$(RM) $(OBJECTS) $(LIBS)

include $(SRC)/tools/Makefile.targ
