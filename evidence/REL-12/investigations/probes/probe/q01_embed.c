#include <stdio.h>
static const unsigned char data[] = {
#embed "hello.txt"
};
static const char text[] = {
#embed "hello.txt" suffix(, '\0')
};
const int lim[] = {
#embed "hello.txt" limit(2)
};
const int e[] = {
#embed "empty.bin" if_empty(-1)
};
int main(void) {
  printf("%zu %d %s %zu %d\n", sizeof data, data[0], text, sizeof lim / sizeof lim[0], e[0]);
#if __has_embed("hello.txt") == __STDC_EMBED_FOUND__
  puts("found");
#endif
#if __has_embed("empty.bin") == __STDC_EMBED_EMPTY__
  puts("empty");
#endif
#if __has_embed("missing.bin") == __STDC_EMBED_NOT_FOUND__
  puts("missing");
#endif
  printf("%d %d %d\n", __STDC_EMBED_NOT_FOUND__, __STDC_EMBED_FOUND__, __STDC_EMBED_EMPTY__);
}
