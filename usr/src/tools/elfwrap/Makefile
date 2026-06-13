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
# Copyright 2025 illumos-gate contributors. All rights reserved.
#

#
# Host (native) build of elfwrap(1) for the tools proto area.
#
# On Solaris/illumos, elfwrap is a compiled ELF binary (cmd/sgs/elfwrap).
# On macOS, we cannot build native ELF binaries; instead we ship a Python 3
# script that replicates the same symbol-naming convention:
#
#   <basename>_start  - global STT_OBJECT at the start of the section data
#   <basename>_end    - global STT_OBJECT one past the last byte
#
# The script is installed to $(ONBLD_TOOLS)/bin/elfwrap, which is where
# Makefile.master points ELFWRAP on Darwin:
#   ELFWRAP_Darwin = $(ONBLD_TOOLS)/bin/elfwrap
#

SCRIPTS = elfwrap

include $(SRC)/tools/Makefile.tools

.KEEP_STATE:

all:

install: all .WAIT $(ROOTONBLDSCRIPTS)

clean:

include $(SRC)/tools/Makefile.targ
