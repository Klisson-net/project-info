#include <stdio.h>
int main(void) { int n = 3; int vla[n] = {}; struct { int a; double b; char *c; } s = {}; int x = {}; printf("%d %d %g %p %d\n", vla[2], s.a, s.b, (void*)s.c, x); }
