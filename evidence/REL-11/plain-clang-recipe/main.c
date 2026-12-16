/* A C23 program that needs the overlay: <stdbit.h>, %b, memset_explicit,
 * strfromd and the C23 math functions. SPDX-License-Identifier: MIT-0 */
#include <math.h>
#include <stdbit.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
  unsigned value = 0b1011'0000u;
  printf("%b has %u ones, %u trailing zeros\n", value, stdc_count_ones(value),
         stdc_trailing_zeros(value));
  char secret[8] = "hunter2";
  memset_explicit(secret, 0, sizeof secret);
  char text[32];
  strfromd(text, sizeof text, "%.3f", sinpi(0.25));
  printf("secret[0] = %d, sinpi(0.25) = %s, roundeven(2.5) = %.1f\n", secret[0], text,
         roundeven(2.5));
  return EXIT_SUCCESS;
}
