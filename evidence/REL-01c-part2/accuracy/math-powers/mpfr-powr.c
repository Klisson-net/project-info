#include <mpfr.h>
#include <stdio.h>
int main(void) {
  mpfr_t r, x, y; mpfr_inits2(53, r, x, y, (mpfr_ptr)0);
  double xs[] = {1, 1, 2, 0.5, 0, 1}; double ys[] = {__builtin_nan(""), __builtin_inf(), __builtin_nan(""), 0, 0, 0};
  for (int i = 0; i < 6; i++) {
    mpfr_set_d(x, xs[i], MPFR_RNDN); mpfr_set_d(y, ys[i], MPFR_RNDN);
    mpfr_powr(r, x, y, MPFR_RNDN);
    printf("mpfr_powr(%g, %g) = %g\n", xs[i], ys[i], mpfr_get_d(r, MPFR_RNDN));
  }
  mpfr_set_nan(x); mpfr_set_d(y, 0, MPFR_RNDN); mpfr_powr(r, x, y, MPFR_RNDN);
  printf("mpfr_powr(nan, 0) = %g\n", mpfr_get_d(r, MPFR_RNDN));
  return 0;
}
