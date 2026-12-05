#include <stdio.h>
#include <string.h>
#include "cmp.h"


/* Puzzle input is just 141 side */
#define MAXSIDE 200

static char forest[MAXSIDE][MAXSIDE];

static int part1(FILE *input);

static int part2(FILE *input);

int
day03(FILE *input, int part) {
	if (part == 1) {
		return part1(input);
	}
	return part2(input);
}

static int
part1(FILE *input) {
	long m = 0, n = 0;
	long i = 0, j = 0, u = 0, v = 0;
	long long total = 0;

	for (i = 0; i < MAXSIDE && fgets(forest[i], MAXSIDE, input); i++) {
		j = strlen(forest[i]);
		if (j == 0) {
			break;
		}
		j--;
		if (forest[i][j] != '\n' && forest[i][j] != '\0') {
			fprintf(stderr, "03: input exceeds MAXSIDE\n");
			return 1;
		}
		forest[i][j] = '\0';
		if (n > 0 && j != n) {
			fprintf(stderr, "03: different size grid\n");
			return 1;
		}
		n = j;
	}
	m = i;


	for (i = 0; i < m; i++) {
		for (j = 0; j < n; j++) {
			if (forest[i][j] != '#') {
				continue;
			}
			for (v = j + 1; v < n; v++) {
				if (forest[i][v] != '#') {
					continue;
				}
				u = i + v - j;
				total += (u < m && forest[u][j] == '#' && forest[u][v] == '#');
			}
		}
	}

	printf("%lld\n", total);

	return 0;
}

static int
part2(FILE *input) {
	long m = 0, n = 0;
	long i = 0, j = 0, u = 0, v = 0, di = 0, dj = 0;
	long long total = 0;

	for (i = 0; i < MAXSIDE && fgets(forest[i], MAXSIDE, input); i++) {
		j = strlen(forest[i]);
		if (j == 0) {
			break;
		}
		j--;
		if (forest[i][j] != '\n' && forest[i][j] != '\0') {
			fprintf(stderr, "03: input exceeds MAXSIDE\n");
			return 1;
		}
		forest[i][j] = '\0';
		if (n > 0 && j != n) {
			fprintf(stderr, "03: different size grid\n");
			return 1;
		}
		n = j;
	}
	m = i;

	for (i = 0; i < m; i++) {
		for (j = 0; j < n; j++) {
			if (forest[i][j] != '#') {
				continue;
			}
			for (u = i; u < m; u++) {
				di = u - i;
				if (di > j) {
					break;
				}
				for (v = j + 1; v < n && v - j < m - u; v++) {
					if (forest[u][v] != '#') {
						continue;
					}
					dj = v - j;
					total += forest[i + dj][j - di] == '#' &&
						 forest[u + dj][v - di] == '#';
				}
			}
		}
	}

	printf("%lld\n", total);

	return 0;
}
