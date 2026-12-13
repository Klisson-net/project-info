/* One-off comparison of the C23 <tgmath.h> macros that glibc 2.39 has, built
 * with GCC 13 natively (glibc's <tgmath.h>, __builtin_tgmath) and with the
 * Klisson overlay for WebAssembly. Prints, for each call, the type of the
 * result and its value as a double. long double arguments are values that
 * the x87 format and binary128 both hold. fromfp and its relatives print
 * values only: glibc 2.39 still returns intmax_t (before C23).
 * SPDX-License-Identifier: MIT-0 */
#include <stdio.h>
#include <tgmath.h>

#define T(e) _Generic((e), float: "float", double: "double", long double: "long double", default: "other")
#define SHOW(e) printf("%-48s %-12s %a\n", #e, T(e), (double)(e))
#define VALUE(e) printf("%-48s %a\n", #e, (double)(e))

int main(void) {
  float f = 2.5f;
  double d = -3.25;
  long double l = 0x1.8p-3L;
  int i = 7;
  /* one generic argument */
  SHOW(roundeven(f)); SHOW(roundeven(d)); SHOW(roundeven(l)); SHOW(roundeven(i));
  SHOW(nextup(f)); SHOW(nextup(d)); SHOW(nextup(i));
  SHOW(nextdown(f)); SHOW(nextdown(d)); SHOW(nextdown(i));
  SHOW(exp10(f)); SHOW(exp10(d)); SHOW(exp10(i));
  printf("%-48s %ld\n", "llogb(0x1p16000L)", llogb(0x1p16000L));
  printf("%-48s %ld %ld %ld\n", "llogb(f), llogb(d), llogb(i)", llogb(f), llogb(d), llogb(i));
  VALUE(fromfp(f, FP_INT_UPWARD, 8)); VALUE(fromfp(d, FP_INT_DOWNWARD, 8));
  VALUE(ufromfp(f, FP_INT_TONEAREST, 8)); VALUE(fromfpx(d, FP_INT_TOWARDZERO, 8));
  VALUE(ufromfpx(l, FP_INT_TONEARESTFROMZERO, 8)); VALUE(fromfp(i, FP_INT_UPWARD, 8));
  /* two generic arguments */
  SHOW(fmaximum(f, f)); SHOW(fmaximum(f, d)); SHOW(fmaximum(f, l)); SHOW(fmaximum(f, i));
  SHOW(fmaximum(i, i)); SHOW(fmaximum(l, i)); SHOW(fminimum(d, i)); SHOW(fminimum(f, 1));
  SHOW(fmaximum_mag(f, d)); SHOW(fminimum_mag(f, d)); SHOW(fmaximum_num(f, i));
  SHOW(fminimum_num(i, f)); SHOW(fmaximum_mag_num(d, l)); SHOW(fminimum_mag_num(f, f));
  /* narrowing */
  SHOW(fadd(1.0L, 0x1p-24L + 0x1p-60L)); SHOW(fadd(1.0, 0x1p-24)); SHOW(fadd(f, i));
  SHOW(fsub(1.0L, -0x1p-24L - 0x1p-60L)); SHOW(fmul(1.0L + 0x1p-24L + 0x1p-60L, 1));
  SHOW(fdiv(1.0L + 0x1p-24L + 0x1p-60L, 1)); SHOW(ffma(1.0L, 0x1p-24L + 0x1p-60L, 1.0f));
  SHOW(fsqrt(0x1.000002000001p0L + 0x1p-60L)); SHOW(fsqrt(f));
  SHOW(dadd(1.0L, 0x1p-53L + 0x1p-63L)); SHOW(dadd(1.0, 0x1p-53)); SHOW(dadd(f, i));
  SHOW(dsub(1.0L, -0x1p-53L - 0x1p-63L)); SHOW(dmul(1.0L + 0x1p-53L + 0x1p-63L, 1));
  SHOW(ddiv(1.0L + 0x1p-53L + 0x1p-63L, 1)); SHOW(dfma(1.0L, 0x1p-53L + 0x1p-63L, 1.0f));
  SHOW(dsqrt(d * d)); SHOW(dsqrt(i));
  return 0;
}
