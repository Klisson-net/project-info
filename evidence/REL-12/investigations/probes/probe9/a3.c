#pragma clang diagnostic error "-Wimplicit-fallthrough"
#include <stdio.h>
static void f(int n) { switch (n) { case 1: puts("one"); case 2: puts("two"); break; default: break; } }
int main(void) { f(1); return 0; }
