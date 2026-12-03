#include <stdio.h>
#include "config.h"

void
usage(FILE *out, const char *prog) {
	fprintf(out,
		"usage: %s [-h] [-d day] [-p part] [file]\n"
		"\n"
		"options:\n"
		"  -d day    day of puzzle to solve: 1 or 2 (default: %d)\n"
		"  -p part   puzzle part to solve: 1 or 2 (default: %d)\n"
		"  -h        show this help and exit\n"
		"\n"
		"arguments:\n"
		"  file      input file (default: %s)\n",
		prog, DEFAULT_DAY, DEFAULT_PART, DEFAULT_INPUT);
}
