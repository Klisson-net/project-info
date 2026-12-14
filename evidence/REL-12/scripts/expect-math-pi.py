import mpmath as m
m.mp.prec = 300
pi = float(m.pi)  # double nearest to pi
assert repr(pi) == '3.141592653589793'
def rd(x): return float(x)  # correctly rounded to double
print("%7s  %-20s %s" % ("degrees", "cos, sin of radians", "cospi, sinpi of half-turns"))
for deg in range(0, 360, 90):
    radians = deg * pi / 180  # IEEE double ops in Python
    ht = deg / 180.0
    c = rd(m.cos(m.mpf(radians))); s = rd(m.sin(m.mpf(radians)))
    cp = rd(m.cospi(m.mpf(ht))); sp = rd(m.sinpi(m.mpf(ht)))
    # C23 Annex F: cospi(n + 1/2) = +0, sinpi(+n) = +0
    if cp == 0: cp = 0.0
    if sp == 0: sp = 0.0
    left = "(%g, %g)" % (c, s)
    print("%7d  %-20s (%g, %g)" % (deg, left, cp, sp))
print("tanpi(0.25) = %g, asinpi(1) = %g, acospi(0.5) = %g, atanpi(1) = %g" % (
    rd(m.tan(m.pi/4)), rd(m.asin(1)/m.pi), rd(m.acos(m.mpf(0.5))/m.pi), rd(m.atan(1)/m.pi)))
d = rd(m.atan2(1, -1)/m.pi)
print("direction of (-1, 1): %g half-turns, %g degrees" % (d, d * 180))
