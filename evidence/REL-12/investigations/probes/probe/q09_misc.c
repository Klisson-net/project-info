#include <stdio.h>
#include <stddef.h>
#include <stdckdint.h>
#include <limits.h>
#include <stdint.h>
int main(void) {
  int r; bool o = ckd_add(&r, INT_MAX, 1); printf("%d %d\n", o, r);
  unsigned char u; o = ckd_mul(&u, 16, 16); printf("%d %u\n", o, u);
  printf("%ld\n", (long)__STDC_VERSION_STDCKDINT_H__);
  printf("%d %d %d\n", INT_WIDTH, LLONG_WIDTH, -INT_MAX - 1 == INT_MIN);
  printf("%d\n", (-1 >> 1) == -1);
  printf("%d\n", UINT8_WIDTH);
  int x = 3; if (x > 5) unreachable(); printf("%d\n", x);
#ifdef __STDC_IEC_60559_BFP__
  puts("BFP");
#endif
#ifdef __STDC_IEC_559__
  puts("IEC559");
#endif
#ifdef __STDC_NO_THREADS__
  puts("no threads");
#endif
#ifdef __STDC_NO_ATOMICS__
  puts("no atomics");
#endif
#ifdef __STDC_UTF_16__
  puts("utf16");
#endif
#ifdef __STDC_IEC_60559_DFP__
  puts("DFP");
#endif
}
