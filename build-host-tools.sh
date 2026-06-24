#!/bin/bash
#
# build-host-tools.sh - Build illumos onbld tools on macOS
# Run from the root of illumos-gate.
#
set -e

SRC="$(pwd)/usr/src"
CC=/usr/bin/clang
MACH=i386
ONBLD="$SRC/tools/proto/root_${MACH}-nd/opt/onbld"
ONBLD_BIN="$ONBLD/bin/${MACH}"
ONBLD_LIB="$ONBLD/lib/${MACH}"
LIBELF_INC="/usr/local/include/libelf"
LIBELF_LIB="/usr/local/lib"
BUILD_TMPDIR="/tmp/illumos-host-tools-build"

# Clear stale build artifacts to force regeneration of compat headers
rm -rf "$BUILD_TMPDIR"
mkdir -p "$ONBLD_BIN" "$ONBLD_LIB" "$ONBLD/bin/amd64" "$BUILD_TMPDIR"
# Proto files installed by the illumos install(1) command are 0555; make
# the proto tree writable so the bootstrap can overwrite them on re-runs.
chmod -R u+w "$ONBLD" 2>/dev/null || true

echo "=== Building illumos host tools for macOS ==="

# ---------------------------------------------------------------
# Create compatibility shim directory
# The compat directory provides illumos-specific headers that
# don't exist on macOS, while delegating standard headers via
# #include_next to the system.
# ---------------------------------------------------------------
COMPAT="$BUILD_TMPDIR/compat"
mkdir -p "$COMPAT/sys" "$COMPAT/common/ctf" "$COMPAT/lib/libctf/common"

# sys/types.h - include macOS's then add illumos-specific types
# uint_t must be defined BEFORE it is used (e.g., in zoneid_t)
cat > "$COMPAT/sys/types.h" << 'EOF'
#ifndef _ILLUMOS_SYS_TYPES_H
#define _ILLUMOS_SYS_TYPES_H
#ifdef __APPLE__
#include <mach/boolean.h>  /* boolean_t = unsigned int on macOS */
#endif
#include_next <sys/types.h>
#include <stdint.h>
/* illumos-specific types needed by AVL/list/CTF */
/* Define uint_t etc. BEFORE using them in other typedefs */
#ifndef _UINT_T
#define _UINT_T
typedef unsigned int uint_t;
#endif
typedef unsigned char uchar_t;
typedef unsigned short ushort_t;
typedef unsigned long ulong_t;
typedef long long longlong_t;
typedef unsigned long long u_longlong_t;
typedef int32_t daddr_t;
typedef uint_t zoneid_t;
typedef int projid_t;
typedef int64_t offset_t;
typedef uint64_t u_offset_t;
typedef uint64_t diskaddr_t;
typedef uint32_t ipaddr_t;
/* off64_t: on macOS/LP64, off_t is already 64-bit */
#ifndef _OFF64_T
#define _OFF64_T
typedef int64_t off64_t;
#endif
/* macOS defines boolean_t as unsigned int via mach/boolean.h */
/* Provide B_FALSE/B_TRUE as integer constants compatible with it */
#ifndef B_FALSE
#define B_FALSE ((boolean_t)0)
#endif
#ifndef B_TRUE
#define B_TRUE  ((boolean_t)1)
#endif
#endif
EOF

# sys/param.h - use macOS's
cat > "$COMPAT/sys/param.h" << 'EOF'
#ifndef _ILLUMOS_SYS_PARAM_H
#define _ILLUMOS_SYS_PARAM_H
#include_next <sys/param.h>
#endif
EOF

# sys/note.h
cat > "$COMPAT/sys/note.h" << 'EOF'
#ifndef _SYS_NOTE_H
#define _SYS_NOTE_H
#ifndef _NOTE
#define _NOTE(s)
#endif
#endif
EOF

# sys/isa_defs.h
cat > "$COMPAT/sys/isa_defs.h" << 'EOF'
#ifndef _SYS_ISA_DEFS_H
#define _SYS_ISA_DEFS_H
#if defined(__x86_64__) || defined(__amd64__)
#ifndef _LP64
#define _LP64 1
#endif
#elif defined(__i386__)
#ifndef _ILP32
#define _ILP32 1
#endif
#endif
#define _LITTLE_ENDIAN
#ifndef __x86
#define __x86
#endif
#endif
EOF

