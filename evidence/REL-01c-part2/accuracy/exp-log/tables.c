/* Prints 2^(i/64) and 2^(j/4096), i, j = 0..63, and the constants of unit
 * math-exp-log-pow, each as a long double pair: hi = the value rounded to 113
 * bits, lo = the rest rounded to 113 bits. */
#include <mpfr.h>
#include <stdio.h>
static void pair(const char *prefix, mpfr_t v) {
  mpfr_t hi, lo, r;
  mpfr_inits2(113, hi, lo, (mpfr_ptr)0);
  mpfr_init2(r, 2000);
  mpfr_set(hi, v, MPFR_RNDN);
  mpfr_sub(r, v, hi, MPFR_RNDN);
  mpfr_set(lo, r, MPFR_RNDN);
  mpfr_printf("%s(%RaL, %RaL)\n", prefix, hi, lo);
  mpfr_clears(hi, lo, r, (mpfr_ptr)0);
}
int main(void) {
  mpfr_t v, q;
  mpfr_inits2(2000, v, q, (mpfr_ptr)0);
  for (int i = 0; i < 64; i++) {
    mpfr_set_si(q, i, MPFR_RNDN);
    mpfr_div_ui(q, q, 64, MPFR_RNDN);
    mpfr_exp2(v, q, MPFR_RNDN);
    pair("T1", v);
  }
  for (int j = 0; j < 64; j++) {
    mpfr_set_si(q, j, MPFR_RNDN);
    mpfr_div_ui(q, q, 4096, MPFR_RNDN);
    mpfr_exp2(v, q, MPFR_RNDN);
    pair("T2", v);
  }
  mpfr_const_log2(v, MPFR_RNDN); pair("LN2", v);
  mpfr_ui_div(v, 1, v, MPFR_RNDN); pair("LOG2E", v);
  mpfr_set_ui(v, 10, MPFR_RNDN); mpfr_log(v, v, MPFR_RNDN); pair("LN10", v);
  mpfr_ui_div(v, 1, v, MPFR_RNDN); pair("LOG10E", v);
  mpfr_set_ui(v, 10, MPFR_RNDN); mpfr_log2(v, v, MPFR_RNDN); pair("LOG2_10", v);
  mpfr_set_ui(v, 2, MPFR_RNDN); mpfr_log10(v, v, MPFR_RNDN); pair("LOG10_2", v);
  return 0;
}
