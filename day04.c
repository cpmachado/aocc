#include <stdio.h>
#include <string.h>
#include "cmp.h"

/* puzzle input are 20k chars, this is two powers 2 bigger */
#define MAXLEN 65537

/* white list of valid characters */
static const char whitelist[] =  "roygbv?";


static int part1(FILE *input);

static int part2(FILE *input);

int
day04(FILE *input, int part) {
	if (part == 1) {
		return part1(input);
	}
	return part2(input);
}

static size_t
decode(const char *line, size_t len, char *prg, size_t prgSize) {
	size_t p, i;

	if (!len || len > prgSize) {
		return 0;
	}

	for (p = 1; p <= len; p++) {    /* p == len always fits */
		memset(prg, 0, p);
		for (i = 0; i < len; i++) {
			if (line[i] == '?') {
				continue;
			}
			if (!prg[i % p]) {
				prg[i % p] = line[i];
			} else if (prg[i % p] != line[i]) {
				break;
			}
		}
		if (i == len) {
			break;
		}
	}

	return p;
}

static int
part1(FILE *input) {
	char prg[MAXLEN];
	char line[MAXLEN];
	long long total = 0;
	size_t len;

	while (fgets(line, sizeof(line), input)) {
		len = strlen(line)-1;
		if (line[len] == '\0' && !feof(input)) {
			fprintf(stderr, "04: input exceeds MAXLEN\n");
			return 1;
		}
		line[len] = '\0';
		if (!len) {
			continue;
		}
		if (!(len = decode(line, len, prg, sizeof(prg)))) {
			fprintf(stderr, "04: decode failed\n");
			return 1;
		}
		total += len;
	}
	printf("%lld\n", total);

	return 0;
}

static int
part2(FILE *input) {
	char prg[MAXLEN];
	char line[MAXLEN];
	size_t len = 0;
	int c;

	while (len < MAXLEN - 1 && (c = fgetc(input)) != EOF) {
		if (!strchr(whitelist, c)) {
			continue;
		}
		line[len] = c;
		len++;
	}
	if (len == MAXLEN) {
		fprintf(stderr, "04: input exceeds MAXLEN\n");
		return 1;
	}
	line[len] = '\0';
	if (!(len = decode(line, len, prg, sizeof(prg)))) {
		fprintf(stderr, "04: decode failed\n");
		return 1;
	}
	printf("%ld\n", len);
	return 0;
}
