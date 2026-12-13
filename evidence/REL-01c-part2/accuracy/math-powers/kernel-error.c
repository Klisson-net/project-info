/* Measures the double kernel's log2 error (relative and absolute) and exp2
 * error against MPFR, in the worst configurations for the power functions. */
#include <stdint.h>
#include <stdio.h>
#include <mpfr.h>
#define T double
#define T_BITS uint64_t
#define T_IS_LONG_DOUBLE 0
#define SPLIT (0x1p27 + 1)
#define PAIR pair
#define P(name) pair_##name
static const double EXP_TAIL[] = {1.0 / 6, 1.0 / 24, 1.0 / 120, 1.0 / 720};
static const double LOG_TAIL[] = {1.0 / 3, -1.0 / 4, 1.0 / 5, -1.0 / 6, 1.0 / 7};
#include "kernel.h"

static uint64_t s = 0x123456789abcdefu;
static uint64_t next(void) { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return s; }
static double uniform(void) { return (double)(next() >> 11) * 0x1p-53; }

int main(void) {
  mpfr_t a, r, e, t;
  mpfr_inits2(400, a, r, e, t, (mpfr_ptr)0);
  double worst_rel[4] = {0}, worst_abs[4] = {0};
  const char *names[] = {"a near 2^(+-1/8192) (k=0, |n|<=1)", "a near 2^(+-3/8192)", "a random in [0.7,1.4]", "a random, any exponent"};
  for (int c = 0; c < 4; c++) {
    for (int i = 0; i < 2000000; i++) {
      double sgn = next() & 1 ? 1 : -1, x;
      if (c == 0) x = exp2(sgn * (1.0 / 8192) * (1 + (uniform() - 0.5) * 0x1p-6));
      else if (c == 1) x = exp2(sgn * (3.0 / 8192) * (1 + (uniform() - 0.5) * 0x1p-6));
      else if (c == 2) x = 0.7 + 0.7 * uniform();
      else x = ldexp(0.5 + 0.5 * uniform(), (int)(next() % 2000) - 1000);
      double lo = (c < 2 && (next() & 1)) ? x * 0x1p-60 * (uniform() - 0.5) : 0;
      pair v = pair_log2((pair){x, lo});
      mpfr_set_d(a, x, MPFR_RNDN);
      mpfr_add_d(a, a, lo, MPFR_RNDN);
      mpfr_log2(r, a, MPFR_RNDN);
      mpfr_set_d(e, v.hi, MPFR_RNDN);
      mpfr_add_d(e, e, v.lo, MPFR_RNDN);
      mpfr_sub(e, e, r, MPFR_RNDN);
      double abs_err = fabs(mpfr_get_d(e, MPFR_RNDN));
      double rel = mpfr_zero_p(r) ? 0 : abs_err / fabs(mpfr_get_d(r, MPFR_RNDN));
      if (rel > worst_rel[c]) worst_rel[c] = rel;
      if (abs_err > worst_abs[c]) worst_abs[c] = abs_err;
    }
    printf("log2 %-36s max relative error 2^%.2f, max absolute 2^%.2f\n", names[c], log2(worst_rel[c]), log2(worst_abs[c]));
  }
  /* exp2 kernel: relative error of E 2^e against 2^t for t a pair */
  double worst = 0;
  for (int i = 0; i < 2000000; i++) {
    double th = (uniform() - 0.5) * 2200, tl = th * 0x1p-55 * (uniform() - 0.5);
    pair t = pair_fast_sum(th, tl);
    int ex;
    pair E = pair_exp2(t, &ex);
    mpfr_set_d(a, t.hi, MPFR_RNDN);
    mpfr_add_d(a, a, t.lo, MPFR_RNDN);
    mpfr_exp2(r, a, MPFR_RNDN);
    mpfr_set_d(e, E.hi, MPFR_RNDN);
    mpfr_add_d(e, e, E.lo, MPFR_RNDN);
    mpfr_mul_2si(e, e, ex, MPFR_RNDN);
    mpfr_sub(e, e, r, MPFR_RNDN);
    mpfr_div(e, e, r, MPFR_RNDN);
    double rel = fabs(mpfr_get_d(e, MPFR_RNDN));
    if (rel > worst) worst = rel;
  }
  printf("exp2 for |t| <= 1100: max relative error 2^%.2f\n", log2(worst));
  return 0;
}
