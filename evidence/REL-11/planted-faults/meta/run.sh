#!/bin/bash
# Checks the fault runner's own verdicts: each case changes a faults.json for a
# moment (restored after), runs pnpm faults, and records its exit status.
source /tmp/env26.sh
cd /home/user/c23_compat
out=/tmp/rel11/faults-run/meta
f=units/string-posix-names/faults.json
cp $f $out/faults.json.orig
run() { name=$1; shift; node scripts/faults.ts "$@" > $out/$name.log 2>&1; echo "$name exit=$?" | tee -a $out/summary.txt; tail -2 $out/$name.log; }
: > $out/summary.txt
# 1. A fault no check catches, without a missed note, fails the run.
python3 -c "
import json; p='$f'; d=json.load(open(p))
for x in d['faults']:
    x.pop('missed', None)
json.dump(d, open(p,'w'), indent=2)"
run 1-uncaught-without-note string-posix-names
cp $out/faults.json.orig $f
# 2. A caught fault with a missed note fails the run.
python3 -c "
import json; p='$f'; d=json.load(open(p))
d['faults'][0]['missed'] = 'Pretend no check sees it.'
json.dump(d, open(p,'w'), indent=2)"
run 2-caught-with-note string-posix-names
cp $out/faults.json.orig $f
# 3. Shards split the faults: 1/2 and 2/2 of stdbit and call_once (5 faults).
run 3a-shard-1-of-2 stdbit call_once --shard 1/2 --no-native
run 3b-shard-2-of-2 stdbit call_once --shard 2/2 --no-native
# 4. Without native checks, a fault only K catches is unseen, not a failure.
run 4-no-native-unseen math-exp-log-pow --shard 1/12 --no-native
# 5. Bad arguments and a missing native compiler stop with status 2.
run 5a-bad-shard --shard 3/2
run 5b-unknown-unit no-such-unit
KLISSON_NATIVE_CC=/nonexistent/cc run 5c-no-native-compiler stdbit
# 6. --all lists every check that catches a fault.
run 6-all memset_explicit call_once --all
cmp $f $out/faults.json.orig && echo "faults.json restored"
