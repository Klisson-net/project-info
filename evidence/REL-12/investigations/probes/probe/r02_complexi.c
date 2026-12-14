#include <complex.h>
#include <stdio.h>
int main(void) { typeof(_Complex_I) z = 0; z = 2.0f; printf("%g\n", (double)crealf(z)); printf("%d\n", _Generic(&(typeof(_Complex_I)){0}, float _Complex *: 1, const float _Complex *: 2, default: 0)); }
