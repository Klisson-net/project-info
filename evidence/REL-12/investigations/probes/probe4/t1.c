#include <stdio.h>
#include <limits.h>
#include <stdint.h>
enum color : unsigned char { red, green, blue };
enum status : int;
enum big { small = 1, huge = 0x1'0000'0000 };
enum mixed { minus = -1, top = UINT_MAX };
int main(void) {
  printf("%s\n", _Generic(red, unsigned char: "unsigned char", int: "int", default: "other"));
  printf("%s\n", _Generic(red, enum color: "enum color", int: "int", default: "other"));
  printf("%zu\n", sizeof(enum color));
  printf("%s\n", _Generic(small, int: "int", enum big: "enum big", default: "other"));
  printf("%s %zu\n", _Generic(huge, long: "long", long long: "long long", enum big: "enum big", default: "other"), sizeof huge);
  printf("%lld %lld\n", (long long)huge, (long long)minus);
  printf("%s\n", _Generic(top, int: "int", enum mixed: "enum mixed", default: "other"));
  unsigned char c = 255; enum color e = c; e++; printf("e=%d\n", (int)e);
  printf("BITINT_MAXWIDTH %d ULLONG_WIDTH %d INT_WIDTH %d\n", (int)BITINT_MAXWIDTH, ULLONG_WIDTH, INT_WIDTH);
  unsigned _BitInt(4) x = 15;
  printf("%d %s\n", (int)(x + 1), _Generic(x + 1, int: "int", default: "other"));
  printf("%d %s\n", (int)(x + 1uwb), _Generic(x + 1uwb, unsigned _BitInt(4): "ubi4", default: "other"));
  _BitInt(8) s = 100;
  printf("%s\n", _Generic(s * 2, int: "int", _BitInt(8): "bi8", default: "other"));
  printf("%s\n", _Generic(1wb, _BitInt(2): "bi2", default: "other"));
  printf("%s\n", _Generic(255uwb, unsigned _BitInt(8): "ubi8", default: "other"));
  printf("%s\n", _Generic(-1wb, _BitInt(2): "bi2", default: "other"));
}
