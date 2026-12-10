/*
 * Minimal POSIX getopt for compilers that do not ship one (MSVC).
 */

#ifndef OSCFILE_GETOPT_H
#define OSCFILE_GETOPT_H

extern char *optarg;
extern int optind, opterr, optopt;

int getopt (int argc, char *const argv[], const char *optstring);

#endif
