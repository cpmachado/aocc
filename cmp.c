#include "cmp.h"

int
cmpll(const void *a, const void *b) {
	long long x = *(const long long *)a;
	long long y = *(const long long *)b;

	return (x > y) - (x < y);
}