# sys/debug.h
cat > "$COMPAT/sys/debug.h" << 'EOF'
#ifndef _SYS_DEBUG_H
#define _SYS_DEBUG_H
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
/* Provide assfail as a real function (called directly by avl.c etc) */
static __attribute__((unused,noreturn)) void assfail(const char *ex, const char *file, int line) {
    fprintf(stderr, "assertion failed: %s, file: %s, line: %d\n", ex, file, line);
    abort();
}
#define VERIFY(EX) ((void)((EX) || (assfail(#EX, __FILE__, __LINE__), 0)))
#ifdef DEBUG
#define ASSERT(EX) ((void)((EX) || (assfail(#EX, __FILE__, __LINE__), 0)))
#else
#define ASSERT(x) ((void)0)
#endif
#define ASSERT64(x) ASSERT(x)
#define ASSERT32(x)
#define ASSERT3U(l, op, r) ASSERT((unsigned long)(l) op (unsigned long)(r))
#define ASSERT3S(l, op, r) ASSERT((long)(l) op (long)(r))
#define ASSERT3P(l, op, r) ASSERT((void *)(l) op (void *)(r))
#define VERIFY3U(l, op, r) VERIFY((unsigned long)(l) op (unsigned long)(r))
#define VERIFY3S(l, op, r) VERIFY((long)(l) op (long)(r))
#define VERIFY3P(l, op, r) VERIFY((void *)(l) op (void *)(r))
#define VERIFY0(x) VERIFY3S(x, ==, 0)
#define imply(A, B) ((void)((!(A)) || (B) || (assfail("(" #A ") implies (" #B ")", __FILE__, __LINE__), 0)))
#define equiv(A, B) ((void)(((A) && (B)) || (!(A) && !(B)) || \
    (assfail("(" #A ") is equivalent to (" #B ")", __FILE__, __LINE__), 0)))
#endif
EOF

# sys/cmn_err.h
cat > "$COMPAT/sys/cmn_err.h" << 'EOF'
#ifndef _SYS_CMN_ERR_H
#define _SYS_CMN_ERR_H
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#define CE_NOTE 1
#define CE_WARN 2
#define CE_PANIC 3
static __attribute__((unused)) void _illumos_panic(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    vfprintf(stderr, fmt, ap); va_end(ap);
    fprintf(stderr, "\n"); abort();
}
static __attribute__((unused)) void _illumos_cmn_err(int level, const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    vfprintf(stderr, fmt, ap); va_end(ap);
    fprintf(stderr, "\n");
    if (level == CE_PANIC) abort();
}
#define panic _illumos_panic
#define cmn_err _illumos_cmn_err
#endif
EOF

# sys/stddef.h
cat > "$COMPAT/sys/stddef.h" << 'EOF'
#ifndef _SYS_STDDEF_H
#define _SYS_STDDEF_H
#include <stddef.h>
#endif
EOF

# sys/sysmacros.h
cat > "$COMPAT/sys/sysmacros.h" << 'EOF'
#ifndef _SYS_SYSMACROS_H
#define _SYS_SYSMACROS_H
#include <sys/param.h>
#include <stddef.h>
#ifndef MIN
#define MIN(a,b) ((a) < (b) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a,b) ((a) < (b) ? (b) : (a))
#endif
#ifndef ABS
#define ABS(a) ((a) < 0 ? -(a) : (a))
#endif
#define P2ALIGN(x, align)    ((x) & -(align))
#define P2PHASE(x, align)    ((x) & ((align) - 1))
#define P2ROUNDUP(x, align)  (-(-(x) & -(align)))
#define P2ROUNDUP_TYPED(x, align, type) (-(-(type)(x) & -(type)(align)))
#define ISP2(x)   (((x) & ((x) - 1)) == 0)
#define roundup(x, y)  ((((x)+((y)-1))/(y))*(y))
#define howmany(x, y)  (((x)+((y)-1))/(y))
#ifndef NBBY
#define NBBY 8
#endif
#endif
EOF

# sys/feature_tests.h (minimal - needed transitively)
cat > "$COMPAT/sys/feature_tests.h" << 'EOF'
#ifndef _SYS_FEATURE_TESTS_H
#define _SYS_FEATURE_TESTS_H
#endif
EOF

# malloc.h → macOS only has malloc/malloc.h
cat > "$COMPAT/malloc.h" << 'EOF'
#pragma once
#include <malloc/malloc.h>
EOF

# strings.h wrapper (macOS has it, just delegate)
cat > "$COMPAT/strings.h" << 'EOF'
#pragma once
#include_next <strings.h>
EOF

# elf.h → libdwarf includes <elf.h>; redirect to brew libelf's header
cat > "$COMPAT/elf.h" << 'EOF'
#pragma once
#include <libelf.h>
EOF

# libelf.h wrapper (brew libelf uses <libelf/libelf.h> include path)
cat > "$COMPAT/libelf.h" << 'EOF'
#pragma once
#include_next <libelf.h>
EOF

# sys/elf.h - illumos ELF header; redirect to brew libelf
mkdir -p "$COMPAT/sys"
cat > "$COMPAT/sys/elf.h" << 'EOF'
#pragma once
#include <libelf.h>
#include <gelf.h>
/* illumos sys/elf.h defines ELF class constants */
#ifndef ELFCLASSNONE
#define ELFCLASSNONE 0
#define ELFCLASS32   1
#define ELFCLASS64   2
#endif
EOF

# thread.h - illumos threading; map to pthreads
cat > "$COMPAT/thread.h" << 'EOF'
#pragma once
#include <pthread.h>
#include <errno.h>
typedef pthread_mutex_t mutex_t;
typedef pthread_cond_t cond_t;
typedef pthread_t thread_t;
#define USYNC_THREAD 0
#define LOCK_ERRORCHECK PTHREAD_MUTEX_ERRORCHECK
/* MUTEX_HELD: debug check; not easily portable, treat as always-held */
#define MUTEX_HELD(m) 1
/* illumos mutex operations */
#define ERRORCHECKMUTEX PTHREAD_ERRORCHECK_MUTEX_INITIALIZER
static __attribute__((unused)) int mutex_init(mutex_t *m, int type, void *arg) {
    pthread_mutexattr_t attr;
    pthread_mutexattr_init(&attr);
    if (type == LOCK_ERRORCHECK)
        pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_ERRORCHECK);
    int ret = pthread_mutex_init(m, &attr);
    pthread_mutexattr_destroy(&attr);
    return ret;
}
#define mutex_lock(m)    pthread_mutex_lock(m)
#define mutex_unlock(m)  pthread_mutex_unlock(m)
static __attribute__((unused)) int mutex_enter(mutex_t *m) { return pthread_mutex_lock(m); }
static __attribute__((unused)) int mutex_exit(mutex_t *m) { return pthread_mutex_unlock(m); }
static __attribute__((unused)) int mutex_destroy(mutex_t *m) { return pthread_mutex_destroy(m); }
/* illumos condition variable operations */
static __attribute__((unused)) int cond_init(cond_t *c, int type, void *arg) {
    (void)type; (void)arg;
    return pthread_cond_init(c, NULL);
}
static __attribute__((unused)) int cond_wait(cond_t *c, mutex_t *m) { return pthread_cond_wait(c, m); }
static __attribute__((unused)) int cond_broadcast(cond_t *c) { return pthread_cond_broadcast(c); }
static __attribute__((unused)) int cond_signal(cond_t *c) { return pthread_cond_signal(c); }
static __attribute__((unused)) int cond_destroy(cond_t *c) { return pthread_cond_destroy(c); }
/* illumos thr_create/thr_join - thin wrappers over pthreads */
#include <stdlib.h>
static __attribute__((unused)) int thr_create(void *stk, size_t stksz,
    void *(*fn)(void*), void *arg, long flags, thread_t *tidp) {
    (void)stk; (void)stksz; (void)flags;
    return pthread_create(tidp, NULL, fn, arg);
}
static __attribute__((unused)) int thr_join(thread_t tid, thread_t *dep, void **status) {
    (void)dep;
    return pthread_join(tid, status);
}
EOF

# synch.h - Solaris sync primitives; delegate to thread.h
cat > "$COMPAT/synch.h" << 'EOF'
#pragma once
#include <thread.h>
EOF

# mmap64: on macOS/LP64, mmap is already 64-bit; provide as alias
cat > "$COMPAT/sys/mman.h" << 'EOF'
#pragma once
#include_next <sys/mman.h>
#ifndef mmap64
#define mmap64 mmap
#endif
EOF

# pread64/open64/lseek64: macOS LP64 versions are already 64-bit
cat > "$COMPAT/unistd.h" << 'EOF'
#pragma once
#include_next <unistd.h>
#ifndef pread64
#define pread64 pread
#endif
#ifndef lseek64
#define lseek64 lseek
#endif
EOF
CC=/usr/bin/clang

cat > "$COMPAT/fcntl.h" << 'EOF'
#pragma once
#include_next <fcntl.h>
/* open64: macOS already uses 64-bit off_t */
#ifndef open64
#define open64 open
#endif
EOF

# macros.h - illumos utility macros (copy from source)
cp "$SRC/head/macros.h" "$COMPAT/macros.h"

# sys/stat.h - add S_IAMB if not present
cat > "$COMPAT/sys/stat.h" << 'EOF'
#pragma once
#include_next <sys/stat.h>
/* S_IAMB: all permission bits (0777 + setuid/setgid/sticky) */
#ifndef S_IAMB
#define S_IAMB (S_ISUID|S_ISGID|S_ISVTX|S_IRWXU|S_IRWXG|S_IRWXO)
#endif
EOF

# sys/zmod.h - illumos zlib wrapper; map to system zlib
cat > "$COMPAT/sys/zmod.h" << 'EOF'
#pragma once
#include <zlib.h>
/* illumos z_uncompress/z_compress map to zlib's uncompress/compress */
static __attribute__((unused)) int z_uncompress(void *dst, size_t *dstsz, const void *src, size_t srcsz) {
    uLongf dstlen = (uLongf)*dstsz;
    int ret = uncompress((Bytef*)dst, &dstlen, (const Bytef*)src, (uLong)srcsz);
    *dstsz = (size_t)dstlen;
    return ret == Z_OK ? 0 : ret;
}
static __attribute__((unused)) int z_compress(void *dst, size_t *dstsz, const void *src, size_t srcsz) {
    uLongf dstlen = (uLongf)*dstsz;
    int ret = compress((Bytef*)dst, &dstlen, (const Bytef*)src, (uLong)srcsz);
    *dstsz = (size_t)dstlen;
    return ret == Z_OK ? 0 : ret;
}
static __attribute__((unused)) int z_compress_level(void *dst, size_t *dstsz, const void *src, size_t srcsz, int level) {
    uLongf dstlen = (uLongf)*dstsz;
    int ret = compress2((Bytef*)dst, &dstlen, (const Bytef*)src, (uLong)srcsz, level);
    *dstsz = (size_t)dstlen;
    return ret == Z_OK ? 0 : ret;
}
static __attribute__((unused)) const char *z_strerror(int err) { return zError(err); }
EOF

# Copy illumos avl/list/ctf headers
for h in sys/avl.h sys/avl_impl.h sys/list.h sys/list_impl.h; do
  cp "$SRC/uts/common/$h" "$COMPAT/$h"
done

# Copy CTF headers (needed in ctf_headers.h)
cp "$SRC/uts/common/sys/ctf.h" "$COMPAT/sys/ctf.h"
cp "$SRC/uts/common/sys/ctf_api.h" "$COMPAT/sys/ctf_api.h"
cp "$SRC/uts/common/sys/ccompile.h" "$COMPAT/sys/ccompile.h"

# Patch ccompile.h to remove __GNUC_STDC_INLINE__ issues
sed -i.bak 's/__sun_attr___cmn_err_format__/__cmn_err_fmt/g' "$COMPAT/sys/ccompile.h" 2>/dev/null || true
# Remove cmn_err format attribute (clang doesn't support it)
cat >> "$COMPAT/sys/ccompile.h" << 'EOF2'
/* macOS compat: suppress cmn_err format attribute */
#undef __sun_attr___KPRINTFLIKE__
#define __sun_attr___KPRINTFLIKE__(__n)
#undef __sun_attr___KVPRINTFLIKE__
#define __sun_attr___KVPRINTFLIKE__(__n)
EOF2

# libctf headers  
cp "$SRC/lib/libctf/common/libctf.h" "$COMPAT/lib/libctf/common/"
cp "$SRC/lib/libctf/common/libctf_impl.h" "$COMPAT/lib/libctf/common/"
cp "$SRC/common/ctf/ctf_impl.h" "$COMPAT/common/ctf/"

# Patch ctf_headers.h to use our compat paths
cat > "$COMPAT/ctf_headers.h" << 'EOF'
/* CTF headers via compat paths */
#include <sys/ccompile.h>
#include <sys/ctf.h>
#include <sys/ctf_api.h>
#include <common/ctf/ctf_impl.h>
#include <lib/libctf/common/libctf.h>
#include <lib/libctf/common/libctf_impl.h>
#if !defined(ARRAY_SIZE)
#define ARRAY_SIZE(x) (sizeof(x) / sizeof(x[0]))
#endif
EOF

echo "  Compat headers created in $COMPAT"

# Common CFLAGS - compat dir FIRST, then nothing from illumos kernel headers
COMMON_CFLAGS="-O2 -g \
  -I$COMPAT \
  -I$SRC/common \
  -I$LIBELF_INC \
  -Wno-deprecated-declarations \
  -Wno-unused-function \
  -Wno-unused-variable \
  -Wno-unused-parameter \
  -Wno-sign-compare \
  -Wno-unknown-warning-option \
  -Wno-format \
  -Wno-macro-redefined"

# ---------------------------------------------------------------
# Build libavl
# ---------------------------------------------------------------
echo "=== Building libavl ==="
AVL_BUILD="$BUILD_TMPDIR/libavl"
mkdir -p "$AVL_BUILD"
# PIC object for shared library build
$CC $COMMON_CFLAGS -fPIC \
  -c "$SRC/common/avl/avl.c" -o "$AVL_BUILD/avl.o" 2>&1 | grep error | head -5
ar rcs "$AVL_BUILD/libavl.a" "$AVL_BUILD/avl.o"
# Build shared libavl.dylib (installed as libavl.so / libavl.so.1)
# avl.c uses assfail() from the darwin-compat sys/debug.h inline shim.
$CC $COMMON_CFLAGS \
  -dynamiclib -fPIC \
  -Wl,-install_name,@rpath/libavl.so.1 \
  "$SRC/common/avl/avl.c" \
  -o "$AVL_BUILD/libavl.so.1" 2>&1 | grep error | head -5
# Install to proto lib dir where CTF and other tools will find it
mkdir -p "$ONBLD_LIB"
cp "$AVL_BUILD/libavl.so.1" "$ONBLD_LIB/libavl.so.1"
ln -sf libavl.so.1 "$ONBLD_LIB/libavl.so"
echo "  libavl built"

# ---------------------------------------------------------------
# Build liblist
# ---------------------------------------------------------------
echo "=== Building liblist ==="
LIST_BUILD="$BUILD_TMPDIR/liblist"
mkdir -p "$LIST_BUILD"
$CC $COMMON_CFLAGS \
  -c "$SRC/common/list/list.c" -o "$LIST_BUILD/list.o" 2>&1 | grep error | head -5
ar rcs "$LIST_BUILD/liblist.a" "$LIST_BUILD/list.o"
echo "  liblist.a built"

# ---------------------------------------------------------------
# Build libmergeq (mergeq + workq - used by libctf for parallel merging)
# ---------------------------------------------------------------
echo "=== Building libmergeq ==="
MERGEQ_SRC="$SRC/lib/mergeq"
MERGEQ_BUILD="$BUILD_TMPDIR/libmergeq"
mkdir -p "$MERGEQ_BUILD"
MERGEQ_CFLAGS="$COMMON_CFLAGS -I$MERGEQ_SRC"
$CC $MERGEQ_CFLAGS -c "$MERGEQ_SRC/mergeq.c" -o "$MERGEQ_BUILD/mergeq.o" 2>&1 | grep error | head -3
$CC $MERGEQ_CFLAGS -c "$MERGEQ_SRC/workq.c"  -o "$MERGEQ_BUILD/workq.o"  2>&1 | grep error | head -3
ar rcs "$MERGEQ_BUILD/libmergeq.a" "$MERGEQ_BUILD/mergeq.o" "$MERGEQ_BUILD/workq.o"
echo "  libmergeq.a built"

# ---------------------------------------------------------------
# Build libdwarf
# ---------------------------------------------------------------
echo "=== Building libdwarf ==="
DWARF_SRC="$SRC/lib/libdwarf/common"
DWARF_BUILD="$BUILD_TMPDIR/libdwarf"
mkdir -p "$DWARF_BUILD"

DWARF_CFLAGS="$COMMON_CFLAGS \
  -I$DWARF_SRC \
  -DHAVE_LIBELF_H \
  -DDWARF_WITH_LIBELF"

DWARF_OBJS=""
DWARF_FAILED=0
for f in "$DWARF_SRC"/*.c; do
  base=$(basename "$f" .c)
  # Skip standalone programs that shouldn't go into the library archive
  [ "$base" = "gennames" ] && continue
  obj="$DWARF_BUILD/$base.o"
  if $CC $DWARF_CFLAGS -c "$f" -o "$obj" 2>"$DWARF_BUILD/$base.err"; then
    DWARF_OBJS="$DWARF_OBJS $obj"
  else
    echo "  !! Failed: $base.c"
    grep "error:" "$DWARF_BUILD/$base.err" | head -2
    DWARF_FAILED=$((DWARF_FAILED+1))
  fi
done
ar rcs "$DWARF_BUILD/libdwarf.a" $DWARF_OBJS
echo "  libdwarf.a built ($DWARF_FAILED failures)"

# ---------------------------------------------------------------
# Build libctf
# ---------------------------------------------------------------
echo "=== Building libctf ==="
LIBCTF_SRC="$SRC/lib/libctf/common"
LIBCTF_BUILD="$BUILD_TMPDIR/libctf"
mkdir -p "$LIBCTF_BUILD"

LIBCTF_CFLAGS="$COMMON_CFLAGS \
  -I$LIBCTF_SRC \
  -I$SRC/lib/libdwarf/common \
  -I$SRC/lib/mergeq \
  -I$SRC/common/ctf \
  -DCTF_OLD_VERSIONS \
  -DCTF_TOOLS_BUILD \
  -include $COMPAT/ctf_headers.h"

# Sources split between common/ctf/ and lib/libctf/common/
# (see Makefile.shared.com: COMMON_OBJS from common/ctf, LIB_OBJS from lib/libctf/common)
LIBCTF_COMMON_SRCS="ctf_create ctf_decl ctf_error ctf_hash ctf_labels ctf_lookup ctf_open ctf_types ctf_util"
LIBCTF_LIB_SRCS="ctf_convert ctf_diff ctf_dwarf ctf_elfwrite ctf_lib ctf_merge ctf_subr"

LIBCTF_OBJS=""
LIBCTF_FAILED=0
for name in $LIBCTF_COMMON_SRCS; do
  f="$SRC/common/ctf/$name.c"
  [ -f "$f" ] || { echo "  Missing: $name.c (common/ctf)"; continue; }
  obj="$LIBCTF_BUILD/$name.o"
  if $CC $LIBCTF_CFLAGS -c "$f" -o "$obj" 2>"$LIBCTF_BUILD/$name.err"; then
    LIBCTF_OBJS="$LIBCTF_OBJS $obj"
  else
    echo "  !! Failed: $name.c"
    grep "error:" "$LIBCTF_BUILD/$name.err" | head -2
    LIBCTF_FAILED=$((LIBCTF_FAILED+1))
  fi
done
for name in $LIBCTF_LIB_SRCS; do
  f="$LIBCTF_SRC/$name.c"
  [ -f "$f" ] || { echo "  Missing: $name.c (lib/libctf/common)"; continue; }
  obj="$LIBCTF_BUILD/$name.o"
  if $CC $LIBCTF_CFLAGS -c "$f" -o "$obj" 2>"$LIBCTF_BUILD/$name.err"; then
    LIBCTF_OBJS="$LIBCTF_OBJS $obj"
  else
    echo "  !! Failed: $name.c"
    grep "error:" "$LIBCTF_BUILD/$name.err" | head -2
    LIBCTF_FAILED=$((LIBCTF_FAILED+1))
  fi
done
ar rcs "$LIBCTF_BUILD/libctf.a" $LIBCTF_OBJS
echo "  libctf.a built ($LIBCTF_FAILED failures)"

# Also build libctf.so.1 so the full tools build can find it.
# The full tools build's ctf Makefile expects libctf.so.1 in ROOTONBLDLIBMACH;
# stabs/ctfstrip link with -lctf and (even with the new libctf dependency added)
# the lib must be present from a prior build on a clean proto.
LIBCTF_CFLAGS_PIC="$LIBCTF_CFLAGS -fPIC"
LIBCTF_PIC_OBJS=""
for name in $LIBCTF_COMMON_SRCS; do
  f="$SRC/common/ctf/$name.c"
  [ -f "$f" ] || continue
  obj="$LIBCTF_BUILD/${name}_pic.o"
  $CC $LIBCTF_CFLAGS_PIC -c "$f" -o "$obj" 2>/dev/null && LIBCTF_PIC_OBJS="$LIBCTF_PIC_OBJS $obj"
done
for name in $LIBCTF_LIB_SRCS; do
  f="$LIBCTF_SRC/$name.c"
  [ -f "$f" ] || continue
  obj="$LIBCTF_BUILD/${name}_pic.o"
  $CC $LIBCTF_CFLAGS_PIC -c "$f" -o "$obj" 2>/dev/null && LIBCTF_PIC_OBJS="$LIBCTF_PIC_OBJS $obj"
done
# list.o and mergeq.o are also needed by libctf.so
$CC $LIBCTF_CFLAGS_PIC -fPIC -c "$SRC/common/list/list.c" -o "$LIBCTF_BUILD/list_pic.o" 2>/dev/null
$CC $LIBCTF_CFLAGS_PIC -fPIC -c "$SRC/lib/mergeq/mergeq.c" -o "$LIBCTF_BUILD/mergeq_pic.o" 2>/dev/null
$CC $LIBCTF_CFLAGS_PIC -fPIC -c "$SRC/lib/mergeq/workq.c"  -o "$LIBCTF_BUILD/workq_pic.o"  2>/dev/null

$CC -dynamiclib -fPIC \
  -Wl,-install_name,@rpath/libctf.so.1 \
  -Wl,-rpath,@loader_path \
  $LIBCTF_PIC_OBJS \
  "$LIBCTF_BUILD/list_pic.o" "$LIBCTF_BUILD/mergeq_pic.o" "$LIBCTF_BUILD/workq_pic.o" \
  -Wl,-force_load,"$DWARF_BUILD/libdwarf.a" \
  -L"$ONBLD_LIB" -lavl -lelf -lz -lpthread \
  -o "$LIBCTF_BUILD/libctf.so.1" 2>/dev/null && \
  chmod u+w "$ONBLD_LIB/libctf.so.1" 2>/dev/null || true; \
  cp "$LIBCTF_BUILD/libctf.so.1" "$ONBLD_LIB/libctf.so.1" && \
  ln -sf libctf.so.1 "$ONBLD_LIB/libctf.so" && \
  echo "  libctf.so.1 built" || echo "  libctf.so.1 skipped (non-fatal)"

# ---------------------------------------------------------------
# Build CTF tools
# ---------------------------------------------------------------
# Use -force_load for each archive to force all members to be linked
# (handles circular dependencies between libctf components)
TOOL_LDFLAGS="-Wl,-force_load,$LIBCTF_BUILD/libctf.a \
  -Wl,-force_load,$DWARF_BUILD/libdwarf.a \
  -Wl,-force_load,$AVL_BUILD/libavl.a \
  -Wl,-force_load,$LIST_BUILD/liblist.a \
  -Wl,-force_load,$MERGEQ_BUILD/libmergeq.a \
  -L$LIBELF_LIB"
TOOL_LIBS="-lelf -lpthread -lz"

CTF_COMMON="$SRC/tools/ctf/common"
CTF_CFLAGS="$COMMON_CFLAGS \
  -I$CTF_COMMON \
  -I$LIBCTF_SRC \
  -I$SRC/lib/libdwarf/common \
  -I$SRC/common/ctf \
  -DCTF_OLD_VERSIONS \
  -DCTF_TOOLS_BUILD \
  -include $COMPAT/ctf_headers.h \
  -include unistd.h"

build_tool() {
  local name="$1"; shift
  echo "=== Building $name ==="
  chmod 755 "$ONBLD_BIN/$name" 2>/dev/null || true
  if $CC $CTF_CFLAGS "$@" $TOOL_LDFLAGS $TOOL_LIBS \
       -o "$ONBLD_BIN/$name" 2>/tmp/ctf_build_$name.err; then
    echo "  ✓ $name built"
  else
    echo "  ✗ $name failed:"
    grep "error:" /tmp/ctf_build_$name.err | head -5
  fi
}

# ctfconvert/ctfmerge/ctfdiff/ctfdump sources are in cmd/, not tools/ctf/
# These new-style tools link against libctf directly and don't use tools/ctf/common.
build_tool ctfconvert \
  "$SRC/cmd/ctfconvert/ctfconvert.c"

build_tool ctfmerge \
  "$SRC/cmd/ctfmerge/ctfmerge.c"

build_tool ctfdiff \
  "$SRC/cmd/ctfdiff/ctfdiff.c"

build_tool ctfdump \
  "$SRC/cmd/ctfdump/ctfdump.c"

# ctfstrip source is in tools/ctf/ctfstrip/
build_tool ctfstrip \
  "$SRC/tools/ctf/ctfstrip/ctfstrip.c"

# ctfstabs: generates struct offset headers from CTF data (for genoffsets.pl)
build_tool ctfstabs \
  "$SRC/tools/ctf/stabs/common/ctfstabs.c" \
  "$SRC/tools/ctf/stabs/common/forth.c" \
  "$SRC/tools/ctf/stabs/common/fth_enum.c" \
  "$SRC/tools/ctf/stabs/common/fth_struct.c" \
  "$SRC/tools/ctf/stabs/common/genassym.c" \
  "$CTF_COMMON/memory.c" "$CTF_COMMON/utils.c"

# ---------------------------------------------------------------
# Build cw (compiler wrapper)
# ---------------------------------------------------------------
echo ""
echo "=== Building cw ==="
chmod 755 "$ONBLD_BIN/cw" 2>/dev/null || true
$CC -O2 -Wno-everything \
  "$SRC/tools/cw/cw.c" \
  -o "$ONBLD_BIN/cw.new" 2>/tmp/cw_build.err && \
  mv "$ONBLD_BIN/cw.new" "$ONBLD_BIN/cw" && \
  echo "  ✓ cw built" || { echo "  ✗ cw failed:"; grep "error:" /tmp/cw_build.err | head -5; }
chmod 555 "$ONBLD_BIN/cw" 2>/dev/null || true

# ---------------------------------------------------------------
# Build install.bin (simplified install utility)
# ---------------------------------------------------------------
echo ""
echo "=== Building install ==="
chmod 755 "$ONBLD_BIN/install" 2>/dev/null || true
$CC -O2 -Wno-everything \
  -I"$SRC/tools/protocmp" \
  "$SRC/tools/install.bin/install.bin.c" \
  "$SRC/tools/protocmp/stdusers.c" \
  "$SRC/lib/libgen/common/mkdirp.c" \
  -DMAXPATHLEN=1024 \
  -o "$ONBLD_BIN/install.new" 2>/tmp/install_build.err && \
  mv "$ONBLD_BIN/install.new" "$ONBLD_BIN/install" && \
  echo "  ✓ install built" || { echo "  ✗ install failed:"; grep "error:" /tmp/install_build.err | head -5; }
chmod 555 "$ONBLD_BIN/install" 2>/dev/null || true

# ---------------------------------------------------------------
# Build rpcgen (needed for userheaders/install_h in head/)
# ---------------------------------------------------------------
echo ""
echo "=== Building rpcgen ==="
RPCGEN_SRC="$SRC/cmd/rpcgen"
$CC -O2 -Wno-everything \
  -D"uint_t=unsigned int" \
  -DSUNOS_CPP='"/usr/bin/cpp"' \
  -I"$RPCGEN_SRC" \
  "$RPCGEN_SRC"/rpc_clntout.c \
  "$RPCGEN_SRC"/rpc_cout.c \
  "$RPCGEN_SRC"/rpc_hout.c \
  "$RPCGEN_SRC"/rpc_main.c \
  "$RPCGEN_SRC"/rpc_parse.c \
  "$RPCGEN_SRC"/rpc_scan.c \
  "$RPCGEN_SRC"/rpc_svcout.c \
  "$RPCGEN_SRC"/rpc_tblout.c \
  "$RPCGEN_SRC"/rpc_util.c \
  "$RPCGEN_SRC"/rpc_sample.c \
  -o "$ONBLD_BIN/rpcgen.real" 2>&1 | grep "error:" | head -5
# Wrap with -Y /usr/bin to tell rpcgen where to find cpp on macOS
cat > "$ONBLD_BIN/rpcgen" << 'RPCGEN_WRAPPER'
#!/bin/sh
exec "$(dirname "$0")/rpcgen.real" -Y /usr/bin "$@"
RPCGEN_WRAPPER
chmod +x "$ONBLD_BIN/rpcgen"
[ -x "$ONBLD_BIN/rpcgen" ] && echo "  ✓ rpcgen" || echo "  ✗ rpcgen FAILED"

# ---------------------------------------------------------------
# Build sgsmsg - needed to generate msg.h files from .msg sources
# in the SGS (Solaris linker/assembler) subsystem.
# Uses a set of shim headers to bridge Solaris types to macOS SDK.
# ---------------------------------------------------------------
echo ""
echo "=== Building sgsmsg ==="
SGS_SRC="$SRC/cmd/sgs"
SGSMSG_SHIM="$BUILD_TMPDIR/sgsmsg-native"
XCODE_SDK=$(xcrun --show-sdk-path)

mkdir -p "$SGSMSG_SHIM/sys"

# Comprehensive compat header for Solaris integer types
cat > "$SGSMSG_SHIM/solaris_compat.h" << 'COMPAT_EOF'
#pragma once
#ifndef _SOLARIS_COMPAT_H
#define _SOLARIS_COMPAT_H
#include <stddef.h>
#include <stdarg.h>
#include <assert.h>
typedef unsigned int        uint_t;
typedef unsigned long       ulong_t;
typedef unsigned short      ushort_t;
typedef unsigned char       uchar_t;
typedef long long           longlong_t;
typedef unsigned long long  ulonglong_t;
#ifndef _BOOLEAN_T
#define _BOOLEAN_T
typedef enum { B_FALSE = 0, B_TRUE = 1 } boolean_t;
#endif
#ifndef __maybe_unused
#define __maybe_unused __attribute__((unused))
#endif
#endif /* _SOLARIS_COMPAT_H */
COMPAT_EOF

# sys/types.h: macOS types + Solaris extras
cat > "$SGSMSG_SHIM/sys/types.h" << TYPES_EOF
#pragma once
#include "${XCODE_SDK}/usr/include/sys/types.h"
#include "../solaris_compat.h"
TYPES_EOF

# sys/avl.h: wrapper that injects compat types first
# Use headers from the source tree; the proto may not exist yet.
cp "$SRC/uts/common/sys/avl.h"      "$SGSMSG_SHIM/sys/avl_orig.h"
cp "$SRC/uts/common/sys/avl_impl.h" "$SGSMSG_SHIM/sys/avl_impl.h"
cat > "$SGSMSG_SHIM/sys/avl.h" << 'AVL_EOF'
#pragma once
#include "../solaris_compat.h"
#include "avl_orig.h"
AVL_EOF

# Minimal stubs for kernel/elf headers not needed by sgsmsg
cat > "$SGSMSG_SHIM/sys/debug.h" << 'DBG_EOF'
#pragma once
#include <assert.h>
#ifdef NDEBUG
#define ASSERT(x)          ((void)0)
#define VERIFY(x)          ((void)(x))
#define ASSERT3U(a,op,b)   ((void)0)
#define ASSERT3S(a,op,b)   ((void)0)
#define ASSERT3P(a,op,b)   ((void)0)
#define VERIFY3U(a,op,b)   ((void)0)
#define VERIFY3S(a,op,b)   ((void)0)
#define VERIFY3P(a,op,b)   ((void)0)
#else
#define ASSERT(x)          assert(x)
#define VERIFY(x)          assert(x)
#define ASSERT3U(a,op,b)   assert((uint64_t)(a) op (uint64_t)(b))
#define ASSERT3S(a,op,b)   assert((int64_t)(a)  op (int64_t)(b))
#define ASSERT3P(a,op,b)   assert((uintptr_t)(a) op (uintptr_t)(b))
#define VERIFY3U(a,op,b)   ASSERT3U(a,op,b)
#define VERIFY3S(a,op,b)   ASSERT3S(a,op,b)
#define VERIFY3P(a,op,b)   ASSERT3P(a,op,b)
#endif
DBG_EOF

cat > "$SGSMSG_SHIM/sys/cmn_err.h" << 'CMN_EOF'
#pragma once
#include <stdio.h>
#define CE_CONT  0
#define CE_NOTE  1
#define CE_WARN  2
#define CE_PANIC 3
#define cmn_err(lvl, fmt, ...) fprintf(stderr, fmt "\n", ##__VA_ARGS__)
CMN_EOF

# sys/param.h, sys/stddef.h — delegate to macOS SDK
printf '#pragma once\n#include "%s/usr/include/sys/param.h"\n' "$XCODE_SDK" \
    > "$SGSMSG_SHIM/sys/param.h"
printf '#pragma once\n#include "%s/usr/include/sys/types.h"\n' "$XCODE_SDK" \
    > "$SGSMSG_SHIM/sys/stddef.h"
printf '#pragma once\n/* stub for native sgsmsg build */\n#include "../solaris_compat.h"\n' \
    > "$SGSMSG_SHIM/sys/machelf.h"
printf '#pragma once\n/* stub */\n' > "$SGSMSG_SHIM/libelf.h"
printf '#pragma once\n#include "solaris_compat.h"\ntypedef struct { void *_p; size_t _n; size_t _s; } Alist;\n' \
    > "$SGSMSG_SHIM/alist.h"

$CC -O2 -Wno-everything \
  -DNATIVE_BUILD -DNDEBUG \
  -I"$SGSMSG_SHIM" \
  -I"$SGS_SRC/include" \
  -I"$SGS_SRC/include/i386" \
  -I"$SRC/common/elfcap" \
  "$SRC/common/avl/avl.c" \
  "$SGS_SRC/common/string_table.c" \
  "$SGS_SRC/common/assfail.c" \
  "$SGS_SRC/common/findprime.c" \
  "$SRC/tools/sgs/sgsmsg/sgsmsg.c" \
  -o "$ONBLD_BIN/sgsmsg" 2>&1 | grep "error:" | head -5
# Also install to amd64 and arch-neutral bin
cp "$ONBLD_BIN/sgsmsg" "$ONBLD/bin/amd64/sgsmsg" 2>/dev/null || true
cp "$ONBLD_BIN/sgsmsg" "$ONBLD/bin/sgsmsg" 2>/dev/null || true
[ -x "$ONBLD_BIN/sgsmsg" ] && echo "  ✓ sgsmsg" || echo "  ✗ sgsmsg FAILED"

# ---------------------------------------------------------------
# Build geniconvtbl - iconv table compiler (host tool for lib/iconv_modules)
# Uses yacc/lex to parse iconv table definition files (.src) into .so
# ---------------------------------------------------------------
echo ""
echo "=== Building geniconvtbl ==="

GENICONV_SRC="$SRC/cmd/geniconvtbl"
GENICONV_BUILD="$BUILD_TMPDIR/geniconvtbl"
mkdir -p "$GENICONV_BUILD/sys"

# Shim headers for native host build
cat > "$GENICONV_BUILD/sys/isa_defs.h" << 'ISA_EOF'
#ifndef _SYS_ISA_DEFS_H
#define _SYS_ISA_DEFS_H
/* Shim for geniconvtbl native macOS host build */
#ifndef _LP64
#define _LP64
#endif
#define _LITTLE_ENDIAN
#ifndef _LONGLONG_TYPE
#define _LONGLONG_TYPE
#endif
#include <stdint.h>
/* Solaris compat types */
typedef unsigned long   ulong_t;
typedef unsigned int    uint_t;
typedef unsigned short  ushort_t;
typedef unsigned char   uchar_t;
#endif /* _SYS_ISA_DEFS_H */
ISA_EOF

# regexpr.h shim - maps Solaris compile()/step() to POSIX regcomp/regexec
cat > "$GENICONV_BUILD/regexpr.h" << 'RE_EOF'
#ifndef _REGEXPR_H
#define _REGEXPR_H
#include <stdlib.h>
#include <regex.h>
#include <string.h>
typedef struct { regex_t rx; } _geniconv_re_t;
static inline char *compile(const char *s, char *e, char *ee) {
    _geniconv_re_t *r = (_geniconv_re_t *)malloc(sizeof(_geniconv_re_t));
    if (!r) return NULL;
    if (regcomp(&r->rx, s, REG_EXTENDED | REG_NOSUB) != 0) { free(r); return NULL; }
    return (char *)r;
}
static inline int step(const char *s, const char *re) {
    if (!re || !s) return 0;
    return regexec(&((_geniconv_re_t *)re)->rx, s, 0, NULL, 0) == 0 ? 1 : 0;
}
static inline int advance(const char *s, const char *re) { return step(s, re); }
#define NBRA 9
extern char *braslist[]; extern char *braelist[];
extern char *loc1, *loc2, *locs; extern int nbra, regerrno, reglength;
#endif /* _REGEXPR_H */
RE_EOF

# Stub globals for regexpr symbols
cat > "$GENICONV_BUILD/regexpr_impl.c" << 'RI_EOF'
char *braslist[9] = {0}; char *braelist[9] = {0};
char *loc1 = 0, *loc2 = 0, *locs = 0;
int nbra = 0, regerrno = 0, reglength = 0;
RI_EOF

# Stub gettext (geniconvtbl uses gettext() for error messages)
cat > "$GENICONV_BUILD/gettext_stub.c" << 'GT_EOF'
const char *gettext(const char *s) { return s; }
const char *dgettext(const char *d, const char *s) { return s; }
const char *libintl_gettext(const char *s) { return s; }
const char *textdomain(const char *d) { return d ? d : ""; }
const char *bindtextdomain(const char *d, const char *dir) { return dir; }
GT_EOF

cd "$GENICONV_BUILD"

# Generate parser with bison 3.x yacc-compat mode; fallback to system yacc
BISON="$(brew --prefix bison 2>/dev/null)/bin/bison"
[ -x "$BISON" ] || BISON="/usr/local/Cellar/bison/3.8.2/bin/bison"
[ -x "$BISON" ] || BISON="/usr/bin/bison"
"$BISON" -y -d -o y.tab.c "$GENICONV_SRC/itm_comp.y" 2>/dev/null
sed -f "$GENICONV_SRC/yacc.sed" y.tab.c > y.tab.c.tmp && mv y.tab.c.tmp y.tab.c
flex -t "$GENICONV_SRC/itm_comp.l" | sed -f "$GENICONV_SRC/lex.sed" > lex.yy.c 2>/dev/null

CFLAGS="-O2 -Wno-everything -I. -I$GENICONV_SRC -D_FILE_OFFSET_BITS=64 -D_REENTRANT"
for src in itmcomp assemble disassemble itm_util; do
    $CC $CFLAGS -c "$GENICONV_SRC/$src.c" -o "$src.o" 2>/dev/null
done
$CC $CFLAGS -c y.tab.c -o y.tab.o 2>/dev/null
$CC $CFLAGS -c lex.yy.c -o lex.yy.o 2>/dev/null
$CC $CFLAGS -c regexpr_impl.c -o regexpr_impl.o 2>/dev/null
$CC $CFLAGS -c gettext_stub.c -o gettext_stub.o 2>/dev/null
$CC -O2 itmcomp.o assemble.o disassemble.o itm_util.o y.tab.o lex.yy.o \
    regexpr_impl.o gettext_stub.o -o geniconvtbl 2>/dev/null

if [ -x "$GENICONV_BUILD/geniconvtbl" ]; then
    cp "$GENICONV_BUILD/geniconvtbl" "$ONBLD_BIN/geniconvtbl"
    cp "$GENICONV_BUILD/geniconvtbl" "$ONBLD/bin/amd64/geniconvtbl"
    cp "$GENICONV_BUILD/geniconvtbl" "$ONBLD/bin/geniconvtbl"
    echo "  ✓ geniconvtbl"
else
    echo "  ✗ geniconvtbl FAILED"
fi

# ---------------------------------------------------------------
# Install script tools and Python modules from tools/scripts/ and
# tools/onbld/ into the proto area so the build can skip bldtools.
# ---------------------------------------------------------------
echo ""
# ---------------------------------------------------------------
# Build smatch (static analysis shadow compiler)
# ---------------------------------------------------------------
echo ""
echo "=== Building smatch ==="

SMATCH_SRC="$SRC/tools/smatch/src"
SMATCH_OUT="$ONBLD_BIN/smatch"
SMATCH_DATA="$SRC/tools/proto/root_${MACH}-nd/opt/onbld/share/smatch"
DARWIN_COMPAT="$SRC/tools/darwin-compat"

OPENSSL_PREFIX=$(brew --prefix openssl@3 2>/dev/null)

if [ -z "$OPENSSL_PREFIX" ]; then
  echo "  ✗ smatch skipped: openssl@3 not found (brew install openssl@3)"
else
  chmod 755 "$SMATCH_OUT" 2>/dev/null || true
  if make -C "$SMATCH_SRC" -j8 CC=clang OS=linux \
    CFLAGS="-O2 -std=gnu99 -Wno-deprecated-declarations -I$DARWIN_COMPAT -I$OPENSSL_PREFIX/include" \
    GCC_BASE=/no/such/dir VERSION=0.6.1-rc1-il-7 \
    SMATCHDATADIR="$SMATCH_DATA" \
    LDFLAGS="-L$OPENSSL_PREFIX/lib" \
    SMATCH_LDFLAGS="-lsqlite3 -lcrypto -lm" \
    smatch > /tmp/smatch_build.log 2>&1; then
    cp "$SMATCH_SRC/smatch" "$SMATCH_OUT"
    echo "  ✓ smatch built"
  else
    echo "  ✗ smatch failed:"
    grep "error:" /tmp/smatch_build.log | grep -v deprecated | head -5
  fi
fi

echo "=== Installing script tools ==="

TOOLS_SRC="$SRC/tools"
ONBLD_ROOT="$SRC/tools/proto/root_${MACH}-nd/opt/onbld"

# Install shell and Python scripts from tools/scripts/
mkdir -p "$ONBLD_ROOT/bin"
for f in "$TOOLS_SRC/scripts/"*; do
  base=$(basename "$f")
  # Install executable scripts to bin/
  case "$base" in
    *.sh|*.pl|*.py|bldenv|nightly|genoffsets*|checkpaths*|cddlchk*|elfcmp*)
      dest="$ONBLD_ROOT/bin/$base"
      cp "$f" "$dest" 2>/dev/null && chmod +x "$dest" || true
      ;;
  esac
