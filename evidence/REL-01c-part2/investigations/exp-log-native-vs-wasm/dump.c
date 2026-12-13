#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#ifdef NATIVE
float log10p1f(float);
#endif
int main(void) {
  for (uint64_t b = 14ull << 26; b < 15ull << 26; b += 64) {
    uint32_t bits = (uint32_t)b;
    float x;
    memcpy(&x, &bits, 4);
    float y = log10p1f(x);
    printf("%a %a\n", (double)x, (double)y);
  }
  return 0;
}
