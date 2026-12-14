#include <stdio.h>
#define PAIR(T) struct pair_##T { T first; T second; }
PAIR(int);
static PAIR(int) make_pair(int a, int b) { return (struct pair_int){a, b}; }
static int sum(struct pair_int pair) { return pair.first + pair.second; }
int main(void) { struct pair_int p = make_pair(3, 4); PAIR(double) d = {0.5, 1.5}; printf("%d %g\n", sum(p), d.first + d.second); }
