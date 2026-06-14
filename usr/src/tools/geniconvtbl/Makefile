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
# Copyright 2006 Sun Microsystems, Inc.  All rights reserved.
# Use is subject to license terms.
#

.KEEP_STATE:

include	$(SRC)/cmd/Makefile.cmd
include $(SRC)/cmd/geniconvtbl/Makefile.com
include $(SRC)/tools/Makefile.tools

CPPFLAGS	+= -I. -I$(SRCDIR)
CERRWARN	+= $(CNOWARN_UNINIT)
CERRWARN	+= -_gnu=-Wno-switch
CERRWARN	+= -_gnu=-Wno-unused-variable
CERRWARN	+= -_gnu=-Wno-implicit-function-declaration
CERRWARN	+= -_gnu=-Wno-unused-label
CERRWARN	+= -_clang=-Wno-unused-function
# itm_error/compile() take char* but callers pass gettext() (const char*)
CERRWARN	+= -_clang=-Wno-incompatible-pointer-types-discards-qualifiers
# gettext() used as printf format string; assemble.c has unused 'place' var
CERRWARN	+= -_clang=-Wno-format-security
CERRWARN	+= -_clang=-Wno-unused-but-set-variable
YFLAGS		+= -d
CFLAGS		+= -D_FILE_OFFSET_BITS=64

# libgen provides regcmp/regex; on Darwin use libSystem (no separate -lgen)
Darwin_LDLIBS	= -lc
SunOS_LDLIBS	= -lgen -lc
LDLIBS		+= $($(BUILD_OS)_LDLIBS)
Darwin_NATIVE_LIBS	=
SunOS_NATIVE_LIBS	= libgen.so libc.so
NATIVE_LIBS	+= $($(BUILD_OS)_NATIVE_LIBS)

install: $(ROOTONBLDMACHPROG)

all: $(PROG)
