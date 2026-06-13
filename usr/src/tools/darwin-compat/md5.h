/*
 * CDDL HEADER START
 *
 * The contents of this file are supplied under the terms of the
 * Common Development and Distribution License ("CDDL"), version 1.0.
 *
 * CDDL HEADER END
 */
/*
 * Copyright 2025 Andy Stormont.  All rights reserved.
 */

/*
 * Map Solaris libmd's md5_calc(3EXT) API to macOS CommonCrypto.
 * This is only used on macOS when building smatch (smatch_mtag.c).
 */

#ifndef _DARWIN_COMPAT_MD5_H
#define	_DARWIN_COMPAT_MD5_H

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
#include <CommonCrypto/CommonDigest.h>
#pragma clang diagnostic pop

#define	MD5_DIGEST_LENGTH	CC_MD5_DIGEST_LENGTH

static inline void
md5_calc(void *output, const void *input, unsigned int inlen)
{
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
	(void) CC_MD5(input, (CC_LONG)inlen, output);
#pragma clang diagnostic pop
}

#endif /* _DARWIN_COMPAT_MD5_H */
