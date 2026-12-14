#!/bin/sh
# Scratch: compile each probe with native GCC 14 and Clang 21 (glibc 2.39) with the lab flags.
# Usage: native-findings.sh <file.c>...
echo "# Native compilers, flags: -std=c23 -pedantic-errors -Wall -Wextra -Werror -c"
echo "# $(gcc-14 --version | head -1)"
echo "# $(clang-21 --version | head -1)"
for f in "$@"; do
  for cc in gcc-14 clang-21; do
    if out=$($cc -std=c23 -pedantic-errors -Wall -Wextra -Werror -c "$f" -o /tmp/x.o 2>&1); then
      echo "=== $(basename "$f") $cc: compiles"
    else
      echo "=== $(basename "$f") $cc: refused"
    fi
    printf '%s\n' "$out" | grep -v '^$'
  done
done
