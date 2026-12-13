#!/bin/bash
# Every float argument of the five functions, four processes at a time.
cd /tmp/rel01c3/exhaustive
for f in exp2m1f exp10m1f exp10f log2p1f log10p1f; do
  ./check $f 0x00000000 0x3fffffff > $f.0.log &
  ./check $f 0x40000000 0x7fffffff > $f.1.log &
  ./check $f 0x80000000 0xbfffffff > $f.2.log &
  ./check $f 0xc0000000 0xffffffff > $f.3.log &
  wait
  cat $f.?.log
done
echo done
