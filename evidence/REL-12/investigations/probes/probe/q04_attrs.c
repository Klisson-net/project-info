#include <stdio.h>
#include <stdlib.h>
[[deprecated("use g")]] static int f(void) { return 1; }
[[nodiscard("check it")]] static int g(void) { return 2; }
[[noreturn]] static void die(void) { exit(0); }
static int sw(int x) { int r = 0; switch (x) { case 1: r += 1; [[fallthrough]]; case 2: r += 2; break; default: break; } return r; }
int main(void) { [[maybe_unused]] int unused = 0; [[maybe_unused]] lbl:; int r = g(); printf("%d %d %d\n", r, sw(1), sw(2)); if (r == 3) die(); [[gnu::unused]] int z; [[__maybe_unused__]] int w; [[maybe_unused, maybe_unused]] int dup; return 0; }
