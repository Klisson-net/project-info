#include <tgmath.h>
#include <stdio.h>
int main(void) {
  float f = 2.0f; double d = -0.0; long double l = 1.5L; int i = 3;
  _Complex float a = conj(f); _Complex double b = conj(d); _Complex long double c = conj(l); _Complex double e = conj(i);
  printf("conj(2.0f) = %a %+a\nconj(-0.0) = %a %+a\nconj(1.5L) = %La %+La\nconj(3) = %a %+a\n",
         (double)crealf(a), (double)cimagf(a), creal(b), cimag(b), creall(c), cimagl(c), creal(e), cimag(e));
  return 0;
}
