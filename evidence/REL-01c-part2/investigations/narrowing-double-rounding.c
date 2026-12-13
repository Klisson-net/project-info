#include <math.h>
#include <stdio.h>
#include <float.h>
int main(void) {
  /* double rounding hard case: 1 + 2^-24 + 2^-60 -> 1 + 2^-23 */
  printf("%a %a\n", fadd(1.0, 0x1p-24 + 0x1p-60), (float)(1.0 + (0x1p-24 + 0x1p-60)));
  printf("%a\n", fsub(1.0, -0x1p-24 - 0x1p-60));
  /* mul hard case: (1 + 2^-24 - 2^-52)(1 + 2^-52) = 1 + 2^-24 + 2^-76 - 2^-104 */
  double x = 1 + 0x1p-24 - 0x1p-52, y = 1 + 0x1p-52;
  printf("%a %a\n", fmul(x, y), (float)(x * y));
  printf("fdiv %a %a\n", fdiv(1.0, 3.0), fdivl(1.0L, 3.0L));
  printf("fsqrt %a %a %a\n", fsqrt(2.0), fsqrtl(2.0L), dsqrtl(2.0L));
  printf("ffma %a %a\n", ffma(x, y, -1.0), dfmal(x, y, -1.0L));
  printf("daddl %a %a\n", daddl(1.0L, 0x1p-53L + 0x1p-100L), (double)(1.0L + (0x1p-53L + 0x1p-100L)));
  printf("special %a %a %a %a %a %a\n", fadd(-0.0, -0.0), fadd(0.0, -0.0), fmul(-0.0, 5), fdiv(1, -0.0), fsqrt(-0.0), fsqrt(-1));
  printf("tiny %a %a %a\n", fmul(0x1p-75, 0x1p-75), fmul(0x1p-75, 0x1p-75 * (1 + 0x1p-52)), ffma(0x1p-600, 0x1p-600, 0x1p-150));
  printf("%a %a\n", ffma(0x1p-600, -0x1p-600, 1.0 + 0x1p-24), ffma(0x1p-600, 0x1p-600, 1.0 + 0x1p-24));
  printf("ovf %a %a\n", fadd(FLT_MAX, 0x1p103), fadd(FLT_MAX, 0x1p103 * (1 - 0x1p-30)));
  return 0;
}
