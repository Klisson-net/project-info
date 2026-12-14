#include <stdio.h>
#include <stdlib.h>
static void fill(size_t rows, size_t columns, double grid[rows][columns]) {
  for (size_t r = 0; r < rows; r++) for (size_t c = 0; c < columns; c++) grid[r][c] = (double)(10 * r + c);
}
int main(void) {
  size_t rows = 3, columns = 4;
  double (*grid)[columns] = malloc(sizeof(double[rows][columns]));
  if (grid == nullptr) return 1;
  fill(rows, columns, grid);
  printf("%zu\n", sizeof *grid / sizeof(double));
  free(grid);
}
