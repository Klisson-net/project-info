#!/bin/bash
# Scratch (REL-12 evidence): build every lab from a plain command line with the
# native Clang 21 (not the pinned YoWASP build), the pinned wasi-libc sysroot and
# the overlay from `pnpm build` (dist/), run it with Wasmtime, compare with
# expected.txt, and check that each fail-*.c is refused with its message.
# Usage: plain.sh [lab id...]   Run in packages/c23-compat after `pnpm build`.
set -u
SYSROOT=/tmp/rel12/wasi-sysroot
OUT=/tmp/rel12/plain
CC=clang-21
PY="/tmp/rel12/venv/bin/python -I /tmp/rel12/wasmtime-run.py"
FLAGS=(--target=wasm32-wasip1 --sysroot=$SYSROOT -std=c23 -pedantic-errors -Wall -Wextra -Werror -isystem dist/c23-compat/include)
mkdir -p $OUT
pass=0; fail=0; fpass=0; ffail=0
for dir in labs/language/* labs/library/*; do
  [ -d "$dir" ] || continue
  id=$(basename "$dir")
  if [ $# -gt 0 ] && [[ ! " $* " =~ " $id " ]]; then continue; fi
  link=$(node -e 'const j=require(process.argv[1]); process.stdout.write((j.linkFlags??[]).join(" "))' "$PWD/$dir/lab.json")
  if $CC "${FLAGS[@]}" "$dir/$id.c" dist/c23-compat/lib/libc23compat.a $link -o "$OUT/$id.wasm" 2> "$OUT/$id.build.log" && [ ! -s "$OUT/$id.build.log" ]; then
    $PY "$OUT/$id.wasm" > "$OUT/$id.out.txt" 2> "$OUT/$id.err.txt"; code=$?
    if [ $code -eq 0 ] && [ ! -s "$OUT/$id.err.txt" ] && cmp -s "$OUT/$id.out.txt" "$dir/expected.txt"; then
      echo "PASS $id"; pass=$((pass+1))
    else
      echo "DIFF $id (exit $code)"; diff "$dir/expected.txt" "$OUT/$id.out.txt" | head -6; head -3 "$OUT/$id.err.txt"; fail=$((fail+1))
    fi
  else
    echo "BUILD-FAIL $id"; head -5 "$OUT/$id.build.log"; fail=$((fail+1))
  fi
  for f in "$dir"/fail-*.c; do
    [ -e "$f" ] || continue
    expect=$(sed -n 's|^// expect-error: ||p' "$f" | head -1)
    if $CC "${FLAGS[@]}" -c "$f" -o "$OUT/fail.o" > "$OUT/fail.log" 2>&1; then
      echo "  FAIL-TEST COMPILED $id/$(basename "$f")"; ffail=$((ffail+1))
    elif grep -qF -- "$expect" "$OUT/fail.log"; then
      fpass=$((fpass+1))
    else
      echo "  FAIL-TEST OTHER MESSAGE $id/$(basename "$f"): wanted \"$expect\""; head -3 "$OUT/fail.log"; ffail=$((ffail+1))
    fi
  done
done
echo "Plain command line ($($CC --version | head -1)): labs passed $pass, failed $fail; fail-*.c refused as expected $fpass, otherwise $ffail."
