#include <stddef.h>
int main(void) { size_t n = 3; static double (*p)[n]; (void)p; return 0; }
