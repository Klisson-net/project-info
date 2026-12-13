#!/bin/bash
# Full `pnpm check` with the Annex F items no longer optional (the rule must
# fail), then the file is restored and a clean run regenerates INVENTORY.md.
export PATH=/opt/node-v26.14.0-linux-x64/bin:$PATH
cd /home/user/website_ide/packages/c23-compat
cp inventory.ts /tmp/rel01c5/faults/inventory.ts.orig
python3 - <<'PY'
p = 'inventory.ts'
s = open(p).read()
old = 'note: "Optional: Annex F only, for implementations that define __STDC_IEC_60559_BFP__.",'
assert s.count(old) == 1
open(p, 'w').write(s.replace(old, 'note: "Annex F only, for implementations that define __STDC_IEC_60559_BFP__.",'))
PY
node scripts/check.ts > /dev/null 2> /tmp/rel01c5/faults/check-rule-fault.log; echo "exit $?" >> /tmp/rel01c5/faults/check-rule-fault.log
cp /tmp/rel01c5/faults/inventory.ts.orig inventory.ts
cmp inventory.ts /tmp/rel01c5/faults/inventory.ts.orig && echo restored >> /tmp/rel01c5/faults/check-rule-fault.log
(time node scripts/check.ts --markdown > /tmp/rel01c5/INVENTORY.ver.md 2> /tmp/rel01c5/check-ver.log; echo "exit $?" >> /tmp/rel01c5/check-ver.log) 2> /tmp/rel01c5/check-ver.time
