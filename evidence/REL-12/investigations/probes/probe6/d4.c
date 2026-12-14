#include <stdio.h>
constexpr int size = 4;
static int table[size];
constexpr double pi = 3.141592653589793;
static const double tau = 2 * pi;
struct point { int x, y; };
constexpr struct point origin = {0, 0};
static_assert(origin.x == 0 && size == 4);
int main(void) {
  for (int i = 0; i < size; i++) table[i] = i * i;
  switch (table[2]) { case size: puts("four"); break; default: puts("other"); }
  printf("%g %d\n", tau, origin.y);
  constexpr unsigned char max = 255;
  printf("%d\n", max);
  constexpr float half = 0.5f;
  printf("%g\n", half);
  constexpr char text[] = "hi";
  printf("%s %zu\n", text, sizeof text);
}
