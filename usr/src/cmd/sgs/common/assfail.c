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
 */

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

/*
 * Provide assfail() for ASSERT() statements,
 * see <sys/debug.h> for further details.
 */
int
assfail(const char *a, const char *f, int l)
{
	(void) printf("assertion failed: %s, file: %s, line: %d\n",
	    a, f, l);
	abort();
	return (0);
}

#ifdef __APPLE__
/*
 * assfail3() is provided by illumos libc for VERIFY3*() macros but is
 * absent from macOS libc.  Provide it here for native macOS tool builds.
 */
void
assfail3(const char *msg, uintmax_t lv, const char *op, uintmax_t rv,
    const char *file, int line)
{
	(void) printf("assertion failed: %s (0x%llx %s 0x%llx), "
	    "file: %s, line: %d\n",
	    msg, (unsigned long long)lv, op, (unsigned long long)rv,
	    file, line);
	abort();
}
#endif /* __APPLE__ */
