#include <stdio.h>
#include <string.h>
int main(void) {
  double π = 3.14159; int größe = 3; int Δx = 2; int α = 1;
  printf("%g %d %d %d\n", π, größe, Δx, α);
  printf("%zu %zu %zu %zu\n", sizeof u8"é", sizeof u"😀" / sizeof u"😀"[0], sizeof U"😀" / sizeof U"😀"[0], sizeof "é");
  printf("%s %s\n", _Generic(u8"x"[0], unsigned char: "unsigned char", char: "char", default: "?"), _Generic(u8'x', unsigned char: "unsigned char", char: "char", default: "?"));
  printf("%s %s\n", _Generic(u"x"[0], unsigned short: "unsigned short", default: "?"), _Generic(U"x"[0], unsigned int: "unsigned int", default: "?"));
  printf("%d %d\n", __STDC_UTF_16__, __STDC_UTF_32__);
  const unsigned char *s = u8"é€😀"; for (size_t i = 0; s[i]; i++) printf("%02X ", s[i]); puts("");
  printf("%zu\n", sizeof(u8"abc" "def"));
}
