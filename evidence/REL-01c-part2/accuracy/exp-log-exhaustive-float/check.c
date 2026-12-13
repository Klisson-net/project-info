/* Exhaustive check of the float functions of unit math-exp-log-pow, built
 * natively from the unit's explog.c: every float argument, against a long
 * double (x87, 64-bit) reference from glibc, and MPFR when the reference is
 * within 2^-48 of halfway between two floats.
 * usage: check <function> <first bits> <last bits> */
#define _GNU_SOURCE
#include <math.h>
#include <mpfr.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

float exp2m1f(float), exp10m1f(float), log2p1f(float), log10p1f(float), __klisson_c23_exp10f(float);

static const long double LN2L = 0x1.62e42fefa39ef358p-1L, LN10L = 0x1.26bb1bbb5551582ep+1L,
                         LOG2EL = 0x1.71547652b82fe178p+0L, LOG10EL = 0x1.bcb7b1526e50e32ap-2L;

static long double ref80(int f, float x) {
  long double X = x;
  switch (f) {
    case 0: return fabsl(X) < 1 ? expm1l(X * LN2L) : exp2l(X) - 1;
    case 1: return fabsl(X) < 0.25L ? expm1l(X * LN10L) : exp10l(X) - 1;
    case 2: return exp10l(X);
    case 3: return fabsl(X) < 0.5L ? log1pl(X) * LOG2EL : log2l(1 + X);
    default: return fabsl(X) < 0.5L ? log1pl(X) * LOG10EL : log10l(1 + X);
  }
}

static float exact(int f, float x) {
  mpfr_t r, a;
  mpfr_init2(r, 24);
  mpfr_init2(a, 24);
  mpfr_set_flt(a, x, MPFR_RNDN);
  int t;
  switch (f) {
    case 0: t = mpfr_exp2m1(r, a, MPFR_RNDN); break;
    case 1: t = mpfr_exp10m1(r, a, MPFR_RNDN); break;
    case 2: t = mpfr_exp10(r, a, MPFR_RNDN); break;
    case 3: t = mpfr_log2p1(r, a, MPFR_RNDN); break;
    default: t = mpfr_log10p1(r, a, MPFR_RNDN); break;
  }
  mpfr_subnormalize(r, t, MPFR_RNDN);
  float v = mpfr_get_flt(r, MPFR_RNDN);
  mpfr_clears(r, a, (mpfr_ptr)0);
  return v;
}

int main(int argc, char **argv) {
  static const char *names[] = {"exp2m1f", "exp10m1f", "exp10f", "log2p1f", "log10p1f"};
  float (*ours[])(float) = {exp2m1f, exp10m1f, __klisson_c23_exp10f, log2p1f, log10p1f};
  int f = -1;
  for (int i = 0; i < 5; i++)
    if (!strcmp(argv[1], names[i])) f = i;
  uint64_t first = strtoull(argv[2], 0, 0), last = strtoull(argv[3], 0, 0);
  mpfr_set_emin(-148);
  mpfr_set_emax(128);
  uint64_t checked = 0, viaMpfr = 0, wrong = 0;
  for (uint64_t b = first; b <= last; b++) {
    uint32_t bits = (uint32_t)b;
    float x;
    memcpy(&x, &bits, 4);
    if (isnan(x)) continue;
    float got = ours[f](x);
    long double v = ref80(f, x);
    float want;
    float lo = (float)(v - fabsl(v) * 0x1p-48L), hi = (float)(v + fabsl(v) * 0x1p-48L);
    if (isinf(v)) want = (float)v; /* beyond the range of the reference itself */
    else if (lo == hi && !isnan(v) && v != 0) want = lo;
    else {
      want = exact(f, x);
      viaMpfr++;
    }
    checked++;
    if (memcmp(&got, &want, 4) != 0 && !(isnan(got) && isnan(want))) {
      if (wrong < 20) printf("%s(%a) = %a, want %a\n", names[f], x, got, want);
      wrong++;
    }
  }
  printf("%s [%#llx, %#llx]: %llu checked, %llu through MPFR, %llu wrong\n", names[f],
         (unsigned long long)first, (unsigned long long)last, (unsigned long long)checked,
         (unsigned long long)viaMpfr, (unsigned long long)wrong);
  return wrong != 0;
}
