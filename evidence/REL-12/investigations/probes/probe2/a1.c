#include <stdio.h>
int main(void) {
  printf("reproducible %ld unsequenced %ld nodiscard %ld deprecated %ld fallthrough %ld maybe_unused %ld noreturn %ld _Noreturn %ld\n",
    (long)__has_c_attribute(reproducible), (long)__has_c_attribute(unsequenced), (long)__has_c_attribute(nodiscard),
    (long)__has_c_attribute(deprecated), (long)__has_c_attribute(fallthrough), (long)__has_c_attribute(maybe_unused),
    (long)__has_c_attribute(noreturn), (long)__has_c_attribute(_Noreturn));
}
