#include <stdio.h>
#include <limits.h>
enum Color : unsigned char { RED, GREEN = 200, BLUE };
enum Big { SMALL = 1, HUGE = 0x1'0000'0000LL };
int main(void) { printf("%zu %d %zu %d\n", sizeof(enum Color), BLUE, sizeof(enum Big), _Generic(HUGE, long long: 1, long: 2, default: 0)); printf("%d\n", _Generic(RED, enum Color: 1, default: 0)); }
