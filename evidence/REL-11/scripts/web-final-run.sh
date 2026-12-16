#!/bin/bash
# Runs every website_ide CI command on the working tree (c23-compat served locally).
source /tmp/env26.sh
cd /home/user/website_ide || exit 1
L=/tmp/rel11/web-final
run() {
  name=$1; shift
  start=$(date +%s)
  "$@" > "$L/$name.log" 2>&1
  code=$?
  echo "$name exit=$code seconds=$(( $(date +%s) - start ))" | tee -a "$L/summary.txt"
}
: > "$L/summary.txt"
echo "HEAD $(git rev-parse HEAD) + working tree; node $(node --version); pnpm $(pnpm --version)" > "$L/env.txt"
git status --short | grep -v "^D  packages/c23-compat/" >> "$L/env.txt"
run install pnpm install --frozen-lockfile
run format-check pnpm format:check
run lint pnpm lint
run typecheck pnpm typecheck
run test pnpm test
run build pnpm build
run e2e pnpm test:e2e
echo done >> "$L/summary.txt"
