#include <math.h>
#include <stdio.h>
int main(void) {
#ifdef iseqsig
  puts("iseqsig defined");
#else
  puts("iseqsig not defined");
#endif
  printf("math_errhandling = %d, MATH_ERRNO = %d, MATH_ERREXCEPT = %d\n", math_errhandling, MATH_ERRNO, MATH_ERREXCEPT);
#ifdef FE_INVALID
  puts("FE_INVALID defined");
#else
  puts("FE_INVALID not defined (math.h)");
#endif
  return 0;
}
