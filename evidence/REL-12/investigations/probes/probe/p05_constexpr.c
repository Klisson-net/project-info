#include <stdio.h>
constexpr int N = 4; constexpr double PI2 = 6.28; constexpr unsigned char bytes[] = {1, 2, 3};
struct P { int x, y; }; constexpr struct P origin = {0, 0};
int main(void) { int a[N] = {}; static_assert(N * 2 == 8); printf("%zu %g %d %d\n", sizeof a, PI2, bytes[1], origin.y); }
