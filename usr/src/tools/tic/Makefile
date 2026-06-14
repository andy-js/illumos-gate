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
# Copyright 2007 Sun Microsystems, Inc.  All rights reserved.
# Use is subject to license terms.
# Copyright 2017 Nexenta Systems, Inc.
#

CMDDIR=		$(SRC)/cmd/tic

include		$(SRC)/tools/Makefile.tools
include		$(CMDDIR)/Makefile.common

MAPFILES=	$(CMDDIR)/$(MAPFILE.INT)

# On Darwin, use the system ncurses instead of our libcurses.so
Darwin_LDLIBS		= -lncurses
Darwin_NATIVE_LIBS	=
SunOS_LDLIBS		=
SunOS_NATIVE_LIBS	= libcurses.so
LDLIBS		+= $($(BUILD_OS)_LDLIBS)
NATIVE_LIBS	+= $($(BUILD_OS)_NATIVE_LIBS)

# Darwin: suppress deprecation of stat64 (available but deprecated on macOS),
# format warnings in debug code, and K&R prototype warnings from old code.
Darwin_CERRWARN	= -_clang=-Wno-deprecated-declarations \
		  -_clang=-Wno-format-extra-args \
		  -_clang=-Wno-format \
		  -_clang=-Wno-deprecated-non-prototype \
		  -_clang=-Wno-char-subscripts
CERRWARN	+= $($(BUILD_OS)_CERRWARN)

.KEEP_STATE:

all:		$(PROG)

$(PROG):	$(OBJS)
		$(LINK.c) $(OBJS) -o $@ $(LDLIBS)
		$(POST_PROCESS)

%.o:		$(CMDDIR)/%.c
		$(COMPILE.c) -o $@ $<

install:	all $(ROOTONBLDMACHPROG)

clean:
		$(RM) $(PROG) $(OBJS)

include		$(SRC)/tools/Makefile.targ
