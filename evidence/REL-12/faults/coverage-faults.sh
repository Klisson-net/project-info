#!/bin/bash
# REL-12: plant three faults in the lab coverage, run the check that must catch
# each, then restore the file. Run in packages/c23-compat. Log on stdout.
export PATH=/tmp/node26/node-v26.14.0-linux-x64/bin:$PATH
set -u
backup=$(mktemp -d)
plant() { cp "$1" "$backup/file"; }
restore() { cp "$backup/file" "$1"; }

echo "=== Fault 1: the unreachable lab no longer claims the item it shows (lab.json)"
f=labs/library/unreachable/lab.json; plant $f
sed -i 's/"library": \["unreachable"\]/"library": ["nullptr_t"]/' $f; grep library $f
pnpm exec vitest run test/labs.test.ts 2>&1 | grep -E '×|✓|no lab shows|Tests '; echo "vitest exit ${PIPESTATUS[0]}"
restore $f

echo; echo "=== Fault 2: labs/COVERAGE.md edited by hand (a lab added to the unreachable row)"
f=labs/COVERAGE.md; plant $f
sed -i 's/| \[unreachable\](library\/unreachable) |/| [unreachable](library\/unreachable), [nullptr](language\/nullptr) |/' $f; grep -c 'library/unreachable), \[nullptr\]' $f
pnpm exec vitest run test/labs.test.ts 2>&1 | grep -E '×|Tests '; echo "vitest exit ${PIPESTATUS[0]}"
restore $f

echo; echo "=== Fault 3: the atomic-char8 lab claims char8_t, which nothing provides yet"
f=labs/library/atomic-char8/lab.json; plant $f
sed -i 's/"library": \["atomic_char8_t, ATOMIC_CHAR8_T_LOCK_FREE"\]/"library": ["atomic_char8_t, ATOMIC_CHAR8_T_LOCK_FREE", "char8_t"]/' $f; grep library $f
node scripts/labs.ts 2>&1 | grep -E '^FAIL|failed|passed'; echo "pnpm labs exit ${PIPESTATUS[0]}"
restore $f

echo; echo "=== After restoring"
git -C /home/user/website_ide status --short packages/c23-compat
pnpm exec vitest run test/labs.test.ts 2>&1 | grep -E 'Tests '
rm -r "$backup"
