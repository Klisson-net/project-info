#!/bin/bash
# REL-12 final checks on the branch head, as CI runs them, plus the plain
# command line run of every lab; logs and exit codes in $1.
export PATH=/tmp/node26/node-v26.14.0-linux-x64/bin:$PATH
OUT=$1; mkdir -p $OUT; cd /home/user/website_ide
echo "branch head $(git rev-parse --short HEAD) ($(git log -1 --format=%s))" > $OUT/summary.txt
run() { local name=$1; shift; local t0=$(date +%s); "$@" > $OUT/$name.log 2>&1; local rc=$?; echo "$name exit $rc ($(( $(date +%s) - t0 )) s)" >> $OUT/summary.txt; }
run format pnpm format:check
run lint pnpm lint
run typecheck pnpm typecheck
run workspace-test pnpm test
run bundle-verify pnpm --filter @klisson/toolchain bundle
cd packages/c23-compat
run c23-compat-check sh -c 'node scripts/check.ts --markdown > /tmp/rel12/INVENTORY.final.md'
cmp -s /tmp/rel12/INVENTORY.final.md INVENTORY.md && echo "INVENTORY.md identical to pnpm check --markdown" >> $OUT/summary.txt || echo "INVENTORY.md DIFFERS" >> $OUT/summary.txt
run c23-compat-labs sh -c 'node scripts/labs.ts --markdown > /tmp/rel12/COVERAGE.final.md'
cmp -s /tmp/rel12/COVERAGE.final.md labs/COVERAGE.md && echo "labs/COVERAGE.md identical to pnpm labs --markdown" >> $OUT/summary.txt || echo "labs/COVERAGE.md DIFFERS" >> $OUT/summary.txt
run c23-compat-build node scripts/build.ts
run labs-plain-command-line /tmp/rel12/plain.sh
echo done >> $OUT/summary.txt
