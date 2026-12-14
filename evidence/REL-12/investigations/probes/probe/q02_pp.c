#include <stdio.h>
#define LOG(fmt, ...) printf("[log] " fmt "\n" __VA_OPT__(,) __VA_ARGS__)
#define FEATURE
int main(void) {
#ifdef NOTHING
  puts("no");
#elifdef FEATURE
  puts("elifdef");
#endif
#ifdef FEATURE
#elifndef OTHER
#endif
#if __has_include(<stdbit.h>)
  puts("has stdbit");
#endif
#if __has_include(<nonexistent.h>)
  puts("bad");
#endif
  LOG("plain"); LOG("x=%d", 3);
  printf("%ld %ld %ld %ld %ld\n", (long)__has_c_attribute(nodiscard), (long)__has_c_attribute(deprecated), (long)__has_c_attribute(fallthrough), (long)__has_c_attribute(maybe_unused), (long)__has_c_attribute(noreturn));
  printf("%ld %ld %ld\n", (long)__has_c_attribute(__nodiscard__), (long)__has_c_attribute(gnu::unused), (long)__has_c_attribute(_Noreturn));
  printf("%ld\n", (long)__STDC_VERSION__);
}
