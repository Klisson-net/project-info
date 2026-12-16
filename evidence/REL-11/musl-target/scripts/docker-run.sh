#!/bin/sh
# usage: run.sh <name> <snapshot dir> <command...>  (runs in the arm64 musl image)
name=$1; snap=$2; shift 2
start=$(date +%s)
docker run --rm --platform linux/arm64 -v "$snap":/src -v /tmp/rel11/musl/run5:/out -w /src \
  -e C23_COMPAT_TARGET=native -e C23_COMPAT_CC=clang-21 -e KLISSON_NATIVE_CC=clang-21 \
  c23-musl-min:arm64 sh -c "$* > /out/$name.log 2>&1; echo \$? > /out/$name.exit"
echo "seconds=$(( $(date +%s) - start ))" > /tmp/rel11/musl/run5/$name.time
