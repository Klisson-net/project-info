/* Hashes the results of the five float functions on every 64th float, so that
 * the WebAssembly build (overlay) and the native build of explog.c can be
 * compared. */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#ifdef NATIVE
float exp2m1f(float), exp10m1f(float), log2p1f(float), log10p1f(float), __klisson_c23_exp10f(float);
#define EXP10F __klisson_c23_exp10f
#else
#define EXP10F exp10f
#endif
int main(void) {
  float (*f[])(float) = {exp2m1f, exp10m1f, EXP10F, log2p1f, log10p1f};
  const char *names[] = {"exp2m1f", "exp10m1f", "exp10f", "log2p1f", "log10p1f"};
  for (int k = 0; k < 5; k++) {
    uint64_t h = 1469598103934665603u, n = 0;
    for (uint64_t b = 0; b <= 0xffffffffu; b += 64) {
      uint32_t bits = (uint32_t)b;
      float x;
      memcpy(&x, &bits, 4);
      if (isnan(x)) continue;
      float y = f[k](x);
      uint32_t r;
      memcpy(&r, &y, 4);
      if (isnan(y)) r = 0x7fc00000;
      h = (h ^ r) * 1099511628211u;
      n++;
    }
    printf("%s %llu %016llx\n", names[k], (unsigned long long)n, (unsigned long long)h);
  }
  return 0;
}
