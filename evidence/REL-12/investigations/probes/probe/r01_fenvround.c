#include <fenv.h>
#include <stdio.h>
int main(void) {
#pragma STDC FENV_ROUND FE_UPWARD
  printf("%d\n", 1);
}
