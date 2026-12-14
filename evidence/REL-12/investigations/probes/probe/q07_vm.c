#include <stdio.h>
static double total(int rows, int cols, double m[rows][cols]) { double t = 0; for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) t += m[r][c]; return t; }
int main(void) {
  double m[2][3] = {{1, 2, 3}, {4, 5, 6}};
  printf("%g\n", total(2, 3, m));
  int n = 3; int (*p)[n] = nullptr; (void)p;
#ifdef __STDC_NO_VLA__
  puts("no vla");
#else
  puts("vla");
#endif
  const int (*cp)[3] = (int (*)[3])m; (void)cp;
  int a[2][3] = {}; const int (*q)[3] = a; printf("%d\n", q[1][2]);
}
