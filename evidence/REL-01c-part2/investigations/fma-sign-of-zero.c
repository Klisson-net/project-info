#include <math.h>
#include <stdio.h>
int main(void) {
  volatile double a = -0x1p-600, b = 0x1p-600, z = -0.0, zp = 0.0;
  volatile long double la = -0x1p-9000L, lb = 0x1p-9000L, lz = -0.0L;
  printf("fma(-2^-600, 2^-600, -0) = %a\n", fma(a, b, z));
  printf("fma(-2^-600, 2^-600, +0) = %a\n", fma(a, b, zp));
  printf("fma(-2^-600, 2^-600, -2^-1074) = %a\n", fma(a, b, -0x1p-1074));
  printf("fmal(-2^-9000, 2^-9000, -0) = %La\n", fmal(la, lb, lz));
  printf("fma(-2^-537, 2^-537, -0) = %a\n", fma(-0x1p-537, 0x1p-537, z));
  return 0;
}