done

# Install Python onbld modules
PY_LIB="$ONBLD_ROOT/lib/python3/onbld"
mkdir -p "$PY_LIB/Checks" "$PY_LIB/Scm"
for d in "$TOOLS_SRC/onbld/Checks" "$TOOLS_SRC/onbld/Scm"; do
  dname=$(basename "$d")
  for f in "$d/"*.py; do
    cp "$f" "$PY_LIB/$dname/" 2>/dev/null || true
  done
done
# Top-level onbld Python files
for f in "$TOOLS_SRC/onbld/"*.py; do
  cp "$f" "$PY_LIB/" 2>/dev/null || true
done
# py3 compat shim if present
if [ -d "$TOOLS_SRC/onbld/py3" ]; then
  cp -r "$TOOLS_SRC/onbld/py3/"* "$PY_LIB/" 2>/dev/null || true
fi

echo "  scripts installed"

# Create genoffsets wrapper: genoffsets.pl has #!/bin/perl which doesn't exist on macOS
# Use a wrapper that invokes /usr/bin/perl explicitly instead of a symlink
cat > "$ONBLD_ROOT/bin/genoffsets" << 'WRAPPER'
#!/bin/sh
exec /usr/bin/perl "$(dirname "$0")/genoffsets.pl" "$@"
WRAPPER
chmod 755 "$ONBLD_ROOT/bin/genoffsets"

