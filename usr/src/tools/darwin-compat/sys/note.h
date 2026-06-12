/*
 * Darwin compatibility stub for <sys/note.h>.
 *
 * On macOS, sys/note.h does not exist.  The illumos version provides
 * _NOTE() as a no-op annotation macro used by tools like lint.
 * Provides the same interface so code using _NOTE() compiles on macOS.
 */

#ifndef _DARWIN_COMPAT_SYS_NOTE_H
#define	_DARWIN_COMPAT_SYS_NOTE_H

/* Block the illumos uts/common/sys/note.h from being pulled in. */
#define	_SYS_NOTE_H

#ifndef _NOTE
#define	_NOTE(s)
#endif

#endif /* _DARWIN_COMPAT_SYS_NOTE_H */
