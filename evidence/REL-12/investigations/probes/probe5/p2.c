#include <stdio.h>
#define PAIR(T) struct pair_##T { T first; T second; }
PAIR(int);
static PAIR(int) make_pair(int a, int b) { return (struct pair_int){a, b}; }
static int sum(const PAIR(int) *pair) { return pair->first + pair->second; }
int main(void) { PAIR(int) p = make_pair(3, 4); printf("%d\n", sum(&p)); }
