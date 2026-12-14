import mpmath as m
m.mp.prec = 400
def rd(v): return float(v)
print("1000 at 5%% a year for 10 years: %.2f" % (1000 * rd((1 + m.mpf(0.05))**10)))
print("pown(2, 10) = %g, pown(-2, 3) = %g, pown(0.5, -2) = %g" % (2.0**10, (-2.0)**3, 0.5**-2))
print("rootn(-8, 3) = %g, while pow(-8, 1.0 / 3) is %s" % (-2.0, "not a number"))
print("rootn(16, 4) = %g, rootn(2, 2) = %g" % (rd(m.root(16, 4)), rd(m.sqrt(2))))
print("powr(2, 0.5) = %g, powr(0, 0) is %s, pow(0, 0) = %g" % (rd(m.mpf(2)**m.mpf(0.5)), "not a number", 1.0))
scale = rd(1 / m.sqrt(25))
print("(3, 4) scaled to length 1: (%g, %g)" % (3 * scale, 4 * scale))
