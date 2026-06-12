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
# Copyright 2006 Sun Microsystems, Inc.  All rights reserved.
# Use is subject to license terms.
#

#
# KMF Prototype Makefile
#
include	../../Makefile.lib

# kmf_openssl uses OpenSSL 1.0.x APIs not present in the cross-build sysroot on Darwin.
# kmf_nss requires libsmime3 which is not available in the bsros SDK.
KMF_CRYPTOPLUGIN_SUBDIRS_SunOS =	kmf_nss kmf_openssl
KMF_CRYPTOPLUGIN_SUBDIRS_Linux =	kmf_nss kmf_openssl
KMF_CRYPTOPLUGIN_SUBDIRS_Darwin =
KMF_CRYPTOPLUGIN_SUBDIRS =		$(KMF_CRYPTOPLUGIN_SUBDIRS_$(BUILD_OS))

SUBDIRS		=	$(KMF_CRYPTOPLUGIN_SUBDIRS) kmf_pkcs11

HDRS=
HDRDIR= include

all :=          TARGET= all
clean :=        TARGET= clean
clobber :=      TARGET= clobber
install :=      TARGET= install

all clean clobber install: $(SUBDIRS)

$(SUBDIRS): FRC
	@cd $@; pwd; $(MAKE) $(TARGET)

FRC:

include $(SRC)/lib/Makefile.targ
