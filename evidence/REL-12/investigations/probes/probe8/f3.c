#include <stdio.h>
#include <stdarg.h>
static int sum(...) { va_list ap; va_start(ap); int count = va_arg(ap, int); int total = 0; for (int i = 0; i < count; i++) total += va_arg(ap, int); va_end(ap); return total; }
static int sum2(int count, ...) { va_list ap; va_start(ap, count); int total = 0; for (int i = 0; i < count; i++) total += va_arg(ap, int); va_end(ap); return total; }
static int sum3(int count, ...) { va_list ap; va_start(ap); int total = 0; for (int i = 0; i < count; i++) total += va_arg(ap, int); va_end(ap); return total; }
int main(void) { printf("%d %d %d\n", sum(3, 1, 2, 3), sum2(2, 5, 6), sum3(1, 9)); }
