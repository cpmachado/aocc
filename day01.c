#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "cmp.h"

#define MAXN 100000

static long long v[MAXN];

int
day01(FILE *input, int part) {
	long long x, y, prod = 1, ti[3] = { 1, 1, 1 };
	size_t k = 0, n = 0, i, j, c, t, tc[3] = { 0 };

	while (n < MAXN && fscanf(input, "%lld", &v[n]) == 1) {
		n++;
	}
	if (n == MAXN && fscanf(input, "%lld", &x) == 1) {
		fputs("01: input exceeds MAXN\n", stderr);
		return 1;
	}

	qsort(v, n, sizeof(v[0]), cmpll);

	if (part == 2) {
		for (i = 0; i < 3; i++) {
			tc[i] = SIZE_MAX;
		}
	}

	/* walk runs of equal ids, keep the three longest */
	for (i = 0; i < n; i = j) {
		for (j = i; j < n && v[j] == v[i]; j++) {}
		c = j - i;
		x = v[i];
		for (k = 0; k < 3; k++) {
			if (part == 1 ? c > tc[k] : c < tc[k]) {
				t = tc[k];
				tc[k] = c;
				c = t;
				y = ti[k];
				ti[k] = x;
				x = y;
			}
		}
	}

	for (k = 0; k < 3; k++) {
		prod *= ti[k];
	}

	printf("%lld\n", prod);

	return 0;
}
