#include <tgmath.h>
#include <stdio.h>
#define TYPE(e) _Generic((e), float: "float", double: "double", long double: "long double", default: "other")
enum small : long long { SMALL = 3 };
int main(void) {
  _BitInt(40) b = 2;
  unsigned _BitInt(70) u = 3;
  bool t = true;
  enum small e = SMALL;
  printf("sin(_BitInt(40)) %s %a\n", TYPE(sin(b)), (double)sin(b));
  printf("sqrt(unsigned _BitInt(70)) %s %a\n", TYPE(sqrt(u)), (double)sqrt(u));
  printf("pow(_BitInt(40), 2) %s %a\n", TYPE(pow(b, 2)), (double)pow(b, 2));
  printf("fabs(bool) %s %a\n", TYPE(fabs(t)), (double)fabs(t));
  printf("exp(enum : long long) %s %a\n", TYPE(exp(e)), (double)exp(e));
  printf("atan2(_BitInt(40), 1.0f) %s %a\n", TYPE(atan2(b, 1.0f)), (double)atan2(b, 1.0f));
  return 0;
}
