/*
 * Darwin compatibility stub for <libintl.h>.
 *
 * macOS does not ship libintl; Homebrew's gettext provides it but cannot be
 * assumed to be installed.  For build tools (lex, yacc, mcs, ...) the
 * gettext calls are only used to translate diagnostic messages at runtime.
 * Since the source strings are already English, no-op stubs produce correct
 * (untranslated) output.
 */

#ifndef _DARWIN_COMPAT_LIBINTL_H
#define	_DARWIN_COMPAT_LIBINTL_H

#ifdef __cplusplus
extern "C" {
#endif

static inline const char *
textdomain(const char *domain __attribute__((unused)))
{
	return ("");
}

static inline const char *
bindtextdomain(const char *domain __attribute__((unused)),
    const char *dir __attribute__((unused)))
{
	return ("");
}

static inline const char *
dgettext(const char *domain __attribute__((unused)), const char *msg)
{
	return (msg);
}

static inline const char *
gettext(const char *msg)
{
	return (msg);
}

static inline const char *
ngettext(const char *msg1, const char *msg2, unsigned long n)
{
	return (n == 1 ? msg1 : msg2);
}

static inline const char *
dngettext(const char *domain __attribute__((unused)),
    const char *msg1, const char *msg2, unsigned long n)
{
	return (n == 1 ? msg1 : msg2);
}

#ifdef __cplusplus
}
#endif

#endif /* _DARWIN_COMPAT_LIBINTL_H */
