/*
 * Minimal POSIX getopt for compilers that do not ship one (MSVC).
 * Short options only, no argument permutation.
 */

#include <stdio.h>
#include <string.h>

#include "getopt.h"

char *optarg = NULL;
int optind = 1, opterr = 1, optopt = 0;

int
getopt (int argc, char *const argv[], const char *optstring)
{
	static int pos = 1; // position inside the current argv element
	const char *spec;
	int c;

	optarg = NULL;

	if ( (optind >= argc) || (argv[optind][0] != '-') || (argv[optind][1] == '\0') )
		return -1;
	if (!strcmp (argv[optind], "--"))
	{
		optind++;
		return -1;
	}

	c = optopt = (unsigned char)argv[optind][pos];
	spec = (c != ':') ? strchr (optstring, c) : NULL;

	if (!spec)
	{
		if (opterr && (optstring[0] != ':') )
			fprintf (stderr, "%s: illegal option -- %c\n", argv[0], c);
		if (argv[optind][++pos] == '\0')
		{
			optind++;
			pos = 1;
		}
		return '?';
	}

	if (spec[1] != ':') // option without argument
	{
		if (argv[optind][++pos] == '\0')
		{
			optind++;
			pos = 1;
		}
		return c;
	}

	// option with argument: rest of this element, or the next one
	if (argv[optind][pos+1] != '\0')
		optarg = &argv[optind][pos+1];
	else if (optind + 1 < argc)
		optarg = argv[++optind];
	optind++;
	pos = 1;

	if (!optarg)
	{
		if (optstring[0] == ':')
			return ':';
		if (opterr)
			fprintf (stderr, "%s: option requires an argument -- %c\n", argv[0], c);
		return '?';
	}

	return c;
}
