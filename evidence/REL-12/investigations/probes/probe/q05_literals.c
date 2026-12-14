#include <stdio.h>
#include <uchar.h>
int main(void) {
  int b = 0b1010'1010; long long big = 1'000'000'000'000; double d = 1'234.5'6;
  printf("%d %lld %g 0x%X\n", b, big, d, 0xFF'FF);
  printf("%d %zu\n", _Generic(u8'a', unsigned char: 1, char: 2, default: 0), sizeof u8'a');
  printf("%d %d\n", _Generic(u8"x"[0], unsigned char: 1, char: 2, default: 0), u8"é"[0]);
  char16_t s16[] = u"€"; char32_t s32[] = U"😀";
  printf("%zu %x %zu %x\n", sizeof s16 / sizeof s16[0], (unsigned)s16[0], sizeof s32 / sizeof s32[0], (unsigned)s32[0]);
  const char *at = "@$`"; printf("%s\n", at);

}
