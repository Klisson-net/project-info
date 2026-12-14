#include <stdio.h>
static int classify(int x) {
  switch (x) {
  case 0:
    int doubled = 2 * x;
    printf("%d\n", doubled);
    break;
  default:
    printf("other\n");
  }
  if (x > 1) goto done;
  printf("small\n");
done:
}
static void f(void) {
  int n = 0;
again:
  int square = n * n;
  if (++n < 3) goto again;
  printf("%d\n", square);
  {
    goto end;
  end:
  }
}
int main(void) { classify(0); classify(5); f(); }
