import sys, collections
out = open(sys.argv[1]).read().split('\n')
ver = open(sys.argv[2]).read().split('\n')
stats = collections.OrderedDict()
for o, v in zip(out, ver):
    if not o.strip() or not v.strip(): continue
    name = o.split()[0]
    err, cr = v.split()
    err = float(err); cr = int(cr)
    st = stats.setdefault(name, [0, -1.0, 0, ''])
    st[0] += 1
    if not cr: st[2] += 1
    if err > st[1]: st[1] = err; st[3] = o + ' ' + v
for name in sorted(stats):
    n, mx, ncr, worst = stats[name]
    print(f"{name:9} n={n} max={mx} notCR={ncr} | {worst}")
