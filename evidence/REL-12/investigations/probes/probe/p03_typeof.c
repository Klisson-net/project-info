#include <stdio.h>
int main(void) { const volatile int x = 3; typeof(x) y = 4; typeof_unqual(x) z = 5; z++; printf("%d %d %d\n", y, z, _Generic(&z, int*: 1, default: 0)); typeof(int[3]) a = {1,2,3}; printf("%zu\n", sizeof a); }
