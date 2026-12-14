#!/bin/sh
# Scratch: build and run labs natively with gcc-14 (glibc) and clang-21, compare with expected.txt.
# Usage: native.sh <lab dir>...   (outputs in /tmp/rel12/native/)
for dir in "$@"; do
  id=$(basename "$dir")
  flags=$(node -e 'const j=require(process.argv[1]); process.stdout.write((j.linkFlags??[]).filter(f=>f!=="-lc-printscan-long-double").join(" "))' "$dir/lab.json" 2>/dev/null)
  for cc in gcc-14 clang-21; do
    out=/tmp/rel12/native/$cc-$id
    if $cc -std=c23 -pedantic-errors -Wall -Wextra -Werror -I "$dir" "$dir/$id.c" -o "$out" -lm $flags 2>"$out.log"; then
      if (cd "$dir" && "$out") > "$out.txt" 2>&1 && cmp -s "$out.txt" "$dir/expected.txt"; then echo "PASS $cc $id"; else echo "DIFF $cc $id"; diff "$dir/expected.txt" "$out.txt" | head -10; fi
    else echo "BUILD-FAIL $cc $id"; head -5 "$out.log"; fi
  done
done
