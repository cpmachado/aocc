#include <stdio.h>
#include <string.h>
#include "cmp.h"


static const char order[] =  "roygbv";

static int part1(FILE *input);

static int part2(FILE *input);

int
day02(FILE *input, int part) {
	if (part == 1) {
		return part1(input);
	}
	return part2(input);
}

static int
part1(FILE *input) {
	char *p;
	long long total = 0;
	int c, pos = 0, t, d;

	while ((c = fgetc(input)) != EOF) {
		if (c == '\0' || !(p = strchr(order, c))) {
			continue;
		}
		t = p - order;
		d = (t - pos + 6) % 6;
		total += d ? d : 6;
		pos = t;
	}
	printf("%lld\n", total);

	return 0;
}

static int
part2(FILE *input) {
	const char *p;
	long long total = 0;
	size_t cnts[sizeof(order) - 1] = {0};
	int c, d, pos = 0;

	while ((c = fgetc(input)) != EOF) {
		if (c == '\0' || !(p = strchr(order, c))) {
			continue;
		}
		cnts[p - order]++;
	}

	for (d = 0; d < (int)sizeof(cnts) / (int)sizeof(*cnts); d++) {
		if (cnts[d]) {
			total += 6 * (long long)(cnts[d] - 1);
		}
	}

	if (cnts[0]) {
		total += 6;
	}

	for (d = 5; d > 0; d--) {
		if (!cnts[d]) {
			continue;
		}
		total += (d - pos + 6) % 6;
		pos = d;
	}

	printf("%lld\n", total);

	return 0;
}
