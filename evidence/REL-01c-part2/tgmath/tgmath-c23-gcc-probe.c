#include <tgmath.h>
#include <stdio.h>
#define T(e) _Generic((e), float: "float", double: "double", long double: "long double", long: "long", default: "other")
int main(void) {
  float f = 1.5f; double d = 1.5; long double l = 1.5L; int i = 1;
#ifdef roundeven
  printf("roundeven macro: %s %s %s %s\n", T(roundeven(f)), T(roundeven(d)), T(roundeven(l)), T(roundeven(i)));
#endif
#ifdef fmaximum
  printf("fmaximum macro: %s %s %s %s\n", T(fmaximum(f, f)), T(fmaximum(f, i)), T(fmaximum(f, l)), T(fmaximum(i, i)));
#endif
#ifdef fromfp
  printf("fromfp macro: %s %s %s\n", T(fromfp(f, FP_INT_UPWARD, 10)), T(fromfp(d, FP_INT_UPWARD, 10)), T(fromfp(i, FP_INT_UPWARD, 10)));
#endif
#ifdef nextup
  printf("nextup macro: %s %s\n", T(nextup(f)), T(nextup(i)));
#endif
#ifdef llogb
  printf("llogb macro: %s\n", T(llogb(f)));
#endif
#ifdef fadd
  printf("fadd macro: %s %s; dadd: %s\n", T(fadd(d, d)), T(fadd(l, l)), T(dadd(d, d)));
#endif
#ifdef exp10
  printf("exp10 macro: %s %s\n", T(exp10(f)), T(exp10(i)));
#endif
#ifdef sinpi
  printf("sinpi macro\n");
#endif
  printf("done\n");
  return 0;
}
