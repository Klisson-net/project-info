#include <complex.h>
#include <stdio.h>
int main(void) {
  double complex z = CMPLX(1.0, 2.0);
  float complex f = CMPLXF(0.5f, 1.0f);
  printf("%g %g\n", creal(z) + crealf(f), cimag(z));
  return 0;
}
