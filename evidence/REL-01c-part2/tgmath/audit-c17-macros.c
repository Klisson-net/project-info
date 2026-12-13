/* Scratch audit: each C17 type-generic macro of Clang's <tgmath.h> against the
 * function C23 7.27 says it invokes, for every standard argument type, on
 * special and ordinary values; results compared bit for bit. */
#include <tgmath.h>
#include <stdio.h>
#include <string.h>
static int failures, calls;
#define SAME(a, b) (memcmp(&(a), &(b), sizeof(a)) == 0)
static const double V[] = {-0.0, 0.0, -1.0 / 0.0, 1.0 / 0.0, __builtin_nan(""), -2.5, 0.5, 3.0, 1e300, -7.25, 0x1p-1074};
#define NV (sizeof V / sizeof V[0])
/* One generic real parameter: macro(x) vs fn##f / fn / fn##l. */
#define R1(fn)                                                                                     \
  for (unsigned i = 0; i < NV; i++) {                                                              \
    float xf = (float)V[i]; double xd = V[i]; long double xl = V[i]; int xi = (int)(i * 3) - 7;    \
    typeof(fn##f(xf)) a1 = fn(xf), b1 = (fn##f)(xf);                                               \
    typeof((fn)(xd)) a2 = fn(xd), b2 = (fn)(xd);                                                   \
    typeof(fn##l(xl)) a3 = fn(xl), b3 = (fn##l)(xl);                                               \
    typeof((fn)(xd)) a4 = fn(xi), b4 = (fn)((double)xi);                                           \
    calls += 4;                                                                                    \
    if (!SAME(a1, b1)) { failures++; printf("FAIL %s(float %a)\n", #fn, (double)xf); }             \
    if (!SAME(a2, b2)) { failures++; printf("FAIL %s(double %a)\n", #fn, xd); }                    \
    if (!SAME(a3, b3)) { failures++; printf("FAIL %s(long double %La)\n", #fn, xl); }              \
    if (!SAME(a4, b4)) { failures++; printf("FAIL %s(int %d)\n", #fn, xi); }                       \
  }
/* Complex arguments for the p8 macros: macro(z) vs c##fn##f / c##fn / c##fn##l. */
#define C1(fn)                                                                                     \
  for (unsigned i = 0; i < NV; i++) for (unsigned j = 0; j < NV; j += 3) {                         \
    _Complex float zf = (float)V[i] + (float)V[j] * I; _Complex double zd = V[i] + V[j] * I;       \
    _Complex long double zl = (long double)V[i] + (long double)V[j] * I;                           \
    typeof(c##fn##f(zf)) a1 = fn(zf), b1 = (c##fn##f)(zf);                                         \
    typeof(c##fn(zd)) a2 = fn(zd), b2 = (c##fn)(zd);                                               \
    typeof(c##fn##l(zl)) a3 = fn(zl), b3 = (c##fn##l)(zl);                                         \
    calls += 3;                                                                                    \
    if (!SAME(a1, b1)) { failures++; printf("FAIL %s(cfloat %a%+ai)\n", #fn, (double)crealf(zf), (double)cimagf(zf)); } \
    if (!SAME(a2, b2)) { failures++; printf("FAIL %s(cdouble %a%+ai)\n", #fn, creal(zd), cimag(zd)); } \
    if (!SAME(a3, b3)) { failures++; printf("FAIL %s(cldouble %La%+Lai)\n", #fn, creall(zl), cimagl(zl)); } \
  }
/* Complex-only macros with real arguments: macro(x) vs fn##f(x) etc. (x converted to complex). */
#define K1(fn)                                                                                     \
  for (unsigned i = 0; i < NV; i++) {                                                              \
    float xf = (float)V[i]; double xd = V[i]; long double xl = V[i]; int xi = (int)(i * 3) - 7;    \
    typeof((fn##f)(xf)) a1 = fn(xf), b1 = (fn##f)(xf);                                             \
    typeof((fn)(xd)) a2 = fn(xd), b2 = (fn)(xd);                                                   \
    typeof((fn##l)(xl)) a3 = fn(xl), b3 = (fn##l)(xl);                                             \
    typeof((fn)(xd)) a4 = fn(xi), b4 = (fn)((double)xi);                                           \
    calls += 4;                                                                                    \
    if (!SAME(a1, b1)) { failures++; printf("FAIL %s(float %a)\n", #fn, (double)xf); }             \
    if (!SAME(a2, b2)) { failures++; printf("FAIL %s(double %a)\n", #fn, xd); }                    \
    if (!SAME(a3, b3)) { failures++; printf("FAIL %s(long double %La)\n", #fn, xl); }              \
    if (!SAME(a4, b4)) { failures++; printf("FAIL %s(int %d)\n", #fn, xi); }                       \
  }
/* Complex-only macros with complex arguments. */
#define K2(fn)                                                                                     \
  for (unsigned i = 0; i < NV; i++) for (unsigned j = 0; j < NV; j += 3) {                         \
    _Complex float zf = (float)V[i] + (float)V[j] * I; _Complex double zd = V[i] + V[j] * I;       \
    _Complex long double zl = (long double)V[i] + (long double)V[j] * I;                           \
    typeof((fn##f)(zf)) a1 = fn(zf), b1 = (fn##f)(zf);                                             \
    typeof((fn)(zd)) a2 = fn(zd), b2 = (fn)(zd);                                                   \
    typeof((fn##l)(zl)) a3 = fn(zl), b3 = (fn##l)(zl);                                             \
    calls += 3;                                                                                    \
    if (!SAME(a1, b1)) { failures++; printf("FAIL %s(cfloat)\n", #fn); }                           \
    if (!SAME(a2, b2)) { failures++; printf("FAIL %s(cdouble)\n", #fn); }                          \
    if (!SAME(a3, b3)) { failures++; printf("FAIL %s(cldouble)\n", #fn); }                         \
  }
/* Two generic real parameters, mixed types. */
#define R2(fn)                                                                                     \
  for (unsigned i = 0; i < NV; i++) for (unsigned j = 0; j < NV; j++) {                            \
    float xf = (float)V[i]; double yd = V[j]; long double yl = V[j]; int yi = (int)j - 4;          \
    typeof((fn)(1.0, 1.0)) a1 = fn(xf, yd), b1 = (fn)((double)xf, yd);                             \
    typeof((fn##l)(1.0L, 1.0L)) a2 = fn(xf, yl), b2 = (fn##l)((long double)xf, yl);                \
    typeof((fn)(1.0, 1.0)) a3 = fn(xf, yi), b3 = (fn)((double)xf, (double)yi);                     \
    typeof((fn##f)(1.0f, 1.0f)) a4 = fn(xf, (float)yd), b4 = (fn##f)(xf, (float)yd);               \
    calls += 4;                                                                                    \
    if (!SAME(a1, b1)) { failures++; printf("FAIL %s(float, double)\n", #fn); }                   \
    if (!SAME(a2, b2)) { failures++; printf("FAIL %s(float, long double)\n", #fn); }              \
    if (!SAME(a3, b3)) { failures++; printf("FAIL %s(float, int)\n", #fn); }                      \
    if (!SAME(a4, b4)) { failures++; printf("FAIL %s(float, float)\n", #fn); }                    \
  }

static void more(void) {
  for (unsigned i = 0; i < NV; i++) for (unsigned j = 0; j < NV; j++) {
    float xf = (float)V[i]; double yd = V[j]; long double yl = V[j]; int n = (int)j - 5;
    #define CMP(a, b, what) do { typeof(b) a_ = (a), b_ = (b); calls++; if (!SAME(a_, b_)) { failures++; printf("FAIL %s [%u,%u]\n", what, i, j); } } while (0)
    CMP(fma(xf, yd, xf), (fma)((double)xf, yd, (double)xf), "fma(f,d,f)");
    CMP(fma(xf, xf, yl), (fmal)((long double)xf, (long double)xf, yl), "fma(f,f,l)");
    CMP(fma(xf, (float)yd, xf), (fmaf)(xf, (float)yd, xf), "fma(f,f,f)");
    CMP(fma(n, xf, n), (fma)((double)n, (double)xf, (double)n), "fma(i,f,i)");
    int e1 = 0, e2 = 0;
    CMP(frexp(xf, &e1), (frexpf)(xf, &e2), "frexp(f)"); if (e1 != e2) { failures++; printf("FAIL frexp exp\n"); }
    CMP(frexp(yl, &e1), (frexpl)(yl, &e2), "frexp(l)");
    CMP(frexp(n, &e1), (frexp)((double)n, &e2), "frexp(i)");
    CMP(ldexp(xf, n), (ldexpf)(xf, n), "ldexp(f)"); CMP(ldexp(yl, n), (ldexpl)(yl, n), "ldexp(l)"); CMP(ldexp(n, n), (ldexp)((double)n, n), "ldexp(i)");
    CMP(scalbn(xf, n), (scalbnf)(xf, n), "scalbn(f)"); CMP(scalbln(yd, (long)n), (scalbln)(yd, (long)n), "scalbln(d)"); CMP(scalbln(yl, (long)n), (scalblnl)(yl, (long)n), "scalbln(l)");
    CMP(nexttoward(xf, yl), (nexttowardf)(xf, yl), "nexttoward(f)"); CMP(nexttoward(yd, yl), (nexttoward)(yd, yl), "nexttoward(d)"); CMP(nexttoward(n, yl), (nexttoward)((double)n, yl), "nexttoward(i)");
    int q1 = 0, q2 = 0;
    CMP(remquo(xf, yd, &q1), (remquo)((double)xf, yd, &q2), "remquo(f,d)"); if (q1 != q2) { failures++; printf("FAIL remquo quo\n"); }
    CMP(remquo(xf, (float)yd, &q1), (remquof)(xf, (float)yd, &q2), "remquo(f,f)");
    CMP(remquo(n, yl, &q1), (remquol)((long double)n, yl, &q2), "remquo(i,l)");
    _Complex float zf = xf + (float)yd * I; _Complex double zd = (double)xf + yd * I; _Complex long double zl = (long double)xf + yl * I;
    CMP(fabs(zf), (cabsf)(zf), "fabs(cf)"); CMP(fabs(zd), (cabs)(zd), "fabs(cd)"); CMP(fabs(zl), (cabsl)(zl), "fabs(cl)");
    CMP(pow(zf, xf), (cpowf)(zf, xf), "pow(cf,f)"); CMP(pow(zf, yd), (cpow)(zf, yd), "pow(cf,d)"); CMP(pow(xf, zl), (cpowl)(xf, zl), "pow(f,cl)");
    CMP(pow(n, zf), (cpow)((double)n, zf), "pow(i,cf)"); CMP(pow(zd, zf), (cpow)(zd, zf), "pow(cd,cf)");
  }
}
int main(void) {
  more();
  R1(acos) R1(asin) R1(atan) R1(acosh) R1(asinh) R1(atanh) R1(cos) R1(sin) R1(tan) R1(cosh) R1(sinh) R1(tanh)
  R1(exp) R1(log) R1(sqrt) R1(fabs) R1(cbrt) R1(ceil) R1(erf) R1(erfc) R1(exp2) R1(expm1) R1(floor)
  R1(lgamma) R1(log10) R1(log1p) R1(log2) R1(logb) R1(nearbyint) R1(rint) R1(round) R1(tgamma) R1(trunc)
  R1(ilogb) R1(llrint) R1(llround) R1(lrint) R1(lround)
  C1(acos) C1(asin) C1(atan) C1(acosh) C1(asinh) C1(atanh) C1(cos) C1(sin) C1(tan) C1(cosh) C1(sinh) C1(tanh)
  C1(exp) C1(log) C1(sqrt)
  K1(carg) K1(cimag) K1(creal) K1(conj) K1(cproj)
  K2(carg) K2(cimag) K2(creal) K2(conj) K2(cproj)
  R2(pow) R2(atan2) R2(copysign) R2(fdim) R2(fmax) R2(fmin) R2(fmod) R2(hypot) R2(nextafter) R2(remainder)
  printf("%d calls, %d failures\n", calls, failures);
  return 0;
}
