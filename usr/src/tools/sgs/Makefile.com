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
# The sysroot (proto/root_i386/usr/include) is added via -idirafter so that
# it is searched AFTER system headers (macOS SDK).  This ensures that macOS
# SDK headers win for common headers (sys/types.h, stdint.h, etc.) while
# Solaris-specific headers (sys/elf.h, gelf.h, etc.) are still found from
# the sysroot when macOS SDK does not provide them.
#
CPPFLAGS =	-I$(SGSHOME)/include_darwin \
	-include $(SGSHOME)/include_darwin/macos_compat.h \
	-I. -I$(SRCDIR) -I$(SRCDIR)/common \
	-I$(SGSHOME)/include -I$(SGSHOME)/include/$(MACH) \
	-I../include $(EXTRA_SGS_INCLUDES) \
	-_clang=-idirafter$(ROOT)/usr/include \
	-I$(ELFCAP) -DNATIVE_BUILD

#
# On macOS/clang, vprintf(format, ap) in variadic wrappers triggers
# -Wformat-security.  This is a false positive — the function is a
# deliberate printf wrapper and 'format' is the format string by design.
#
CERRWARN +=	-_clang=-Wno-format-security

#
# Override the cross-compilation AR with the native host ar for this tools
# build.  /usr/bin/ar produces BSD-format archives required by macOS ld.
# This assignment takes effect because illumos-macos.sh no longer exports
# AR in the environment (environment variables shadow makefile assignments
# in dmake).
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
# On Darwin, POST_PROCESS_SO and POST_PROCESS run mcs (an ELF annotation
# tool) on the build output.  Native tool outputs are Mach-O binaries, not
# ELF; mcs cannot process them.  Override to just run strip (which on macOS
# is /usr/bin/strip and understands Mach-O).
#
Darwin_POST_PROCESS_SO=	$(STRIP_STABS)
Darwin_POST_PROCESS=	$(STRIP_STABS)
POST_PROCESS_SO=	$($(UNAME_S)_POST_PROCESS_SO)
POST_PROCESS=		$($(UNAME_S)_POST_PROCESS)

#
# macOS: link against Homebrew's libintl for dgettext() support.
# libelf/error.c and liblddbg/debug.c call dgettext(); <libintl.h> maps this
# to libintl_dgettext() which lives in Homebrew's gettext package.
#
# We link the static archive (libintl.a) to avoid recording a hardcoded
# Homebrew keg path (e.g. /usr/local/opt/gettext/lib/libintl.8.dylib) in
# the binary's load commands, which differs between Intel and Apple Silicon.
# libintl.a on macOS references CoreFoundation for locale preferences.
#
UNAME_S:sh=		uname -s
Darwin_GETTEXT:sh=	brew --prefix gettext 2>/dev/null || echo /usr/local/opt/gettext
Darwin_INTL_LDLIBS=	$(Darwin_GETTEXT)/lib/libintl.a \
			-framework CoreFoundation -liconv
Darwin_INTL_CPPFLAGS=	-I$(Darwin_GETTEXT)/include

LDLIBS +=	$($(UNAME_S)_INTL_LDLIBS)
CPPFLAGS +=	$($(UNAME_S)_INTL_CPPFLAGS)

#
# Use -Wl,-zassert-deflib on SunOS and Linux so the linker verifies that
# every library reference is satisfied.  Not supported by macOS ld, so
# clear it for Darwin (Makefile.tools has already done so globally, but
# cmd/Makefile.cmd re-includes Makefile.master, which resets these variables.
# Re-apply Darwin overrides here since this file is included last).
#
ZASSERTDEFLIB_SunOS=	-Wl,-zassert-deflib
ZASSERTDEFLIB_Linux=	-Wl,-zassert-deflib
ZASSERTDEFLIB_Darwin=
ZASSERTDEFLIB=		$(ZASSERTDEFLIB_$(BUILD_OS))

BDIRECT_SunOS=		-Wl,-Bdirect
BDIRECT_Linux=		-Wl,-Bdirect
BDIRECT_Darwin=
BDIRECT=		$(BDIRECT_$(BUILD_OS))

