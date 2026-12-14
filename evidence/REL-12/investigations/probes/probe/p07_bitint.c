#include <stdio.h>
#include <limits.h>
int main(void) { _BitInt(7) a = 63wb; unsigned _BitInt(3) b = 7uwb; b++; struct { unsigned _BitInt(5) f : 4; } s = {15}; printf("%d %u %u %d\n", (int)a, (unsigned)b, (unsigned)s.f, BITINT_MAXWIDTH >= 64); printf("%zu\n", sizeof(_BitInt(65))); unsigned _BitInt(128) big = 1uwb << 100; printf("%d\n", (int)(big >> 98)); }
