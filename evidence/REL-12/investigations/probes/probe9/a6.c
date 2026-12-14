#include <stdlib.h>
[[noreturn]] static void stop(int status) { if (status == 0) exit(status); }
int main(void) { stop(0); }
