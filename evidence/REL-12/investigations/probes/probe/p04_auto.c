#include <stdio.h>
int main(void) { auto x = 1.5f; auto y = 'a'; auto s = "hi"; printf("%d %d %d\n", _Generic(x, float: 1, default: 0), _Generic(y, int: 1, default: 0), _Generic(s, char*: 1, default: 0)); }