ZGUIDANCE_SunOS=	-Wl,-zguidance
ZGUIDANCE_Linux=	-Wl,-zguidance
ZGUIDANCE_Darwin=
ZGUIDANCE=		$(ZGUIDANCE_$(BUILD_OS))

ZFATALWARNINGS_SunOS=	-Wl,-zfatal-warnings
ZFATALWARNINGS_Linux=	-Wl,-zfatal-warnings
ZFATALWARNINGS_Darwin=
ZFATALWARNINGS=		$(ZFATALWARNINGS_$(BUILD_OS))

ZTEXT_SunOS=		-Wl,-ztext
ZTEXT_Linux=		-Wl,-ztext
ZTEXT_Darwin=
ZTEXT=			$(ZTEXT_$(BUILD_OS))

ZDEFS_SunOS=		-Wl,-zdefs
ZDEFS_Linux=		-Wl,-zdefs
ZDEFS_Darwin=
ZDEFS=			$(ZDEFS_$(BUILD_OS))

ZIGNORE_SunOS=		-Wl,-zignore
ZIGNORE_Linux=		-Wl,-zignore
ZIGNORE_Darwin=
ZIGNORE=		$(ZIGNORE_$(BUILD_OS))

LDCHECKS_SunOS=		$(ZASSERTDEFLIB) $(ZGUIDANCE) $(ZFATALWARNINGS) \
			$(NATIVE_LIBS:%=$(ZASSERTDEFLIB)=%)
LDCHECKS_Linux=		$(ZASSERTDEFLIB) $(ZGUIDANCE) $(ZFATALWARNINGS) \
			$(NATIVE_LIBS:%=$(ZASSERTDEFLIB)=%)
LDCHECKS_Darwin=
LDCHECKS=		$(LDCHECKS_$(BUILD_OS))

MAPFILE.NES_SunOS=	$(MAPFILE.NES_$(MACH))
MAPFILE.NES_Linux=	$(MAPFILE.NES_$(MACH))
MAPFILE.NES_Darwin=
MAPFILE.PGA_SunOS=	$(SRC)/common/mapfiles/common/map.pagealign
MAPFILE.PGA_Linux=	$(SRC)/common/mapfiles/common/map.pagealign
MAPFILE.PGA_Darwin=
MAPFILE.NED_SunOS=	$(MAPFILE.NED_$(MACH))
MAPFILE.NED_Linux=	$(MAPFILE.NED_$(MACH))
MAPFILE.NED_Darwin=
MAPFILE.NES=		$(MAPFILE.NES_$(BUILD_OS))
MAPFILE.PGA=		$(MAPFILE.PGA_$(BUILD_OS))
MAPFILE.NED=		$(MAPFILE.NED_$(BUILD_OS))

#
# Clear per-library MAPFILES on Darwin: macOS ld (ld64) does not understand
# ELF version scripts.  We use a dmake #if conditional so that MAPFILES is
# only cleared on Darwin and left at its library-specific value on SunOS/Linux
# where ELF version symbols are required.
#
#if $(BUILD_OS) == Darwin
MAPFILES=
#endif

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
# On Darwin, cw translates the Solaris SONAME flag -Wl,-h<name> to the
# macOS equivalent -install_name,@rpath/<name>.  The @rpath prefix is
# added by cw; set SONAME to the bare library name (no prefix) so that
# the resulting install name is exactly @rpath/libXX.dylib.
#
Darwin_SONAME_PREFIX =
SONAME =		$($(UNAME_S)_SONAME_PREFIX)$(DYNLIB)

Darwin_LIBLINKS =
SunOS_LIBLINKS =	$(LIBRARY:.a=.so)
LIBLINKS =		$($(UNAME_S)_LIBLINKS)

Darwin_LIBLINKS_PREREQ =
SunOS_LIBLINKS_PREREQ =	$(ROOTONBLDLIBMACH64)/$(LIBLINKS)
LIBLINKS_PREREQ =	$($(UNAME_S)_LIBLINKS_PREREQ)

