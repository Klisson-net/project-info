/* Time per call of the power functions (overlay, -std=c23) against pow and powl. */
#include <math.h>
#include <stdio.h>
#include <time.h>
static double now(void) { struct timespec t; timespec_get(&t, TIME_UTC); return t.tv_sec + t.tv_nsec * 1e-9; }
#define TIME(label, N, T, expr)                                                                    \
  do {                                                                                             \
    T acc = 0;                                                                                     \
    double t0 = now();                                                                             \
    for (int i = 0; i < N; i++) { T x = (T)(1.5 + i * 1e-6); acc += expr; }                         \
    double t1 = now();                                                                             \
    printf("%-10s %8.1f ns  (%g)\n", label, (t1 - t0) / N * 1e9, (double)acc);                      \
  } while (0)
int main(void) {
  TIME("pow", 200000, double, pow(x, 7.3));
  TIME("powr", 200000, double, powr(x, 7.3));
  TIME("pown", 200000, double, pown(x, 37));
  TIME("rootn", 200000, double, rootn(x, 5));
  TIME("compoundn", 200000, double, compoundn(x, 37));
  TIME("rsqrt", 200000, double, rsqrt(x));
  TIME("powrf", 200000, float, powrf(x, 7.3f));
  TIME("pownf", 200000, float, pownf(x, 37));
  TIME("powl", 20000, long double, powl(x, 7.3L));
  TIME("powrl", 20000, long double, powrl(x, 7.3L));
  TIME("pownl", 20000, long double, pownl(x, 37));
  TIME("rootnl", 20000, long double, rootnl(x, 5));
  TIME("compoundnl", 20000, long double, compoundnl(x, 37));
  TIME("rsqrtl", 20000, long double, rsqrtl(x));
  TIME("exp2l", 20000, long double, exp2l(x));
  return 0;
}
