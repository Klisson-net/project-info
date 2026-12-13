#include <fenv.h>
#include <stdio.h>
int main(void) {
#ifdef FE_INVALID
  puts("FE_INVALID defined");
#else
  puts("FE_INVALID not defined");
#endif
#ifdef FE_ALL_EXCEPT
  printf("FE_ALL_EXCEPT = %d\n", FE_ALL_EXCEPT);
#endif
  return 0;
}
