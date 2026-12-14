#include <stdio.h>
struct S { int a; };
struct S { int a; };
int main(void) { struct S s = {1}; printf("%d\n", s.a); }
