#define _GNU_SOURCE
#include <math.h>
#include <stdio.h>
#include <time.h>
static double now(void) { struct timespec t; timespec_get(&t, TIME_UTC); return t.tv_sec + t.tv_nsec * 1e-9; }
static volatile double sink; static volatile float sinkf; static volatile long double sinkl;
#define BENCH(label, T, sinkv, call, N, lo, step)                       \
  {                                                                      \
    T acc = 0, x = lo;                                                   \
    double t0 = now();                                                   \
    for (int i = 0; i < N; i++) { acc += call; x += step; }              \
    double t1 = now();                                                   \
    sinkv = acc;                                                         \
    printf("%-10s %8.1f ns\n", label, (t1 - t0) / N * 1e9);             \
  }
int main(void) {
  enum { N = 1000000, M = 20000 };
  BENCH("expm1", double, sink, expm1(x), N, -3.0, 1e-5)
  BENCH("exp2m1", double, sink, exp2m1(x), N, -3.0, 1e-5)
  BENCH("exp10m1", double, sink, exp10m1(x), N, -3.0, 1e-5)
  BENCH("exp10", double, sink, exp10(x), N, -3.0, 1e-5)
  BENCH("log1p", double, sink, log1p(x), N, 0.1, 1e-5)
  BENCH("log2p1", double, sink, log2p1(x), N, 0.1, 1e-5)
  BENCH("log10p1", double, sink, log10p1(x), N, 0.1, 1e-5)
  BENCH("expm1f", float, sinkf, expm1f(x), N, -3.0f, 1e-5f)
  BENCH("exp2m1f", float, sinkf, exp2m1f(x), N, -3.0f, 1e-5f)
  BENCH("log2p1f", float, sinkf, log2p1f(x), N, 0.1f, 1e-5f)
  BENCH("exp2l", long double, sinkl, exp2l(x), M, -3.0L, 1e-3L)
  BENCH("exp2m1l", long double, sinkl, exp2m1l(x), M, -3.0L, 1e-3L)
  BENCH("exp10l", long double, sinkl, exp10l(x), M, -3.0L, 1e-3L)
  BENCH("log2p1l", long double, sinkl, log2p1l(x), M, 0.1L, 1e-3L)
  BENCH("logp1l", long double, sinkl, logp1l(x), M, 0.1L, 1e-3L)
  BENCH("sinl", long double, sinkl, sinl(x), M, 0.1L, 1e-3L)
  return 0;
}
