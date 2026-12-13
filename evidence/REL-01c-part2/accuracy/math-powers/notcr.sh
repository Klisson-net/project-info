#!/bin/bash
# Prints the accuracy lines of the unit that are not correctly rounded (MPFR verdict 0), with their error.
export PATH=/opt/node-v26.14.0-linux-x64/bin:$PATH
cd /home/user/website_ide/packages/c23-compat
node /tmp/scratch/run.ts units/math-exp-log-pow/accuracy.c --overlay --std=c23 > /tmp/rel01c3/pow/lines.txt 2>/dev/null
/tmp/rel01c3/pow/mpfr-reference < /tmp/rel01c3/pow/lines.txt > /tmp/rel01c3/pow/verdicts.txt
paste -d' ' /tmp/rel01c3/pow/verdicts.txt /tmp/rel01c3/pow/lines.txt | awk '$2 == 0' | grep -v "^[0-9.]* 0 logp1[f ]" | head -${1:-20}
