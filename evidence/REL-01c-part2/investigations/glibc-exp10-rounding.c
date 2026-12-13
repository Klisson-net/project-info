#define _GNU_SOURCE
#include <math.h>
#include <mpfr.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static uint64_t s = 88172645463325252u;
static uint64_t next(void) { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return s; }
int main(void) {
  mpfr_t r, a; mpfr_init2(r, 53); mpfr_init2(a, 53);
  long wrong = 0, n = 2000000;
  for (long i = 0; i < n; i++) {
    double x = ((double)(next() >> 11) / 9007199254740992.0) * 600 - 300;
    mpfr_set_d(a, x, MPFR_RNDN);
    mpfr_exp10(r, a, MPFR_RNDN);
    double want = mpfr_get_d(r, MPFR_RNDN), got = exp10(x);
    if (got != want) { if (wrong < 3) printf("exp10(%a) = %a, want %a\n", x, got, want); wrong++; }
  }
  printf("%ld of %ld glibc exp10 results not correctly rounded\n", wrong, n);
  return 0;
}
