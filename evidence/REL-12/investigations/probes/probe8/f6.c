#include <stdio.h>
static int handle(int code, void *) { return code * 2; }
int main(void) { printf("%d\n", handle(21, nullptr)); }
