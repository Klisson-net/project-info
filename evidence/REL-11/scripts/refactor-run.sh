#!/bin/bash
source /tmp/env26.sh
cd /home/user/c23_compat || exit 1
L=/tmp/rel11/refactor-logs
: > $L/summary.txt
for c in check crosscheck accuracy labs; do
  s=$(date +%s); pnpm $c > $L/$c.log 2>&1; echo "$c exit=$? seconds=$(( $(date +%s) - s ))" >> $L/summary.txt
done
echo done >> $L/summary.txt
