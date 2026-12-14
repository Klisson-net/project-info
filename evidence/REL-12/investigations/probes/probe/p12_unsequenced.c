#include <stdio.h>
[[unsequenced]] int sq(int x) { return x * x; }
[[reproducible]] int sq2(int x) { return x * x; }
int main(void) { printf("%d %d %ld %ld\n", sq(3), sq2(4), (long)__has_c_attribute(unsequenced), (long)__has_c_attribute(reproducible)); }
