/*
 * CDDL HEADER START
 *
 * The contents of this file are subject to the terms of the
 * Common Development and Distribution License, Version 1.0 only
 * (the "License").  You may not use this file except in compliance
 * with the License.
 *
 * You can obtain a copy of the license at usr/src/OPENSOLARIS.LICENSE
 * or http://www.opensolaris.org/os/licensing.
 * See the License for the specific language governing permissions
 * and limitations under the License.
 *
 * When distributing Covered Code, include this CDDL HEADER in each
 * file and include the License file at usr/src/OPENSOLARIS.LICENSE.
 * If applicable, add the following below this CDDL HEADER, with the
 * fields enclosed by brackets "[]" replaced with your own identifying
 * information: Portions Copyright [yyyy] [name of copyright owner]
 *
 * CDDL HEADER END
 */
/*
 * Copyright 2003 Sun Microsystems, Inc.  All rights reserved.
 * Use is subject to license terms.
 * Copyright 2018 Joyent, Inc.
 */

#ifndef _CTF_HEADERS_H
#define	_CTF_HEADERS_H

/*
 * Because the ON tools are executed on the system where they are built,
 * the tools need to include the headers installed on the build system,
 * rather than those in the ON source tree. However, some of the headers
 * required by the tools are part of the ON source tree, but not delivered
 * as part of illumos.  These include the following:
 *
 * $(SRC)/lib/libctf/common/libctf.h
 * $(SRC)/lib/libctf/common/libctf_impl.h
 * $(SRC)/uts/common/sys/ctf_api.h
 * $(SRC)/uts/common/sys/ctf.h
 *
 * These headers get installed in the proto area in the build environment
 * under $(ROOT)/usr/include and $(ROOT)/usr/include/sys. Though these
 * headers are not part of the release, in releases including and prior to
 * Solaris 9, they did get installed on the build system via bfu. Therefore,
 * we can not simply force the order of inclusion with -I/usr/include first
 * in Makefile.ctf because we might actually get downlevel versions of the
 * ctf headers. Depending on the order of the -I includes, we can also have
 * a problem with mismatched headers when building the ctf tools with some
 * headers getting pulled in from /usr/include and others from
 * $(SRC)/uts/common/sys.
 *
 * To address the problem, we have done two things:
 * 1) Created this header with a specific order of inclusion for the
 *    ctf headers.  Because the <libctf.h> header includes <sys/ctf_api.h>
 *    which in turn includes <sys/ctf.h> we need to include these in
 *    reverse order to guarantee that we get the correct versions of
 *    the headers.
 * 2) In $(SRC)/tools/ctf/Makefile.ctf, we order the -I includes such
 *    that we first search the directories where the ctf headers
 *    live, followed by /usr/include, followed by $(SRC)/uts/common.
 *    This last -I include is needed in order to prevent a build failure
 *    when <sys/ctf_api.h> is included via a nested #include rather than
 *    an explicit path #include.
 *
 * We'll also include the local ccompile.h - older build systems often lack
 * useful definitions like __unused.  Finally, we'll also define ARRAY_SIZE:
 * unfortunately, older systems sysmacros.h only have this defined for the
 * kernel, and we can't easily pick it up otherwise.
 */

#ifdef __APPLE__
/*
 * Darwin compatibility preamble.
 *
 * macOS system headers and illumos uts/common system headers define
 * overlapping types (int8_t, intptr_t, timespec, clockid_t, dev_t, etc.)
 * with different underlying types, causing redefinition errors.
 *
 * Strategy:
 * 1. Set illumos header guards FIRST so that when #include_next in
 *    darwin-compat/sys/types.h searches past uts/common/sys/types.h,
 *    that file is skipped (guard already set) and the search falls
 *    through to the macOS SDK sys/types.h.
 * 2. Include macOS system headers safely.
 * 3. Solaris-specific aliases (uint_t etc.) are provided by
 *    darwin-compat/sys/types.h which is found first for <sys/types.h>
 *    because $(SRC)/tools/darwin-compat precedes $(SRC)/uts/common
 *    in HDRDIRS_Darwin (Makefile.ctf).
 */

/*
 * Block illumos uts/common headers that conflict with macOS types.
 * IMPORTANT: these must be defined BEFORE any #include below.
 */
#define	_SYS_TYPES_H		/* uts/common/sys/types.h */
#define	_SYS_INT_TYPES_H	/* uts/common/sys/int_types.h */
#define	_SYS_MACHTYPES_H	/* uts/intel/sys/machtypes.h */
#define	_SYS_SELECT_H		/* uts/common/sys/select.h */
#define	_SYS_TIME_H		/* uts/common/sys/time.h */

/*
 * Tell brew's sys_elf.h to do `#include <elf.h>` via our darwin-compat/elf.h
 * (which provides illumos sys/elf.h types) instead of its own elf_repl.h
 * (which defines ELF types with wrong 32-bit sizes in -m32 builds).
 */
#define	__LIBELF_HEADER_ELF_H	<elf.h>

/*
 * Pull in macOS system types.  <sys/types.h> is intercepted by
 * darwin-compat/sys/types.h (via -I$(SRC)/tools/darwin-compat),
 * which uses #include_next to reach the macOS SDK past the now-blocked
 * illumos uts/common/sys/types.h, and then defines the Solaris aliases.
 */
#include <stdint.h>
#include <sys/types.h>

/*
 * macOS has no mmap64, pread64, or open64; the regular functions take a
 * 64-bit off_t even in -m32 builds.  fstat64/stat64 exist but are
 * deprecated; we use them as-is (see -Wno-deprecated-declarations below).
 */
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#ifndef mmap64
#define	mmap64		mmap
#endif
#ifndef pread64
#define	pread64		pread
#endif
#ifndef open64
#define	open64		open
#endif

/*
 * boolean_t: Solaris uses an enum, macOS mach/i386/boolean.h defines
 * it as unsigned int (x86_64) or int (i386).  Include it explicitly so
 * that macOS's typedef is established before any Solaris code tries to
 * use boolean_t.  Then provide B_FALSE/B_TRUE as macros if not already
 * defined.
 */
#include <mach/boolean.h>
#ifndef B_FALSE
#define	B_FALSE	0
#endif
#ifndef B_TRUE
#define	B_TRUE	1
#endif

/*
 * S_IAMB: Solaris access-mode-bits mask (rwxrwxrwx = 0777).
 * Not defined by macOS headers.
 */
#ifndef S_IAMB
#define	S_IAMB	0x1FF
#endif

#endif /* __APPLE__ */

#include <uts/common/sys/ccompile.h>
#include <uts/common/sys/ctf.h>
#include <uts/common/sys/ctf_api.h>
#include <common/ctf/ctf_impl.h>
#include <lib/libctf/common/libctf.h>
#include <lib/libctf/common/libctf_impl.h>

#if !defined(ARRAY_SIZE)
#define	ARRAY_SIZE(x)	(sizeof (x) / sizeof (x[0]))
#endif

#endif /* _CTF_HEADERS_H */
