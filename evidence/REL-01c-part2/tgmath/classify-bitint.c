#include <stdio.h>
#define K(e) printf("%-28s %d\n", #e, __builtin_classify_type(e))
enum e : long long { E };
struct s { int a; };
int main(void) {
  _BitInt(40) b = 0; unsigned _BitInt(1) u1 = 0; unsigned _BitInt(70) u70 = 0; _BitInt(128) big = 0;
  K(b); K(u1); K(u70); K(big); K((char)0); K(0); K(0ULL); K((bool)0); K(E); K((__int128)0);
  K(0.0f); K(0.0); K(0.0L); K((_Complex double)0); K((__fp16 *)0); K((struct s){0}); K("x");
  static_assert(__builtin_classify_type(b) == __builtin_classify_type((unsigned _BitInt(1))0));
  static_assert(__builtin_classify_type(0) != __builtin_classify_type((unsigned _BitInt(1))0));
  printf("%d\n", __BITINT_MAXWIDTH__);
  return 0;
}
