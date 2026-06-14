/*
 * Darwin compatibility shim for smatch: maps the illumos md5.h API
 * (md5_calc) to OpenSSL's MD5() function.
 *
 * This header is injected via -I when building smatch on macOS.
 * The src/ subtree is an unmodified copy of illumos/smatch and must not
 * be edited, so the shim lives outside it.
 */

#ifndef _SMATCH_COMPAT_MD5_H
#define	_SMATCH_COMPAT_MD5_H

#include <openssl/md5.h>

static inline void
md5_calc(unsigned char *output, const void *input, unsigned int ilen)
{
	MD5((const unsigned char *)input, (size_t)ilen, output);
}

#endif /* _SMATCH_COMPAT_MD5_H */
