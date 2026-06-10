/*
 * Darwin compatibility shim for <gelf.h>.
 *
 * Redirects to the Homebrew portable-libelf GElf header.
 * See libelf.h for details.
 */
#ifdef __APPLE__
#include </usr/local/opt/libelf/include/libelf/gelf.h>
#endif
