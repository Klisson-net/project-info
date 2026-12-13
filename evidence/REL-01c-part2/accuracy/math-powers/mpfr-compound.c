#include <mpfr.h>
#include <stdio.h>
int main(void) {
  mpfr_t r, x, a, hp;
  mpfr_init2(r, 24); mpfr_init2(x, 24); mpfr_init2(a, 200); mpfr_init2(hp, 400);
  mpfr_set_str(x, "0x1.fffffep-1", 16, MPFR_RNDN);
  int t = mpfr_compound_si(r, x, -2, MPFR_RNDN);
  mpfr_printf("mpfr_compound_si(0x1.fffffep-1, -2) at 24 bits = %Ra (ternary %d)\n", r, t);
  mpfr_add_ui(a, x, 1, MPFR_RNDN);          /* exact */
  mpfr_pow_si(hp, a, -2, MPFR_RNDN);
  mpfr_printf("(1 + x)^-2 at 400 bits = %Ra\n", hp);
  mpfr_set(r, hp, MPFR_RNDN);
  mpfr_printf("rounded to 24 bits = %Ra\n", r);
  mpfr_set_prec(r, 53); mpfr_set_prec(x, 53);
  mpfr_set_str(x, "0x1.fffffffffffffp-1", 16, MPFR_RNDN);
  t = mpfr_compound_si(r, x, -2, MPFR_RNDN);
  mpfr_printf("mpfr_compound_si(0x1.fffffffffffffp-1, -2) at 53 bits = %Ra\n", r);
  mpfr_add_ui(a, x, 1, MPFR_RNDN);
  mpfr_pow_si(hp, a, -2, MPFR_RNDN);
  mpfr_set(r, hp, MPFR_RNDN);
  mpfr_printf("pow_si(1 + x, -2) rounded to 53 bits = %Ra\n", r);
  return 0;
}
