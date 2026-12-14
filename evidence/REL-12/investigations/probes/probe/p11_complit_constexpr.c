#include <stdio.h>
int main(void) { constexpr int a = (constexpr int){5}; printf("%d\n", a); }
