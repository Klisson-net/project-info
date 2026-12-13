#!/bin/bash
# Repo-wide checks, as CI runs them; logs in $1.
export PATH=/opt/node-v26.14.0-linux-x64/bin:$PATH
OUT=$1; mkdir -p $OUT; cd /home/user/website_ide
: > $OUT/summary.txt
run() { local name=$1; shift; local t0=$(date +%s); "$@" > $OUT/$name.log 2>&1; local rc=$?; echo "$name exit $rc ($(( $(date +%s) - t0 )) s)" >> $OUT/summary.txt; }
run format pnpm format:check
run lint pnpm lint
run typecheck pnpm typecheck
run test pnpm test
run bundle-verify pnpm --filter @klisson/toolchain bundle
run crosscheck pnpm --filter @klisson/c23-compat crosscheck
run accuracy pnpm --filter @klisson/c23-compat accuracy
echo done >> $OUT/summary.txt
