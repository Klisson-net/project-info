#include <stdatomic.h>
#include <stdio.h>
#include <uchar.h>
int main(void) {
  printf("ATOMIC_CHAR8_T_LOCK_FREE %d\n", ATOMIC_CHAR8_T_LOCK_FREE);
  printf("ATOMIC_CHAR_LOCK_FREE %d\n", ATOMIC_CHAR_LOCK_FREE);
  printf("ATOMIC_CHAR16_T_LOCK_FREE %d\n", ATOMIC_CHAR16_T_LOCK_FREE);
  atomic_char8_t c = u8'a';
  _Atomic(unsigned char) *p = &c;
  (void)p;
  printf("%d %zu\n", atomic_load(&c), sizeof c);
  printf("is_lock_free %d\n", atomic_is_lock_free(&c));
  printf("same type as _Atomic unsigned char: %d\n", _Generic(&c, _Atomic(unsigned char) *: 1, default: 0));
  printf("u8'a' type unsigned char: %d\n", _Generic(u8'a', unsigned char: 1, default: 0));
#ifdef __STDC_VERSION_UCHAR_H__
  puts("uchar version defined");
#endif
  return 0;
}
