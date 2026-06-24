#
# illumos-macos.sh - Build environment for illumos-gate on macOS
#
# Cross-compilation environment targeting illumos (x86_64-pc-solaris2.11)
# from macOS.  Source this file with bldenv(1) or nightly(1):
#
#   . illumos-macos.sh
#   bldenv illumos-macos.sh
#   nightly illumos-macos.sh
#
# Prerequisites (built/installed before using this file):
#   - illumos-gcc 15.2.0 multilib cross-compiler at ~/illumos-gcc-15/
#     (built from illumos-gcc branch il-15_2_0 with --enable-multilib)
#   - Multilib sysroot at ~/bsros-multilib-sdk/
#   - binutils for x86_64-pc-solaris2.11 at /opt/bsros/toolchain/3.12.0/
#   - Pre-built host tools installed at /opt/onbld
#     (see README.macos.md — build with build-host-tools.sh, then install)
#

# -FDn +t: debug-only, no bringover, use pre-installed /opt/onbld tools
# -F  = skip non-DEBUG build (DEBUG-only)
# -D  = enable DEBUG build
# -n  = skip bringover (build from existing workspace)
# +t  = do NOT rebuild in-gate tools (use pre-installed /opt/onbld)
export NIGHTLY_OPTIONS='-FDn +t'

# Workspace root
export CODEMGR_WS="$(cd "$(dirname "${BASH_SOURCE[0]:-${.sh.file:-$0}}")" 2>/dev/null && pwd || git rev-parse --show-toplevel)"

# Architecture - Intel Mac reports i386 from uname -p which matches illumos's MACH
export MACH="i386"

# -----------------------------------------------------------------------
# Cross-compilers
# -----------------------------------------------------------------------
# illumos-gcc 15.2.0 multilib (32+64 bit) cross-compiler
export GNUC_ROOT="$HOME/illumos-gcc-15"

export PRIMARY_CC="gcc15,$GNUC_ROOT/bin/x86_64-pc-solaris2.11-gcc,gnu"
export PRIMARY_CCC="gcc15,$GNUC_ROOT/bin/x86_64-pc-solaris2.11-g++,gnu"

# CC/CCC must NOT be set in the environment; Makefile.master drives them via
# PRIMARY_CC/PRIMARY_CCC → cw.  Clear any compiler env vars that may have been
# set by bsros SDK setup scripts or the user's shell profile.
unset CC CCC CPP

# Native (macOS host) compilers for building tools that run on the build host
export NATIVE_PRIMARY_CC="clang,/usr/bin/clang,clang"
export NATIVE_PRIMARY_CCC="clang,/usr/bin/clang++,clang"

# Darwin-specific CPPFLAGS for native tool builds.
# These provide:
#   - sys/sysmacros.h stub (required by lz4.c used in makesoftcore etc.)
#   - noreturn_compat.h: defines __NORETURN before ficl.h redefines __dead2
#   - libelf.h / gelf.h from Homebrew portable-libelf (for setdynflag, mdb)
# The uts/common include path is added via -idirafter so that illumos
# kernel headers (sys/byteorder.h, sys/note.h, etc.) are found as a
# fallback after macOS SDK headers, without conflicting with them.
_DARWIN_COMPAT="$CODEMGR_WS/usr/src/tools/darwin-compat"
_LIBELF_PREFIX=$(brew --prefix libelf 2>/dev/null || echo /usr/local/opt/libelf)
export NATIVE_CPPFLAGS="-I${_DARWIN_COMPAT} -I${_LIBELF_PREFIX}/include/libelf -include ${_DARWIN_COMPAT}/noreturn_compat.h -idirafter${CODEMGR_WS}/usr/src/uts/common -idirafter${CODEMGR_WS}/usr/src/uts/intel"
unset _DARWIN_COMPAT _LIBELF_PREFIX

# -----------------------------------------------------------------------
# Sysroot / adjunct proto (provides illumos headers and libraries)
# -----------------------------------------------------------------------
export ADJUNCT_PROTO="$HOME/bsros-multilib-sdk"

# Java stub for cross-build (libslp etc.)
export JAVA_ROOT="$HOME/.illumos-macos-tools/java"

# macOS has /bin/sh not /usr/bin/sh
export SH=/bin/sh

