/* exp2m1 and exp2m1f at every integer from -1100 to 1100, after the separate
 * integer path was removed: against MPFR. */
#include <math.h>
#include <mpfr.h>
#include <stdio.h>
double exp2m1(double);
float exp2m1f(float);
int main(void) {
  mpfr_t r, a;
  mpfr_init2(a, 64);
  int wrong = 0, n = 0;
  for (int k = -1100; k <= 1100; k++, n++) {
    mpfr_init2(r, 53);
    mpfr_set_si(a, k, MPFR_RNDN);
    mpfr_set_emin(-1073); mpfr_set_emax(1024);
    int t = mpfr_exp2m1(r, a, MPFR_RNDN);
    t = mpfr_check_range(r, t, MPFR_RNDN);
    mpfr_subnormalize(r, t, MPFR_RNDN);
    double want = mpfr_get_d(r, MPFR_RNDN), got = exp2m1(k);
    if (got != want) { printf("exp2m1(%d) = %a, want %a\n", k, got, want); wrong++; }
    mpfr_set_prec(r, 24);
    mpfr_set_emin(-148); mpfr_set_emax(128);
    t = mpfr_exp2m1(r, a, MPFR_RNDN);
    t = mpfr_check_range(r, t, MPFR_RNDN);
    mpfr_subnormalize(r, t, MPFR_RNDN);
    float wantf = mpfr_get_flt(r, MPFR_RNDN), gotf = exp2m1f((float)k);
    if (gotf != wantf) { printf("exp2m1f(%d) = %a, want %a\n", k, gotf, wantf); wrong++; }
    mpfr_clear(r);
  }
  printf("%d integers, %d wrong results\n", n, wrong);
  return wrong != 0;
}
