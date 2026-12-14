#include <stdio.h>
int *f(void) { return &(static int){42}; }
int main(void) { printf("%d\n", *f()); }