# -----------------------------------------------------------------------
# onbld tools
# -----------------------------------------------------------------------
# Pre-built host tools installed at /opt/onbld.  The tools build
# (build-host-tools.sh + full tools pass) produces these; see README.macos.md.
#
# Always use the canonical /opt/onbld installation.  The nightly(1) driver
# runs "make clobber" which wipes the in-tree proto (usr/src/tools/proto/),
# so pointing ONBLD_TOOLS at the proto would break mid-build.  Run
# build-host-tools.sh and "sudo rsync -a --delete <proto>/ /opt/onbld/"
# to update /opt/onbld whenever the tools change.
export ONBLD_TOOLS="/opt/onbld"
# OPTHOME is the parent of the onbld directory; nightly uses it to construct
# its own PATH.  Point it at ONBLD_TOOLS/.. so nightly finds our tools.
export OPTHOME="${ONBLD_TOOLS%/onbld}"

# -----------------------------------------------------------------------
# dmake
# -----------------------------------------------------------------------
export DMAKE="$ONBLD_TOOLS/bin/i386/dmake"

# Parallel build jobs (CPUs + 2 is recommended)
export DMAKE_MAX_JOBS=34

# bldenv prepends dirname($MAKE) to PATH; pointing at the onbld dmake
# ensures the correct dmake is found without any extra wrapper.
export MAKE="$ONBLD_TOOLS/bin/i386/dmake"

# -----------------------------------------------------------------------
# Build paths and output
# -----------------------------------------------------------------------
export ROOT="$CODEMGR_WS/proto/root_${MACH}"
export SRC="$CODEMGR_WS/usr/src"
export MULTI_PROTO="no"

# Closed binaries placeholder (not needed for open-source illumos)
export ON_CLOSED_BINS="$CODEMGR_WS/closed"

export ATLOG="$CODEMGR_WS/log"
export LOGFILE="$ATLOG/nightly.log"

export PKGARCHIVE="${CODEMGR_WS}/packages/${MACH}/nightly"
export PKGFMT_OUTPUT='v2'

# Proto area library paths for the linker (what bldenv would normally set).
# ROOT paths come FIRST so source-built libraries take precedence over the
# sysroot stubs (the 32-bit sysroot stubs are empty — no exported symbols).
# ADJUNCT_PROTO follows as a fallback for libraries not yet built from source.
# NOTE: The sysroot 32-bit libc.so.1 has been copied to ROOT/lib so that the
# real libc (with assfail3) is found first even when ROOT is searched first.
# GNUC_ROOT/lib is listed before ADJUNCT_PROTO so that the libstdc++ from the
# illumos-gcc toolchain takes precedence over any older libstdc++ in the sysroot.
export ENVLDLIBS1="-L$ROOT/lib -L$ROOT/usr/lib -L$GNUC_ROOT/lib -L$ADJUNCT_PROTO/lib -L$ADJUNCT_PROTO/usr/lib -L$ADJUNCT_PROTO/usr/lib/mps"
export ENVLDLIBS2=
export ENVLDLIBS3=

#
# On macOS the linker wrapper /opt/onbld/bin/amd64/ld is a Python script that
# by default calls GNU ld (bsros), which does not support Solaris linker flags
# such as -ztype=kmod.  Setting LD_ALTEXEC to the native illumos SGS ld binary
# (ld.sgs, installed alongside the wrapper by the bldtools build) causes the
# wrapper to dispatch to the SGS ld instead.  cw(1) only sets LD_ALTEXEC when
# it is not already in the environment (see cw.c), so this global setting is
# safe: it is used for direct $(LD) calls (e.g. kernel module links) and does
# not interfere with cw-managed compilations.
#
_LD_SGS="$ONBLD_TOOLS/bin/amd64/ld.sgs"
[[ -x "$_LD_SGS" ]] && export LD_ALTEXEC="$_LD_SGS"
unset _LD_SGS

# The SGS ld also uses LD_LIBRARY_PATH for link-time library search.
# Set it so that Makefiles which invoke ld(1) directly (without explicit -L
# flags) can still find the sysroot libraries.  32-bit uses LD_LIBRARY_PATH;
# 64-bit uses LD_LIBRARY_PATH_64.
export LD_LIBRARY_PATH="$ROOT/lib:$ROOT/usr/lib:$ADJUNCT_PROTO/lib:$ADJUNCT_PROTO/usr/lib"
export LD_LIBRARY_PATH_64="$ROOT/lib/amd64:$ROOT/usr/lib/amd64:$ADJUNCT_PROTO/lib/amd64:$ADJUNCT_PROTO/usr/lib/amd64"

