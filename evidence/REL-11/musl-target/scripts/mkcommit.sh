#!/bin/bash
# usage: mkcommit.sh cNN — copies the commit's files from the final snapshot
# (or, for @file, from the intermediate folder) into the split worktree,
# runs the quick checks and commits with msgs/cNN.txt plus the trailers.
set -euo pipefail
id=$1
final=/tmp/rel11/musl/snap7
inter=/tmp/rel11/musl/intermediate
wt=/tmp/rel11/split
line=$(grep "^$id " /tmp/rel11/musl/commit-files.txt)
cd "$wt"
for f in ${line#* }; do
  if [[ $f == @* ]]; then src="$inter/${f#@}"; f=${f#@}; else src="$final/$f"; fi
  mkdir -p "$(dirname "$f")"
  cp "$src" "$f"
  git add -- "$f"
done
source /tmp/env26.sh
{
  pnpm format:check && pnpm lint && pnpm typecheck && pnpm test
} > "/tmp/rel11/musl/msgs/$id.checks.log" 2>&1 || { echo "CHECKS FAILED for $id"; tail -30 "/tmp/rel11/musl/msgs/$id.checks.log"; exit 1; }
grep -E 'Tests +[0-9]+ passed' "/tmp/rel11/musl/msgs/$id.checks.log" || true
msg=$(cat "/tmp/rel11/musl/msgs/$id.txt")
printf '%s\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\nClaude-Session: https://claude.ai/code/session_01N9N6ny982t4j5UocbHhB6T\n' "$msg" > "/tmp/rel11/musl/msgs/$id.full.txt"
GIT_AUTHOR_NAME=SLAKER GIT_AUTHOR_EMAIL=13105005+S-L-A-K-E-R@users.noreply.github.com \
GIT_COMMITTER_NAME=SLAKER GIT_COMMITTER_EMAIL=13105005+S-L-A-K-E-R@users.noreply.github.com \
  git commit --quiet -F "/tmp/rel11/musl/msgs/$id.full.txt"
git log --oneline -1
git status --short | head -5
