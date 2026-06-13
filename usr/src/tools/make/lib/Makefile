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

BUILD_OS:sh= uname -s

#
# makestate is a Solaris LD_AUDIT shared library used for dependency
# tracking.  macOS does not support LD_AUDIT, so skip it on Darwin.
#
SunOS_SUBDIRS=bsd \
	makestate \
	mksh \
	vroot

Linux_SUBDIRS=bsd \
	makestate \
	mksh \
	vroot

Darwin_SUBDIRS=bsd \
	mksh \
	vroot

SUBDIRS=$($(BUILD_OS)_SUBDIRS)

all	:=	TARGET = all
install :=	TARGET = install
clean	:=	TARGET = clean
clobber	:=	TARGET = clobber
lint	:=	TARGET = lint

.KEEP_STATE:

all clean clobber lint install: $(SUBDIRS)

$(SUBDIRS):	FRC
	@cd $@; pwd; $(MAKE) $(TARGET)

FRC:
