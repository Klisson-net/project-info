#include <stdio.h>
static double sum(size_t rows, const double m[][3]) { double s = 0; for (size_t r = 0; r < rows; r++) for (size_t c = 0; c < 3; c++) s += m[r][c]; return s; }
int main(void) {
  double m[2][3] = {{1, 2, 3}, {4, 5, 6}};
  printf("%g\n", sum(2, m));
  const double (*view)[3] = m;
  printf("%g\n", view[1][2]);
  void *v = view; (void)v;
}