# Header search paths: proto area first (has current source tree headers),
# then sysroot via ADJUNCT_PROTO (set in Makefile.master).
export ENVCPPFLAGS1="-I$ROOT/usr/include"
export ENVCPPFLAGS2=
export ENVCPPFLAGS3=
export ENVCPPFLAGS4=

# -----------------------------------------------------------------------
# Version
# -----------------------------------------------------------------------
export VERSION="$(git -C "$CODEMGR_WS" describe --long --all HEAD 2>/dev/null | cut -d/ -f2- || echo 'illumos-macos')"
export BUILDVERSION_EXEC="git describe --all --long --dirty"

# -----------------------------------------------------------------------
# misc
# -----------------------------------------------------------------------
export MAKEFLAGS='k'
export SUNW_NO_UPDATE_NOTIFY='1'
export UT_NO_USAGE_TRACKING='1'

# In the cross-build environment we mix source-compiled libs (from this gate)
# with pre-compiled sysroot libraries.  This causes spurious SGS ld warnings
# about _GLOBAL_OFFSET_TABLE_ size mismatches (GOT layout differs between
# self-compiled and pre-compiled objects).  Disable -zfatal-warnings so these
# are treated as warnings rather than fatal errors.
export ZFATALWARNINGS=

# Skip the CTF-based struct layout check in elfdump: gen_struct_layout requires
# a native libctf which is not available on macOS.  The struct_layout_*.c files
# are pre-verified on Solaris and checked into the tree.
export STRUCT_LAYOUT_CHECK=

# On macOS, the default 'ar' (/usr/bin/ar) produces BSD-format archives.
# GNU ld (illumos-ld) handles both BSD and SVR4 archive formats, so
# macOS's ar is compatible with both native tool builds and cross-builds.
# Do NOT export AR from the environment: dmake gives environment variables
# priority over Makefile assignments, which would prevent tools/sgs/Makefile.com
# from overriding AR to /usr/bin/ar for native host tool builds.

# Disable smatch (not built for macOS host)
export ENABLE_SMATCH=0

# Disable SMB printing (requires CUPS headers)
export ENABLE_SMB_PRINTING=

# Python: use homebrew Python 3.9 which matches Makefile.master's PYTHON3_VERSION=3.9.
# The Apple system Python (/usr/bin/python3) does not generate .pyc bytecode files.
# Do not override PYTHON3_VERSION here; let Makefile.master use its default (3.9).
# Instead, set PYTHON3 directly to the homebrew Python 3.9 binary.
export PYTHON3=/usr/local/bin/python3.9
export BUILDPY2='#'
export BUILDPY3=''
export BUILDPY2TOOLS='#'

# Perl: disable building of perl modules (complex cross-build)
export BUILDPERL32='#'
export BUILDPERL64='#'

export PARENT_WS=''
export PARENT_ROOT="$PARENT_WS/proto/root_$MACH"
export PARENT_TOOLS_ROOT="$PARENT_WS/usr/src/tools/proto/root_${MACH}-nd"
export REF_PROTO_LIST="$PARENT_WS/usr/src/proto_list_${MACH}"

export STAFFER="${LOGNAME:-$(id -un)}"
export MAILTO="${MAILTO:-$STAFFER}"
export BUILD_PROJECT=''

# -----------------------------------------------------------------------
# Core filesystem tool overrides (macOS has these in /bin, not /usr/bin)
# -----------------------------------------------------------------------
# Use ksh93 as the recipe shell.  dmake defaults $(SHELL) to /usr/local/bin/ksh
# on macOS (misc.cc), so no env override is needed.
export SHELL=/usr/local/bin/ksh

export SYMLINK="/bin/ln -s"
export LN=/bin/ln
export MKDIR=/bin/mkdir
export CHMOD=/bin/chmod
export MV="/bin/mv -f"
export RM="/bin/rm -f"
export CP="/bin/cp -f"
export CAT=/bin/cat
# AWK: illumos uses /usr/bin/nawk which doesn't exist on macOS
export AWK=/usr/bin/awk
# ED: macOS has ed at /bin/ed, not /usr/bin/ed
export ED=/bin/ed

