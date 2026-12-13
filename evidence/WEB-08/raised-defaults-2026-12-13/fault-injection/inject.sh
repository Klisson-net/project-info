#!/usr/bin/env bash
# Two faults in the run clock, each against the rewritten infinite-loop browser test (Chromium).
set -u
cd /home/user/website_ide
FILE=packages/browser-runtime/src/client.ts
ORIG=$(sha256sum "$FILE" | cut -d' ' -f1)
cp "$FILE" /tmp/w8/raised/fault-injection/client.ts.orig
run_fault () {
  local id="$1" desc="$2" from="$3" to="$4"
  python3 - "$FILE" "$from" "$to" <<'PY'
import sys, pathlib
p = pathlib.Path(sys.argv[1]); s = p.read_text()
assert s.count(sys.argv[2]) == 1, "pattern not found once"
p.write_text(s.replace(sys.argv[2], sys.argv[3]))
PY
  echo "== $id: $desc"
  pnpm build > /tmp/w8/raised/fault-injection/$id-build.log 2>&1 || echo "build failed"
  (cd apps/ide && timeout 600 pnpm exec playwright test e2e/limits.e2e.ts -g "infinite loop" --project=chromium --trace off --retries 0) > /tmp/w8/raised/fault-injection/$id.log 2>&1
  local code=$?
  cp /tmp/w8/raised/fault-injection/client.ts.orig "$FILE"
  if [ $code -ne 0 ]; then echo "   caught (test failed, exit $code)"; else echo "   NOT caught"; fi
  grep -E "Error:|Expected|Received|✘|passed|failed" /tmp/w8/raised/fault-injection/$id.log | head -6 | sed 's/^/   /'
}
run_fault E5 "the run clock never starts" "      startClock(request.limits.runTime);" "      // startClock(request.limits.runTime);"
run_fault E6 "the run clock fires one second early" "      startClock(request.limits.runTime);" "      startClock(request.limits.runTime - 1_000);"
NOW=$(sha256sum "$FILE" | cut -d' ' -f1)
[ "$ORIG" = "$NOW" ] && echo "source restored: sha256 $NOW" || echo "SOURCE DIFFERS"
pnpm build > /tmp/w8/raised/fault-injection/rebuild-clean.log 2>&1 && echo "clean build restored"
