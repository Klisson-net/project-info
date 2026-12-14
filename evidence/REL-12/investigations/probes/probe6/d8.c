#include <stdio.h>
struct s { int a; double b; char *p; };
union u { int i; double d; };
int main(void) {
  int x = {}; struct s s = {}; int a[5] = {}; char *p = {}; union u u = {};
  int n = 3; int v[n] = {};
  printf("%d %d %g %d %d %d %d %d\n", x, s.a, s.b, s.p == nullptr, a[4], p == nullptr, u.i, v[2]);
}
