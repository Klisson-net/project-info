#include <stdio.h>
struct point { int x, y; };
int main(void) {
  struct point { int x, y; } inner = {1, 2};
  struct point *outer = nullptr;
  outer = &inner;  /* pointers to compatible types */
  printf("%d\n", outer->y);
}
