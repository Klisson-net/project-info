#include <stdio.h>
#include <string.h>
int main(void) {
  auto x = 1.5; auto n = strlen("abc"); auto s = "text"; const int c = 1; auto d = c; d = 2;
  printf("%s %s %s %s\n", _Generic(x, double: "double", default: "?"), _Generic(n, size_t: "size_t", default: "?"),
         _Generic(s, char *: "char *", const char *: "const char *", default: "?"), _Generic(&d, int *: "int *", const int *: "const int *", default: "?"));
}
