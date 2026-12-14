#include <fenv.h>
int main(void) {
#pragma STDC FENV_ROUND FE_TONEAREST
  return 0;
}
