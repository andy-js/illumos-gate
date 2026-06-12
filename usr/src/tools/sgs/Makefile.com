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

# Copyright 2019, Richard Lowe.

#
# include_darwin/ provides macOS-compatible implementations of Solaris headers
# needed by the SGS native tools (synch.h, thread.h, sys/types.h, etc.).
# macos_compat.h is force-included to provide Solaris type aliases and
# _INT*_TYPE flags before any source file is processed.
# All content in include_darwin/ is guarded with #ifdef __APPLE__ so this
# has no effect on normal Solaris/illumos builds.
#
CPPFLAGS =	-I$(SGSHOME)/include_darwin \
	-include $(SGSHOME)/include_darwin/macos_compat.h \
	-I. -I$(SRCDIR) -I$(SRCDIR)/common \
	-I$(SGSHOME)/include -I$(SGSHOME)/include/$(MACH) \
	-I../include $(CPPFLAGS.native) -I$(ELFCAP) -DNATIVE_BUILD

#
# On macOS/clang, vprintf(format, ap) in variadic wrappers triggers
# -Wformat-security.  This is a false positive — the function is a
# deliberate printf wrapper and 'format' is the format string by design.
#
CERRWARN +=	-_clang=-Wno-format-security

#
# Override the cross-compilation AR with the native host ar for this tools
# build.  illumos-macos.sh exports AR pointing at the Solaris cross-ar
# (x86_64-pc-solaris2.11-ar) which produces GNU-format archives; macOS's
# linker requires BSD-format archives.  /usr/bin/ar is the native ar on
# both macOS and illumos/OmniOS, so this override is safe on all platforms.
#
AR=		/usr/bin/ar

# The CTF tools (ctfconvert, ctfmerge) require ELF objects; macOS produces
# Mach-O objects which ctfconvert cannot process.
#
# We override CTFCONVERT to the shell no-op (:) so that CTFCONVERT_O
# expands to ": -L VERSION foo.o" — a valid shell command that does nothing.
# CTFMERGE is similarly disabled.  This is safe because native build tools
# do not ship CTF data.
#
CTFCONVERT=	:
CTFMERGE=	:
CTF_FLAGS=
CTF_FLAGS_32=
CTF_FLAGS_64=

#
# macOS: link against Homebrew's libintl for dgettext() support.
# libelf/error.c and liblddbg/debug.c call dgettext(); <libintl.h> maps this
# to libintl_dgettext() which lives in Homebrew's gettext package.
# Homebrew uses /usr/local on Intel and /opt/homebrew on Apple Silicon.
#
UNAME_S:sh=		uname -s
Darwin_INTL_LDIR:sh=	test -d /opt/homebrew/lib && echo /opt/homebrew/lib || echo /usr/local/lib
Darwin_INTL_IDIR:sh=	test -d /opt/homebrew/include && echo /opt/homebrew/include || echo /usr/local/include
Darwin_INTL_LDLIBS=	-L$(Darwin_INTL_LDIR) -lintl
Darwin_INTL_CPPFLAGS=	-I$(Darwin_INTL_IDIR)

LDLIBS +=	$($(UNAME_S)_INTL_LDLIBS)
CPPFLAGS +=	$($(UNAME_S)_INTL_CPPFLAGS)

#
# ZASSERTDEFLIB must be defined before Makefile.master is included so that
# the LDCHECKS pattern substitution in Makefile.master:721 evaluates correctly.
# Makefile.master line 721: LDCHECKS += $(NATIVE_LIBS:%=$(ZASSERTDEFLIB)=%)
# If ZASSERTDEFLIB is undefined when this += is processed, the pattern produces
# "=libc.so" instead of the correct "-Wl,-zassert-deflib=libc.so".  Defining
# it here ensures the correct form, which cw then strips (as any -Wl,-z* flag)
# for native macOS builds.
#
ZASSERTDEFLIB=	-Wl,-zassert-deflib

#
# On Darwin, build native tools libraries as .dylib (the macOS shared library
# convention) rather than .so.N (Solaris convention).  macOS ld locates
# libraries by suffix: "-lelf" resolves to libelf.dylib, not libelf.so.1.
#
# DYNLIB is normally $(LIBRARY:.a=.so$(VERS)), computed in lib/Makefile.lib.
# We override it here (Makefile.com is included after lib/Makefile.lib) so
# that HSONAME (-install_name on macOS), BUILD.SO output, and the install
# target all use the .dylib name directly — no post-build symlinks needed.
#
# LIBLINKS is the unversioned .so symlink (e.g. libelf.so -> libelf.so.1).
# On Darwin this is unnecessary; .dylib is already the canonical name.
#
# LIBLINKS_PREREQ is the install-rule prerequisite for the symlink target.
# It is empty on Darwin so the install: rule does not depend on a LIBLINKS
# target that would attempt to create an unwanted symlink.
#
Darwin_DYNLIB =		$(LIBRARY:.a=.dylib)
SunOS_DYNLIB =		$(LIBRARY:.a=.so$(VERS))
DYNLIB =		$($(UNAME_S)_DYNLIB)

#
# On Darwin, use @rpath/libXX.dylib as the install name so macOS dyld
# resolves the library using LC_RPATH entries embedded in each consumer.
# Without the @rpath prefix, dyld ignores LC_RPATH and the bare dylib
# name is only searched in the flat namespace (which fails in practice).
# The ld binary has LC_RPATH @loader_path/../../lib/i386/64 which expands
# to the correct lib/i386/64/ directory at runtime.
#
Darwin_SONAME_PREFIX =	@rpath/
SONAME =		$($(UNAME_S)_SONAME_PREFIX)$(DYNLIB)

Darwin_LIBLINKS =
SunOS_LIBLINKS =	$(LIBRARY:.a=.so)
LIBLINKS =		$($(UNAME_S)_LIBLINKS)

Darwin_LIBLINKS_PREREQ =
SunOS_LIBLINKS_PREREQ =	$(ROOTONBLDLIBMACH64)/$(LIBLINKS)
LIBLINKS_PREREQ =	$($(UNAME_S)_LIBLINKS_PREREQ)

