#include <stdio.h>
#include <stddef.h>
int main(void) { int *p = nullptr; nullptr_t n = nullptr; void *q = n; printf("%d %d %zu %d\n", p == nullptr, q == nullptr, sizeof(nullptr_t), _Generic(nullptr, nullptr_t: 1, default: 0)); }
