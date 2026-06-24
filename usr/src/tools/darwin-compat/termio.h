/*
 * Darwin compatibility stub for <termio.h>.
 *
 * Solaris <termio.h> provides the POSIX.1 termio interface (struct termio,
 * TCGETA, TCSETA, etc.).  macOS uses only the POSIX <termios.h> interface;
 * the older termio interface does not exist.
 *
 * The illumos libcurses screen/curses.h includes <termio.h> when SYSV is
 * defined (which happens on Darwin because macOS stdio.h defines L_ctermid).
 * It uses struct termio only as a typedef (SGTTY).  tic (the terminfo
 * compiler) does not perform actual terminal I/O via this struct.
 *
 * We map struct termio to struct termios, which is a compatible superset on
 * macOS.  The TIOC/TC ioctl constants are not needed by tic.
 */

#ifndef _TERMIO_H
#define	_TERMIO_H

#include <termios.h>

/* Provide struct termio as an alias for struct termios */
#define	termio	termios
#define	NCC	NCCS

/*
 * illumos curses.h uses SGTTY/SGTTYS as typedefs for terminal state.
 * On illumos with SYSV defined, curses.h typedefs struct termio/termios to
 * SGTTY/SGTTYS.  Define them unconditionally here so they are available
 * regardless of how the SYSV preprocessor path resolves under parallel
 * compilation on macOS.  Duplicate identical typedefs are permitted in C11.
 */
typedef struct termios	SGTTY;
typedef struct termios	SGTTYS;

#endif	/* _TERMIO_H */
