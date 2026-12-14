// GCC 14 with -Wall: strndup's bound is larger than the source string.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
  char *copy = strndup("short", 100);
  if (copy == nullptr) return 1;
  puts(copy);
  free(copy);
}
