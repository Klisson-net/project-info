#!/bin/bash
# The two logarithms, eight ranges, three processes at a time (beside run-all.sh's last exp10f range).
cd /tmp/rel01c3/exhaustive
printf '%s\n' "log2p1f 0x00000000 0x3fffffff 0" "log2p1f 0x40000000 0x7fffffff 1" "log2p1f 0x80000000 0xbfffffff 2" "log2p1f 0xc0000000 0xffffffff 3" \
  "log10p1f 0x00000000 0x3fffffff 0" "log10p1f 0x40000000 0x7fffffff 1" "log10p1f 0x80000000 0xbfffffff 2" "log10p1f 0xc0000000 0xffffffff 3" |
  xargs -P 3 -L 1 sh -c './check "$0" "$1" "$2" > manual-$0.$3.log'
echo done
