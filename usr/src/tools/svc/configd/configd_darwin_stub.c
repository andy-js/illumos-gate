/*
 * Native Darwin stub for svc.configd.
 */

#include <stdio.h>

int
main(void)
{
	(void) fprintf(stderr,
	    "svc.configd is not available for Darwin native tool builds.\n");
	return (1);
}
