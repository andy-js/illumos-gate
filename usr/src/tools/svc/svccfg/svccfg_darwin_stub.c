/*
 * Native Darwin stub for svccfg.
 */

#include <stdio.h>

int
main(void)
{
	(void) fprintf(stderr,
	    "svccfg is not available for Darwin native tool builds.\n");
	return (1);
}
