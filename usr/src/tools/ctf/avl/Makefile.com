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

LIBRARY =	libavl.a
VERS =		.1

OBJECTS =	avl.o

include $(SRC)/lib/Makefile.lib
include $(SRC)/tools/Makefile.tools
include ../../Makefile.ctf

SRCDIR =	$(SRC)/common/avl
SRCS =		$(SRCDIR)/avl.c

LDLIBS =	-lc
NATIVE_LIBS +=	libc.so

DYNFLAGS +=	'-R$$ORIGIN/../../lib/$(MACH)'

.KEEP_STATE:
.PARALLEL:

all:	$(DYNLIB)

install: all $(ROOTONBLDLIBMACH)/libavl.so.1 $(ROOTONBLDLIBMACH)/libavl.so

$(ROOTONBLDLIBMACH)/%: %
	$(INS.file)

$(ROOTONBLDLIBMACH)/$(LIBLINKS): $(ROOTONBLDLIBMACH)/$(LIBLINKS)$(VERS)
	$(INS.liblink)

FRC:

# libavl is a host tool library; do not annotate with CTF.
$(DYNLIB) := CTFMERGE_POST= :
CTFCONVERT_O= :

include $(SRC)/lib/Makefile.targ
