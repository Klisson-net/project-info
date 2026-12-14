#include <stdio.h>
int main(void) {
  bool b = true; static_assert(sizeof(b) == 1); alignas(16) int x = 0; static thread_local int t = 1;
  printf("%d %zu %d %d %d\n", b, alignof(long long), x, t, _Generic(true, bool: 1, default: 0));
  printf("%d %d\n", _Generic(false, bool: 1, int: 2, default: 0), (int)sizeof(true));
#ifdef bool
  puts("bool is a macro");
#endif
}
