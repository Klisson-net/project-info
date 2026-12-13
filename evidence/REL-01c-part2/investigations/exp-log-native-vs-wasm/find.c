#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#ifdef NATIVE
float log10p1f(float);
#endif
int main(void) {
  /* hash per block of 2^26 bit patterns, sampled every 64th */
  for (uint64_t block = 0; block < 64; block++) {
    uint64_t h = 1469598103934665603u;
    for (uint64_t b = block << 26; b < (block + 1) << 26; b += 64) {
      uint32_t bits = (uint32_t)b;
      float x;
      memcpy(&x, &bits, 4);
      if (isnan(x)) continue;
      float y = log10p1f(x);
      uint32_t r;
      memcpy(&r, &y, 4);
      if (isnan(y)) r = 0x7fc00000;
      h = (h ^ r) * 1099511628211u;
    }
    printf("%llu %016llx\n", (unsigned long long)block, (unsigned long long)h);
  }
  return 0;
}
