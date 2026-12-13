#include <errno.h>
#include <math.h>
#include <stdio.h>
int main(void) {
#ifdef iseqsig
  volatile double n = NAN;
  errno = 0;
  int r = iseqsig(n, 1.0);
  printf("glibc iseqsig defined: iseqsig(NaN, 1) = %d, errno = %d (EDOM %d), math_errhandling %d\n", r, errno, EDOM, math_errhandling);
  printf("iseqsig(0.0, -0.0) = %d, iseqsig(1.0f, 1.0L) = %d, iseqsig(0.1f, 0.1) = %d\n", iseqsig(0.0, -0.0), iseqsig(1.0f, 1.0L), iseqsig(0.1f, 0.1));
#else
  puts("glibc iseqsig not defined");
#endif
  return 0;
}