# -----------------------------------------------------------------------
# Solaris linker: use the native SGS ld built from usr/src/tools/sgs
# -----------------------------------------------------------------------
# The SGS ld (Software Generation Suite linker) is built natively for
# macOS from usr/src/tools/sgs/ld and installed to:
#   $ONBLD_TOOLS/bin/amd64/ld
# Makefile.master sets:
#   BUILD_LD = $(ONBLD_TOOLS)/bin/$(MACH64)/ld
#   LD = $(BUILD_LD)
#   CW_LINKER = --linker $(LD)
# so cw(1) sets LD_ALTEXEC to the SGS ld path, which GCC's collect2
# picks up as the linker for all Solaris ELF target builds.
# The SGS ld supports all Solaris linker flags natively; no overrides needed.

# SAVEARGS (-Wu,-save_args → -msave-args) was an illumos-specific GCC extension
# removed in GCC 14+.  Clear it so the cross-compiler doesn't choke on it.
export SAVEARGS=

# STACKPROTECT: disable stack protector for cross-build.
# The sysroot 32-bit libc.so.1 does not export __stack_chk_guard or assfail;
# these exist only in the current illumos libc we're building.  Disabling
# stack protection avoids the linker failure for -lssp_ns and the undefined
# references.  Stack protection can be re-enabled once proto libc is built.
export STACKPROTECT=none

# -----------------------------------------------------------------------
# Cross-tools for illumos ELF processing (from binutils cross-toolchain)
# -----------------------------------------------------------------------
_CROSS_BIN=/opt/bsros/toolchain/3.12.0/bin
_CROSS_PREFIX=x86_64-pc-solaris2.11
_MACOS_TOOLS_BIN="$HOME/.illumos-macos-tools/bin"

# Override illumos-specific ELF tools to use cross-toolchain equivalents.
# Use cross-strip, nm, ar, ranlib
# STRIP: use the Solaris cross-strip for ELF cross-compiled binaries.
# Native Mach-O tool binaries use /usr/bin/strip via Makefile.native's
# Darwin_STRIP_STABS override, so $(STRIP) is never called on Mach-O files.
export STRIP="$_CROSS_BIN/${_CROSS_PREFIX}-strip"
export NM="$_CROSS_BIN/${_CROSS_PREFIX}-nm"
# AR is intentionally NOT overridden here.  Using the Solaris cross-ar
# creates GNU-format archives that macOS's linker cannot read (for native
# tool builds), while macOS's /usr/bin/ar creates BSD-format archives that
# GNU ld can read perfectly well for ELF cross-compilation archives too.
# Let the build use the default ar from PATH (/usr/bin/ar on macOS).
export RANLIB="/usr/bin/ranlib"
# ELFDUMP is only used for checks, not production build; stub it
export ELFDUMP="true"
# Use dtrace wrapper that creates empty ELF stubs (macOS dtrace lacks -G -32 support)
export DTRACE="$_MACOS_TOOLS_BIN/dtrace -xnolibs"
# genassym.c requires Solaris kernel headers; cross-compile it to assembly and
# parse the printf/puts arguments to extract the required constants.
# Make variables are escaped so they expand at recipe time, not in this shell.
export GENASSYM_CMD="python3 \$(SRC)/tools/scripts/cross_genassym.py \
    $GNUC_ROOT/bin/x86_64-pc-solaris2.11-gcc \$(MACH) \$(GENASSYM_C) \
    -I\$(LIBCBASE)/inc -I\$(LIBCDIR)/inc -D__EXTENSIONS__ -o \$@"

# -----------------------------------------------------------------------
# PATH
# -----------------------------------------------------------------------
# BUILD_OS is referenced in Makefile.master as $(shell uname -s) which does not
# work in dmake. Export it from the environment so dmake sees the correct value.
export BUILD_OS="$(uname -s)"

export PATH="$_MACOS_TOOLS_BIN:$GNUC_ROOT/bin:/opt/bsros/toolchain/3.12.0/bin:$ONBLD_TOOLS/bin/$MACH:$ONBLD_TOOLS/bin:/usr/local/bin:/usr/bin:/bin:/usr/sbin:/sbin"
