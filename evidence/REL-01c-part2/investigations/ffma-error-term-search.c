/* Native search for ffma cases where dropping the last error term (f)
 * changes the result. Two copies of the unit's template: good and faulty. */
#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define ARG double
#define ARG_BITS uint64_t
#define ARG_MANT DBL_MANT_DIG
#define ARG_MIN_EXP DBL_MIN_EXP
#define ARG_SUFFIX
#define RESULT float
#define NAME(op) good_f##op
#define __klisson_narrow_odd __klisson_narrow_odd_good
#define __klisson_narrow_sum_error __klisson_narrow_sum_error_good
#include "/home/user/website_ide/packages/c23-compat/units/math-narrowing/src/narrowing.h"
#undef NAME
#undef __klisson_narrow_odd
#undef __klisson_narrow_sum_error
#define NAME(op) bad_f##op
#define __klisson_narrow_odd __klisson_narrow_odd_bad
#define __klisson_narrow_sum_error __klisson_narrow_sum_error_bad
#include "bad.h"
static uint64_t state = 88172645463325252ull;
static uint64_t next(void) { state ^= state << 13; state ^= state >> 7; state ^= state << 17; return state; }
static double rnd(int lo, int hi) {
  double m = 1 + (double)(next() >> 12) * 0x1p-52;
  int e = lo + (int)(next() % (uint64_t)(hi - lo + 1));
  return ldexp(next() & 1 ? -m : m, e);
}
int main(void) {
  long found = 0;
  for (long i = 0; i < 20000000 && found < 10; i++) {
    double x = rnd(-5, 5), y = rnd(-5, 5);
    double ph = x * y;
    int k = (int)(next() % 8);
    double z;
    /* z cancels most of the product, leaving pl and a few bits */
    double u = ldexp(1.0, ilogb(ph) - 52);
    switch (k) {
      case 0: z = -ph; break;
      case 1: z = -ph + u * (double)((int64_t)(next() % 64) - 32); break;
      case 2: z = -ph + ldexp(rnd(0, 0), ilogb(ph) - 24 - (int)(next() % 40)); break;
      case 3: z = -(ph + ldexp(1, ilogb(ph) - 25) * (next() & 1 ? 1 : -1)); break;
      case 4: z = rnd(ilogb(ph) - 60, ilogb(ph) - 20); break;
      case 5: z = -ph * (1 + ldexp(1, -(int)(next() % 50))); break;
      default: {
        /* exact result next to a float midpoint m: z = RN(m - x*y) */
        double m = (double)(float)rnd(-3, 3);
        m += ldexp(1, ilogb(m) - 24) * (next() & 1 ? 1 : -1);
        if (k == 7) { x = rnd(-30, 30); y = rnd(-30, 30); }
        z = fma(-x, y, m);
        break;
      }
    }
    float a = good_ffma(x, y, z), b = bad_ffma(x, y, z);
    if (memcmp(&a, &b, sizeof a) != 0) {
      printf("ffma(%a, %a, %a): good %a, faulty %a (case %d)\n", x, y, z, a, b, k);
      found++;
    }
  }
  printf("%ld found\n", found);
}
