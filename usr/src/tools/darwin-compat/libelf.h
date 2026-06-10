/*
 * Darwin compatibility shim for <libelf.h>.
 *
 * Native build tools (e.g. setdynflag) use the Solaris libelf API to
 * manipulate ELF files.  On macOS the portable-libelf Homebrew package
 * provides a compatible API; its headers live in a subdirectory so we
 * redirect there here.
 *
 * Install via:  brew install libelf
 */
#ifdef __APPLE__
#include </usr/local/opt/libelf/include/libelf/libelf.h>
#endif
