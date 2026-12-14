#!/bin/bash
# Scratch: checks before each REL-12 commit. Usage: precommit.sh [lab ids...]
set -euo pipefail
export PATH=/tmp/node26/node-v26.14.0-linux-x64/bin:$PATH
cd /home/user/website_ide
pnpm exec prettier --check packages/c23-compat > /tmp/rel12/prettier.log 2>&1 || { cat /tmp/rel12/prettier.log; echo "PRETTIER FAILED"; exit 1; }
(cd packages/c23-compat && pnpm exec vitest run > /tmp/rel12/vitest.log 2>&1) || { tail -40 /tmp/rel12/vitest.log; echo "VITEST FAILED"; exit 1; }
pnpm lint > /tmp/rel12/lint.log 2>&1 || { tail -20 /tmp/rel12/lint.log; echo "LINT FAILED"; exit 1; }
if [ $# -gt 0 ]; then
  (cd packages/c23-compat && node scripts/labs.ts "$@" > /tmp/rel12/labs.log 2>&1) || { tail -40 /tmp/rel12/labs.log; echo "LABS FAILED"; exit 1; }
fi
grep -E "Tests " /tmp/rel12/vitest.log
echo "precommit OK"
