#include <stdio.h>
#define PAIR(T) struct pair_##T { T first; T second; }
static PAIR(int) make_pair(int first, int second) { return (PAIR(int)){first, second}; }
static int sum(PAIR(int) pair) { return pair.first + pair.second; }
struct point { int x, y; };
struct point { int x, y; };
int main(void) {
  PAIR(int) p = make_pair(3, 4);
  printf("%d\n", sum(p));
  PAIR(double) d = {0.5, 1.5};
  printf("%g %g\n", d.first, d.second);
  struct point origin = {0, 0};
  printf("%d %d\n", origin.x, origin.y);
}
