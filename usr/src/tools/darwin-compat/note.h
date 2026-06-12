/*
 * Darwin compatibility shim for <note.h>.
 *
 * On illumos <note.h> is a public header in /usr/include.  On macOS it does
 * not exist.  The illumos version includes <sys/note.h> and defines NOTE
 * as an alias for _NOTE.
 */

#ifndef _DARWIN_COMPAT_NOTE_H
#define	_DARWIN_COMPAT_NOTE_H

#include <sys/note.h>

/* The public note.h maps NOTE to _NOTE (both expand to nothing by default). */
#ifndef NOTE
#define	NOTE _NOTE
#endif

#endif /* _DARWIN_COMPAT_NOTE_H */
