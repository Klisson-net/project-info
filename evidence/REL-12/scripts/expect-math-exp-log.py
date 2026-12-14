import mpmath as m
m.mp.prec = 400
def rd(v): return float(v)
print("exp10(3) = %g, 6 dB = %g times" % (rd(m.mpf(10)**3), rd(m.mpf(10)**(m.mpf(6/20.0)))))
x = 1e-15
X = m.mpf(x)
print("for x = %g:" % x)
def row(name1, v1, name2, v2): print("  %-14s = %-12s %-10s = %s" % (name1, "%g" % v1, name2, "%g" % v2))
one_plus = 1 + x  # double addition
print("  exp2(x) - 1    = %-12s exp2m1(x)  = %s" % ("%g" % (rd(m.mpf(2)**X) - 1), "%g" % rd(m.mpf(2)**X - 1)))
print("  exp10(x) - 1   = %-12s exp10m1(x) = %s" % ("%g" % (rd(m.mpf(10)**X) - 1), "%g" % rd(m.mpf(10)**X - 1)))
print("  log(1 + x)     = %-12s logp1(x)   = %s" % ("%g" % rd(m.log(m.mpf(one_plus))), "%g" % rd(m.log(1 + X))))
print("  log2(1 + x)    = %-12s log2p1(x)  = %s" % ("%g" % rd(m.log(m.mpf(one_plus), 2)), "%g" % rd(m.log(1 + X, 2))))
print("  log10(1 + x)   = %-12s log10p1(x) = %s" % ("%g" % rd(m.log10(m.mpf(one_plus))), "%g" % rd(m.log10(1 + X))))
print("exp2m1(10) = %g, log2p1(1) = %g, log10p1(99) = %g" % (rd(m.mpf(2)**10 - 1), rd(m.log(2, 2)), rd(m.log10(100))))
