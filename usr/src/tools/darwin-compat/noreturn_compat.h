/*
 * Compatibility header for macOS builds.
 * ficl.h redefines __dead2 as __NORETURN; ensure __NORETURN is defined
 * as an attribute before ficl.h is included so that macOS system headers
 * (setjmp.h) can still use __dead2 as a function attribute.
 */
#ifndef __NORETURN
# if defined(__GNUC__) || defined(__clang__)
#  define __NORETURN __attribute__((noreturn))
# else
#  define __NORETURN
# endif
#endif
