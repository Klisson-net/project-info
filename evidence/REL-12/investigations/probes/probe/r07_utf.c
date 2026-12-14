#include <stdio.h>
int main(void) {
#ifdef __STDC_UTF_32__
  printf("utf32 %d\n", __STDC_UTF_32__);
#endif
#ifdef __STDC_UTF_16__
  printf("utf16 %d\n", __STDC_UTF_16__);
#endif
#if true
  puts("#if true");
#endif
  printf("%d\n", true + true);
}
