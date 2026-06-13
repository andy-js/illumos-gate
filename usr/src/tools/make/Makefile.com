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
# Copyright 2020 Joyent, Inc.

include $(SRC)/Makefile.native

BUILD_OS:sh= uname -s

MAKE_INCLUDE= $(SRC)/cmd/make/include
CFLAGS += $(CCVERBOSE)
CPPFLAGS = -I$(MAKE_INCLUDE) $(MAKE_DEFS)

#
# On Darwin, Clang treats sprintf/vsprintf/strcat/mktemp as deprecated and
# reports them as errors.  These are in legacy Sun code that is not
# security-sensitive in the build-tool context; suppress the warnings rather
# than rewriting every call site.  Also suppress format-security for the
# same reason.
#
Darwin_CCERRWARN = \
	-_gcc=-Wno-deprecated-declarations \
	-_gcc=-Wno-format-security \
	-_gcc=-Wno-format-nonliteral \
	-_gcc=-Wno-format

CCERRWARN += $($(BUILD_OS)_CCERRWARN)
