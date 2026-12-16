#!/bin/bash
# Runs every CI command of the c23_compat branch from a fresh clone, one log per step.
source /tmp/env26.sh
cd /tmp/rel11/fresh || exit 1
L=/tmp/rel11/fresh-logs
run() {
  name=$1; shift
  start=$(date +%s)
  "$@" > "$L/$name.log" 2>&1
  code=$?
  end=$(date +%s)
  echo "$name exit=$code seconds=$((end-start))" | tee -a "$L/summary.txt"
}
: > "$L/summary.txt"
echo "commit $(git rev-parse HEAD) node $(node --version) pnpm $(pnpm --version) clang $(clang --version | head -1)" > "$L/env.txt"
run install pnpm install --frozen-lockfile
run format-check pnpm format:check
run lint pnpm lint
run typecheck pnpm typecheck
run test pnpm test
run check pnpm check
run labs pnpm labs
run pack-release pnpm pack:release
run crosscheck pnpm crosscheck
run accuracy pnpm accuracy
git status --short > "$L/git-status-after.txt"
echo done >> "$L/summary.txt"
