#define _GNU_SOURCE 1
#include <math.h>
#include <stdio.h>
#include <stdint.h>
static uint64_t s = 0x9E3779B97F4A7C15u;
static uint64_t rnd(void) { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return s; }
static long double rl(long double lo, long double hi) {
  long double u = (long double)(rnd() >> 11) / 9007199254740992.0L + (long double)(rnd() >> 11) / 9007199254740992.0L / 9007199254740992.0L;
  return lo + (hi - lo) * u;
}
#define T1(f, lo, hi) for (int i = 0; i < 200; i++) { long double x = rl(lo, hi); printf(#f " %La = %La\n", x, f(x)); }
#define T2(f, lo, hi, lo2, hi2) for (int i = 0; i < 200; i++) { long double x = rl(lo, hi), y = rl(lo2, hi2); printf(#f " %La %La = %La\n", x, y, f(x, y)); }
int main(void) {
  T1(expl, -10, 10) T1(expm1l, -1, 1) T1(exp2l, -10, 10) T1(exp10l, -5, 5)
  T1(logl, 0.01L, 100) T1(log1pl, -0.5L, 1) T1(log2l, 0.01L, 100) T1(log10l, 0.01L, 100)
  T1(sinl, -10, 10) T1(cosl, -10, 10) T1(tanl, -1.5L, 1.5L)
  T1(asinl, -1, 1) T1(acosl, -1, 1) T1(atanl, -10, 10)
  T1(sinhl, -5, 5) T1(coshl, -5, 5) T1(tanhl, -2, 2) T1(asinhl, -5, 5) T1(acoshl, 1, 10) T1(atanhl, -0.9L, 0.9L)
  T1(cbrtl, -100, 100) T1(sqrtl, 0, 100)
  T2(atan2l, -10, 10, -10, 10) T2(powl, 0.1L, 10, -10, 10) T2(hypotl, -10, 10, -10, 10)
  for (int i = 0; i < 200; i++) { long double x = rl(-10, 10), y = rl(-10, 10), z = rl(-10, 10); printf("fmal %La %La %La = %La\n", x, y, z, fmal(x, y, z)); }
  /* double versions for comparison */
  for (int i = 0; i < 200; i++) { double x = (double)rl(-5, 5); printf("exp10 %a = %a\n", x, exp10(x)); }
  for (int i = 0; i < 200; i++) { double x = (double)rl(-0.5L, 1); printf("log1p %a = %a\n", x, log1p(x)); }
  for (int i = 0; i < 200; i++) { double x = (double)rl(-10, 10); printf("exp2 %a = %a\n", x, exp2(x)); }
  for (int i = 0; i < 200; i++) { float x = (float)rl(-5, 5); printf("exp10f %a = %a\n", x, exp10f(x)); }
  return 0;
}