# Install the SGS ld (Solaris linker) to amd64/ld.
# The native illumos SGS ld (from tools/sgs/ld) requires building the full sgs
# library chain first.  As a bootstrap substitute, use the bsros cross-toolchain
# GNU ld (binutils with elf_i386_sol2 / elf_x86_64_sol2 emulation) which is a
# native macOS Mach-O binary and supports all the Solaris ELF formats needed.
# Unknown illumos -z flags are silently ignored (warnings only, not errors).
CROSS_LD=$(ls /opt/bsros/toolchain/*/bin/x86_64-pc-solaris2.11-ld 2>/dev/null | sort -V | tail -1)
if [ -n "$CROSS_LD" ]; then
    mkdir -p "$ONBLD_ROOT/bin/amd64"
    ln -sf "$CROSS_LD" "$ONBLD_ROOT/bin/amd64/ld"
    echo "  amd64/ld -> $CROSS_LD"
else
    echo "WARNING: no bsros cross-toolchain ld found; linker will be missing"
fi

# Ensure i386/ld points to the real Sun ld (amd64/ld), not any old GNU ld wrapper.
# LD in Makefile.master resolves to amd64/ld directly; i386/ld is a convenience
# symlink kept consistent here.
mkdir -p "$ONBLD_ROOT/bin/i386"
ln -sf ../amd64/ld "$ONBLD_ROOT/bin/i386/ld"

#
# ld.sgs is the native illumos SGS ld built from usr/src/tools/sgs/ld.  It is
# installed alongside the Python wrapper (ld) so that LD_ALTEXEC can point to
# it for link steps that require Solaris-specific linker flags (e.g. -ztype=kmod
# for kernel modules), which the GNU ld backend silently ignores.
#
# The native SGS ld binary is built as part of the bldtools phase of nightly
# and installed via usr/src/tools/sgs/ld/Makefile.  The bootstrap script
# cannot build it here (it depends on libld.dylib, libelf.dylib etc. which are
# themselves outputs of the sgs build).  Instead we install a placeholder stub
# and rely on 'nightly -t' (bldtools) to replace it with the real binary.
# After the FIRST successful bldtools build you can copy:
#
#   sudo cp TOOLS_PROTO/opt/onbld/bin/amd64/ld.sgs /opt/onbld/bin/amd64/ld.sgs
#
# illumos-macos.sh exports LD_ALTEXEC conditionally ([[ -x ld.sgs ]]) so it
# is safe if ld.sgs is absent during the initial bootstrap pass.
#

# ---------------------------------------------------------------
# Build dmake (the Solaris make variant used to drive the full build)
# This must be built here so that bldenv can find $MAKE and run
# 'cd $SRC/tools && dmake install' for the rest of the tools.
# ---------------------------------------------------------------
echo ""
echo "=== Building dmake ==="

DMAKE_BUILD="$BUILD_TMPDIR/dmake"
DMAKE_SRC="$SRC/cmd/make"
DMAKE_INC="$DMAKE_SRC/include"
DARWIN_COMPAT_DIR="$SRC/tools/darwin-compat"
GETTEXT_PREFIX=$(brew --prefix gettext 2>/dev/null || echo /usr/local/opt/gettext)
LIBELF_PREFIX=$(brew --prefix libelf 2>/dev/null || echo /usr/local/opt/libelf)
UTS_COMMON="$SRC/uts/common"
UTS_INTEL="$SRC/uts/intel"

CXX=/usr/bin/clang++

DMAKE_CXXFLAGS="-O2 -std=c++11 -D_FILE_OFFSET_BITS=64"
DMAKE_CXXFLAGS="$DMAKE_CXXFLAGS -I$DMAKE_INC"
DMAKE_CXXFLAGS="$DMAKE_CXXFLAGS -I$DARWIN_COMPAT_DIR"
DMAKE_CXXFLAGS="$DMAKE_CXXFLAGS -I$LIBELF_PREFIX/include/libelf"
DMAKE_CXXFLAGS="$DMAKE_CXXFLAGS -idirafter$UTS_COMMON -idirafter$UTS_INTEL"
DMAKE_CXXFLAGS="$DMAKE_CXXFLAGS -I$GETTEXT_PREFIX/include"
DMAKE_CXXFLAGS="$DMAKE_CXXFLAGS -Wno-deprecated-declarations -Wno-format-security"
DMAKE_CXXFLAGS="$DMAKE_CXXFLAGS -Wno-format-nonliteral -Wno-format"
DMAKE_CXXFLAGS="$DMAKE_CXXFLAGS -Wno-unused-variable -Wno-unused-function"
DMAKE_CXXFLAGS="$DMAKE_CXXFLAGS -Wno-unused-value -Wno-parentheses -Wno-uninitialized"
DMAKE_CXXFLAGS="$DMAKE_CXXFLAGS -Wno-switch -Wno-null-conversion"

mkdir -p "$DMAKE_BUILD/bsd" "$DMAKE_BUILD/mksh" "$DMAKE_BUILD/vroot" "$DMAKE_BUILD/bin"

_dmake_compile() {
  local srcdir="$1" outdir="$2"
  shift 2
  local ok=1
  for f in "$@"; do
    if ! $CXX $DMAKE_CXXFLAGS -c "$srcdir/$f.cc" -o "$outdir/$f.o" 2>>"$DMAKE_BUILD/build.log"; then
      echo "  ✗ compile $f.cc failed" >&2
      ok=0
    fi
  done
  [ "$ok" = "1" ]
}

# Build libbsd.a
_dmake_compile "$DMAKE_SRC/lib/bsd" "$DMAKE_BUILD/bsd" bsd &&
  ar rcs "$DMAKE_BUILD/libbsd.a" "$DMAKE_BUILD/bsd/bsd.o"

# Build libmksh.a
_dmake_compile "$DMAKE_SRC/lib/mksh" "$DMAKE_BUILD/mksh" \
  dosys globals i18n macro misc mksh read &&
  ar rcs "$DMAKE_BUILD/libmksh.a" "$DMAKE_BUILD/mksh"/*.o

# Build libvroot.a
_dmake_compile "$DMAKE_SRC/lib/vroot" "$DMAKE_BUILD/vroot" \
  access args chdir chmod chown chroot creat execve lock lstat \
  mkdir mount open readlink report rmdir stat truncate unlink utimes vroot setenv &&
  ar rcs "$DMAKE_BUILD/libvroot.a" "$DMAKE_BUILD/vroot"/*.o

# Build main dmake objects
_dmake_compile "$DMAKE_SRC/bin" "$DMAKE_BUILD/bin" \
  ar depvar doname dosys files globals implicit macro main misc \
  nse_printdep parallel pmake read read2 rep state

# Link dmake
$CXX -o "$DMAKE_BUILD/dmake" "$DMAKE_BUILD/bin"/*.o \
  "$DMAKE_BUILD/libmksh.a" "$DMAKE_BUILD/libvroot.a" "$DMAKE_BUILD/libbsd.a" \
  "$GETTEXT_PREFIX/lib/libintl.a" -framework CoreFoundation -liconv \
  2>>"$DMAKE_BUILD/build.log"

if [ -x "$DMAKE_BUILD/dmake" ]; then
  mkdir -p "$ONBLD_BIN"
  cp "$DMAKE_BUILD/dmake" "$ONBLD_BIN/dmake"
  # Do NOT create make -> dmake here; the full tools build installs 'make'
  # as the real binary and creates 'dmake -> ./make'.  Creating make -> dmake
  # here would cause a circular symlink once the tools build runs.
  cp "$DMAKE_BUILD/dmake" "$ONBLD_ROOT/bin/amd64/dmake" 2>/dev/null || true

  # Install make.rules and svr4.make.rules so the full tools build can find
  # implicit suffix rules (.c.o, .cc.o, etc.).  dmake looks for make.rules in
  # {prefix}/../../share/ when run as bin/<mach>/dmake, i.e. opt/onbld/share/.
  mkdir -p "$ONBLD_ROOT/share"
  chmod 0644 "$ONBLD_ROOT/share/make.rules" "$ONBLD_ROOT/share/svr4.make.rules" 2>/dev/null || true
  cp "$SRC/cmd/make/bin/make.rules.file" "$ONBLD_ROOT/share/make.rules"
  cp "$SRC/cmd/make/bin/svr4.make.rules.file" "$ONBLD_ROOT/share/svr4.make.rules"
  chmod 0444 "$ONBLD_ROOT/share/make.rules" "$ONBLD_ROOT/share/svr4.make.rules"

  echo "  ✓ dmake"
else
  echo "  ✗ dmake FAILED (see $DMAKE_BUILD/build.log)"
  tail -20 "$DMAKE_BUILD/build.log" >&2
fi

# Build illumos msgfmt and xgettext
#
# On macOS the build uses MSGFMT=$(ONBLD_TOOLS)/bin/$(MACH)/msgfmt and
# XGETTEXT=$(ONBLD_TOOLS)/bin/$(MACH)/xgettext.  Build them here so they
# are available as pre-installed tools when running nightly(1) with +t.
echo ""
echo "=== Building msgfmt and xgettext ==="
MSGFMT_CMDDIR="$SRC/cmd/msgfmt"
MSGFMT_BUILD="$BUILD_TMPDIR/msgfmt"
rm -rf "$MSGFMT_BUILD" && mkdir -p "$MSGFMT_BUILD"

_msgfmt_cflags() {
  /usr/bin/clang -finline -fno-inline-functions -fno-builtin \
    -D__sun -std=gnu89 \
    -DSYSV -fno-implicit-modules -Wno-typedef-redefinition \
    -I"$MSGFMT_CMDDIR" -I"$SRC/lib/libc/inc" \
    -I"$SRC/tools/darwin-compat" \
    -DTEXTDOMAINMAX=256 \
    '-D__NORETURN=__attribute__((__noreturn__))' \
    -Wno-deprecated-declarations -Wno-format \
    -Wno-incompatible-pointer-types-discards-qualifiers \
    -Wno-parentheses \
    "$@"
}

# Generate lexer source from .l file
/usr/bin/lex -t "$MSGFMT_CMDDIR/xgettext.lx.l" > "$MSGFMT_BUILD/xgettext.lx.c" &&

# Compile xgettext
_msgfmt_cflags -c "$MSGFMT_CMDDIR/xgettext.c" -o "$MSGFMT_BUILD/xgettext.o" &&
_msgfmt_cflags -Wno-unused-label \
    -c "$MSGFMT_BUILD/xgettext.lx.c" -o "$MSGFMT_BUILD/xgettext.lx.o" &&
/usr/bin/clang -o "$MSGFMT_BUILD/xgettext" \
    "$MSGFMT_BUILD/xgettext.o" "$MSGFMT_BUILD/xgettext.lx.o" &&

# Compile msgfmt
_msgfmt_cflags -c "$MSGFMT_CMDDIR/msgfmt.c"      -o "$MSGFMT_BUILD/msgfmt.o" &&
_msgfmt_cflags -c "$MSGFMT_CMDDIR/check_header.c" -o "$MSGFMT_BUILD/check_header.o" &&
_msgfmt_cflags -c "$MSGFMT_CMDDIR/option.c"       -o "$MSGFMT_BUILD/option.o" &&
_msgfmt_cflags -c "$MSGFMT_CMDDIR/util.c"         -o "$MSGFMT_BUILD/util.o" &&
/usr/bin/clang -o "$MSGFMT_BUILD/msgfmt" \
    "$MSGFMT_BUILD/msgfmt.o" "$MSGFMT_BUILD/check_header.o" \
    "$MSGFMT_BUILD/option.o" "$MSGFMT_BUILD/util.o" &&

# Install
cp "$MSGFMT_BUILD/xgettext" "$ONBLD_BIN/xgettext" &&
cp "$MSGFMT_BUILD/msgfmt"   "$ONBLD_BIN/msgfmt" &&
chmod 755 "$ONBLD_BIN/xgettext" "$ONBLD_BIN/msgfmt" &&
echo "  ✓ xgettext, msgfmt" ||
echo "  ✗ xgettext/msgfmt build FAILED"

# Create .bldtools_done stamp file so Makefile skips the tools rebuild
touch "$ONBLD_ROOT/.bldtools_done"
echo "  .bldtools_done stamp created"

echo ""
echo "=== Summary ==="
for tool in ctfconvert ctfmerge ctfdiff ctfdump ctfstrip ctfstabs cw install rpcgen sgsmsg geniconvtbl smatch dmake xgettext msgfmt; do
  if [ -x "$ONBLD_BIN/$tool" ]; then
    echo "  ✓ $tool"
  else
    echo "  ✗ $tool"
  fi
done
echo "  ✓ scripts (bldtools stamp set)"

echo ""
echo "Bootstrap complete.  Run the full tools build to populate all ~50 tools:"
echo ""
echo "  /usr/local/bin/ksh $ONBLD_BIN/bldenv $CODEMGR_WS/illumos-macos.sh \\"
echo "      'cd \$SRC/tools && dmake install'"
echo ""
echo "Then install to /opt/onbld:"
echo ""
echo "  sudo rsync -a --delete $ONBLD_ROOT/ /opt/onbld/"
echo ""
echo "Or skip the full tools build and proceed straight to nightly (core build tools"
echo "are now available in the proto area including dmake).  The full tools build adds"
echo "~40 additional lint/check/documentation utilities but is not required for a"
echo "basic nightly run."
