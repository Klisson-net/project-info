#include <stdio.h>
struct point { int x, y; };
static int norm1(const struct point { int x, y; } *p) { return (p->x < 0 ? -p->x : p->x) + (p->y < 0 ? -p->y : p->y); }
int main(void) { struct point p = {3, -4}; printf("%d\n", norm1(&p)); }
