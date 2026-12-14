#include <stdio.h>
int main(void) {
  bool a = (bool)0.5, b = (bool)-3, c = (bool)0.0;
  printf("%d %d %d %s\n", a, b, c, _Generic(true, bool: "bool", int: "int", default: "other"));
  printf("%d\n", true + true);
#if true
  puts("if true taken");
#endif
#if false
  puts("if false taken");
#endif
  printf("%s\n", _Generic((bool)1, _Bool: "_Bool is bool", default: "different"));
  printf("%zu\n", _Alignof(double) == alignof(double) ? (size_t)1 : (size_t)0);
}
