#include <stdio.h>
int main(void) {
  printf("%d %d %d\n", __has_c_attribute(gnu::unused) > 0, __has_c_attribute(clang::fallthrough) > 0, __has_c_attribute(__nodiscard__) > 0);
#if __has_c_attribute(gnu::cold)
  puts("gnu::cold");
#endif
}
