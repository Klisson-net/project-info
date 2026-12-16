#!/bin/sh
# Exploration only: builds every unit natively against musl with the overlay
# headers (dist/, built for wasm32 by the pinned toolchain) and runs each
# unit's test.c in C23 and C2y, comparing with test.expected.txt.
set -u
SRC=/src
W=${OUT:-/tmp/w}
rm -rf $W; mkdir -p $W/obj
INC=$SRC/dist/c23-compat/include
CC=${CC:-clang}
echo "compiler: $($CC --version | head -1); musl: $(apk list -I musl 2>/dev/null | cut -d' ' -f1); arch: $(uname -m)"
for d in $SRC/units/*/; do
  u=$(basename $d)
  for c in $d/src/*.c; do
    [ -f "$c" ] || continue
    if ! $CC -std=c23 -O2 -Wall -Wextra -pedantic-errors -Werror -isystem $INC -I $d/src -c $c -o $W/obj/$u-$(basename $c .c).o 2>$W/lib-$u-$(basename $c .c).txt; then
      echo "LIBFAIL $u $(basename $c): $(head -c 400 $W/lib-$u-$(basename $c .c).txt | tr '\n' ' ')"
    fi
  done
done
ar rcs $W/libc23compat.a $W/obj/*.o
for d in $SRC/units/*/; do
  u=$(basename $d)
  for std in c23 c2y; do
    if ! $CC -std=$std -pedantic-errors -Wall -Wextra -Werror -isystem $INC $d/test.c $W/libc23compat.a -lm -o $W/$u-$std 2>$W/$u-$std.build.txt; then
      echo "BUILDFAIL $u $std: $(head -c 400 $W/$u-$std.build.txt | tr '\n' ' ')"
      continue
    fi
    $W/$u-$std > $W/$u-$std.out 2>&1; code=$?
    if cmp -s $W/$u-$std.out $d/test.expected.txt; then echo "PASS $u $std"; else echo "DIFF $u $std exit=$code differing=$(diff $W/$u-$std.out $d/test.expected.txt | grep -c '^[<>]') first: $(diff $W/$u-$std.out $d/test.expected.txt | grep '^[<>]' | head -2 | tr '\n' ' ' | head -c 300)"; fi
  done
done
