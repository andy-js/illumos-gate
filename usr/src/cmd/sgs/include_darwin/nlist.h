/*
 * include_darwin/nlist.h — Solaris nlist.h for native macOS SGS builds.
 *
 * macOS's /usr/include/nlist.h defines struct nlist with n_sect, not n_scnum.
 * The illumos libelf/misc/nlist.c uses struct nlist with n_scnum.
 * On macOS: provide the illumos layout.
 * On Solaris: pass through to the real /usr/include/nlist.h.
 */
#ifdef __APPLE__

#ifndef _NLIST_H
#define	_NLIST_H

#ifdef	__cplusplus
extern "C" {
#endif

struct nlist {
	char		*n_name;	/* symbol name */
	long		n_value;	/* value of symbol */
	short		n_scnum;	/* section number */
	unsigned short	n_type;		/* type and derived type */
	char		n_sclass;	/* storage class */
	char		n_numaux;	/* number of aux. entries */
};

extern int nlist(const char *, struct nlist *);

#ifdef	__cplusplus
}
#endif

#endif	/* _NLIST_H */

#else	/* !__APPLE__ */
#include_next <nlist.h>
#endif
