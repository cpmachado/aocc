#include <stdio.h>
#include "config.h"

void
usage(FILE *out, const char *prog) {
	fprintf(out,
		"usage: %s [-h] [-p part] [file]\n"
		"\n"
		"options:\n"
		"  -p part   puzzle part to solve: 1 or 2 (default: %d)\n"
		"  -h        show this help and exit\n"
		"\n"
		"arguments:\n"
		"  file      input file (default: %s)\n",
		prog, DEFAULT_PART, DEFAULT_INPUT);
}
