#include <stdio.h>
#include <stdarg.h>
static int log_line(const char *format, ...) { va_list args; va_start(args, format); fputs("[log] ", stdout); int n = vprintf(format, args); va_end(args); return n; }
int main(void) { log_line("%d + %d = %d\n", 2, 2, 4); }
