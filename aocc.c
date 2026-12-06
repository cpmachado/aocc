#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "config.h"

extern int errno;
extern int optind;
extern char *optarg;


void usage(FILE *out, const char *prog);

int day01(FILE *input, int part);

int day02(FILE *input, int part);

int day03(FILE *input, int part);

int day04(FILE *input, int part);

static int (*days[])(FILE *, int) = {
	day01,
	day02,
	day03,
	day04
};

int
main(int argc, char *argv[]) {
	int part = DEFAULT_PART;
	int day = DEFAULT_DAY;
	char *input = DEFAULT_INPUT;
	FILE * f;
	int opt;

	while ((opt = getopt(argc, argv, "p:d:h")) != -1) {
		switch (opt) {
		case 'p':
			part = atoi(optarg);
			if (part < 1 || part > 2) {
				fprintf(stderr, "invalid part '%s'\n", optarg);
				exit(1);
			}
			break;
		case 'd':
			day = atoi(optarg);
			if (day < 1 || day > 4) {
				fprintf(stderr, "invalid day '%s'\n", optarg);
				exit(1);
			}
			break;
		case 'h':
			usage(stdout, argv[0]);
			exit(0);
		default:
			usage(stderr, argv[0]);
			exit(1);
		}
	}

	if (optind < argc) {
		input = argv[optind];
	}

	if (!(f = fopen(input, "r"))) {
		fprintf(stderr, "fopen: %s", strerror(errno));
		exit(1);
	}

	if (days[day-1](f, part)) {
		fclose(f);
		exit(1);
	}

	return 0;
}
