#include <stdio.h>
#include <stdarg.h>
int count(...) ;
static int sum(int n, ...) { va_list ap; va_start(ap); int s = 0; for (int i = 0; i < n; i++) s += va_arg(ap, int); va_end(ap); return s; }
static int only(...) { va_list ap; va_start(ap); int first = va_arg(ap, int); va_end(ap); return first; }
static int unnamed(int, int b) { return b; }
static int noparams() { return 7; }
int main(void) {
  printf("%d %d %d %d\n", sum(3, 1, 2, 3), only(42), unnamed(1, 2), noparams());
  { goto end; int x = 1; (void)x; end: }
  label: int y = 2; (void)y;
  if (0) goto label;
  printf("%d\n", 1);
}
