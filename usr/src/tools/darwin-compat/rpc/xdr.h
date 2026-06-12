/*
 * Darwin compatibility shim for <rpc/xdr.h>.
 *
 * Includes the macOS SDK rpc/xdr.h then adds illumos-specific extensions
 * that are used in common/nvpair/nvpair.c and other portable illumos code.
 */

#ifndef _DARWIN_COMPAT_RPC_XDR_H
#define	_DARWIN_COMPAT_RPC_XDR_H

/* Undefine macOS xdr_control/XDR_CONTROL before including the SDK header
 * so we can replace them with illumos-compatible versions below. */
#include_next <rpc/xdr.h>

/*
 * Illumos-specific XDR control extensions.
 * The macOS XDR implementation does not define these; nvpair.c uses them
 * to peek at available bytes in a decode stream.
 */
#ifndef XDR_GET_BYTES_AVAIL
#define	XDR_GET_BYTES_AVAIL	1

struct xdr_bytesrec {
	bool_t	xc_is_last_record;
	size_t	xc_num_avail;
};

typedef struct xdr_bytesrec xdr_bytesrec;
#endif /* XDR_GET_BYTES_AVAIL */

/*
 * macOS XDR_CONTROL macro expands to a non-expression statement, which
 * cannot be used in a boolean context (e.g. "if (!xdr_control(...))").
 * Redefine xdr_control as an inline function that always reports success
 * with an effectively unlimited byte count.  This is safe for host-side
 * tool use where nvlists come from trusted sources.
 */
#ifdef xdr_control
#undef xdr_control
#endif
#ifdef XDR_CONTROL
#undef XDR_CONTROL
#endif

#include <stddef.h>
#include <string.h>

static __inline__ bool_t
xdr_control(XDR *xdrs __attribute__((unused)), int req, void *op)
{
	if (req == XDR_GET_BYTES_AVAIL) {
		struct xdr_bytesrec *rec = (struct xdr_bytesrec *)op;
		rec->xc_is_last_record = TRUE;
		rec->xc_num_avail = (size_t)-1;	/* effectively unlimited */
		return (TRUE);
	}
	return (FALSE);
}

#endif /* _DARWIN_COMPAT_RPC_XDR_H */

