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
# Copyright 2008 Sun Microsystems, Inc.  All rights reserved.
# Use is subject to license terms.
#
#

include		../../Makefile.tools
include		$(SRC)/cmd/sgs/libld/Makefile.com
include		../Makefile.com

.KEEP_STATE:

#
# By using libld's Makefile.com LDLIBS ends up pointing to the proto
# area and many of the directories of cmd/sgs. As such, we need to reset
# that and just make sure to find everything relative to the tools proto
# area.
#
LDLIBS =	-L../libconv -lconv -L$(ROOTONBLDLIBMACH64) -llddbg -lelf -lc
LDLIBS +=	$($(UNAME_S)_INTL_LDLIBS)
NATIVE_LIBS +=	libc.so

#
# On Darwin, libld.dylib intentionally leaves eprintf/veprintf undefined at
# build time — they are provided by the consumer (the ld binary, or rtld).
# Use -undefined dynamic_lookup so macOS ld does not reject the dylib.
#
Darwin_DYNFLAGS_EXTRA =	-Wl,-undefined,dynamic_lookup
DYNFLAGS +=	$($(UNAME_S)_DYNFLAGS_EXTRA)

CPPFLAGS += -DUSE_LIBLD_MALLOC -I$(SRC)/lib/libc/inc
#
# On macOS/clang, uts/common kernel headers define types like uint_t and
# pthread_key_t without include guards, conflicting with macOS SDK definitions.
# Use -idirafter so the macOS SDK is searched first; the kernel headers only
# fill in headers the macOS SDK doesn't provide (e.g. krtld-specific ones).
# The -_gcc= flags are only passed to GCC (illumos builds); the -_clang=
# flags are only passed to clang (macOS builds).
#
CPPFLAGS +=	-_clang=-idirafter$(SRC)/uts/common/krtld \
		-_clang=-idirafter$(SRC)/uts/sparc \
		-_clang=-idirafter$(SRC)/uts/common \
		-_gcc=-I$(SRC)/uts/common/krtld \
		-_gcc=-I$(SRC)/uts/sparc \
		-_gcc=-I$(SRC)/uts/common


# Necessary because we're a non-debug build in a debug environment, because
# of being in src/tools
CERRWARN += -_gcc=-Wno-unused-but-set-variable
CERRWARN += -_clang=-Wno-parentheses
CERRWARN += -_clang=-Wno-switch
CERRWARN += -_clang=-Wno-unused-but-set-variable

include		$(SRC)/Makefile.native
include		$(SRC)/Makefile.master.64

all:		$(DYNLIB) $(LIBLINKS)

install:	all $(ROOTONBLDLIBMACH64)/$(DYNLIB) $(LIBLINKS_PREREQ)

$(ROOTONBLDLIBMACH64)/$(DYNLIB): $(PICS) $(ROOTONBLDLIBMACH64)
		$(BUILD.SO)
		$(POST_PROCESS_SO)

$(LIBLINKS_PREREQ): $(ROOTONBLDLIBMACH64)/$(DYNLIB)
		@$(RM) $(ROOTONBLDLIBMACH64)/$(LIBLINKS)
		$(SYMLINK) $(DYNLIB) $(ROOTONBLDLIBMACH64)/$(LIBLINKS)

include		$(SGSHOME)/libld/Makefile.targ
