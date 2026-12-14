from fractions import Fraction as F
import struct, mpmath as m
m.mp.prec = 400
def to_f32(q):
    """Round an exact rational (or mpf) to the nearest binary32, ties to even."""
    q = F(q) if not isinstance(q, m.mpf) else F(*m.mpf(q).man_exp) if False else q
    if isinstance(q, m.mpf):
        man, exp = q.man_exp
        q = F(int(man)) * (F(2) ** int(exp))
    if q == 0: return 0.0
    sign = -1 if q < 0 else 1
    q = abs(q)
    e = 0
    while q >= 2: q /= 2; e += 1
    while q < 1: q *= 2; e -= 1
    # 24 significant bits; ignore subnormals/overflow (not needed here)
    scaled = q * 2**23
    n = scaled.numerator // scaled.denominator
    rem = scaled - n
    if rem > F(1, 2) or (rem == F(1, 2) and n % 2 == 1): n += 1
    return sign * float(F(n) / 2**23 * F(2)**e)
def g9(x): return "%.9g" % x
y = float.fromhex("0x1.0000000000001p-24")
one_plus_y_double = 1 + y  # IEEE double add
print("(float)(1 + y) = %s, fadd(1, y) = %s" % (g9(to_f32(F(one_plus_y_double))), g9(to_f32(1 + F(y)))))
print("(float)fma(1, 1, y) = %s, ffma(1, 1, y) = %s" % (g9(to_f32(F(one_plus_y_double))), g9(to_f32(1 + F(y)))))
print("fsub(0.3, 0.1) = %s, fmul(0.1, 3) = %s" % (g9(to_f32(F(0.3) - F(0.1))), g9(to_f32(F(0.1) * 3))))
print("fdiv(1, 3) = %s, fsqrt(2) = %s" % (g9(to_f32(F(1, 3))), g9(to_f32(m.sqrt(2)))))
f32 = lambda v: struct.unpack('f', struct.pack('f', v))[0]  # 0.1 etc: double then float is fine here (decimal literal 0.1f is correctly rounded by the compiler; check below)
vals = [to_f32(F("0.1")), to_f32(F("0.2")), to_f32(F("0.4"))]
assert vals == [f32(0.1), f32(0.2), f32(0.4)]
s = sum(F(v) for v in vals)
print("mean of 0.1f, 0.2f and 0.4f: %s" % g9(to_f32(s / 3)))
