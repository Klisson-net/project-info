/* One-off audit (REL-01c): every identifier of C23 7.12 that does not depend on
 * decimal or _FloatN types (both optional) is declared, defined or linkable. */
#include <math.h>
#include <stdio.h>
#ifndef fpclassify
#error "fpclassify is not a macro"
#endif
#ifndef iscanonical
#error "iscanonical is not a macro"
#endif
#ifndef iseqsig
#error "iseqsig is not a macro"
#endif
#ifndef isfinite
#error "isfinite is not a macro"
#endif
#ifndef isgreater
#error "isgreater is not a macro"
#endif
#ifndef isgreaterequal
#error "isgreaterequal is not a macro"
#endif
#ifndef isinf
#error "isinf is not a macro"
#endif
#ifndef isless
#error "isless is not a macro"
#endif
#ifndef islessequal
#error "islessequal is not a macro"
#endif
#ifndef islessgreater
#error "islessgreater is not a macro"
#endif
#ifndef isnan
#error "isnan is not a macro"
#endif
#ifndef isnormal
#error "isnormal is not a macro"
#endif
#ifndef issignaling
#error "issignaling is not a macro"
#endif
#ifndef issubnormal
#error "issubnormal is not a macro"
#endif
#ifndef isunordered
#error "isunordered is not a macro"
#endif
#ifndef iszero
#error "iszero is not a macro"
#endif
#ifndef signbit
#error "signbit is not a macro"
#endif
#ifndef FP_INFINITE
#error "FP_INFINITE is not a macro"
#endif
#ifndef FP_NAN
#error "FP_NAN is not a macro"
#endif
#ifndef FP_NORMAL
#error "FP_NORMAL is not a macro"
#endif
#ifndef FP_SUBNORMAL
#error "FP_SUBNORMAL is not a macro"
#endif
#ifndef FP_ZERO
#error "FP_ZERO is not a macro"
#endif
#ifndef FP_ILOGB0
#error "FP_ILOGB0 is not a macro"
#endif
#ifndef FP_ILOGBNAN
#error "FP_ILOGBNAN is not a macro"
#endif
#ifndef FP_LLOGB0
#error "FP_LLOGB0 is not a macro"
#endif
#ifndef FP_LLOGBNAN
#error "FP_LLOGBNAN is not a macro"
#endif
#ifndef FP_INT_UPWARD
#error "FP_INT_UPWARD is not a macro"
#endif
#ifndef FP_INT_DOWNWARD
#error "FP_INT_DOWNWARD is not a macro"
#endif
#ifndef FP_INT_TOWARDZERO
#error "FP_INT_TOWARDZERO is not a macro"
#endif
#ifndef FP_INT_TONEARESTFROMZERO
#error "FP_INT_TONEARESTFROMZERO is not a macro"
#endif
#ifndef FP_INT_TONEAREST
#error "FP_INT_TONEAREST is not a macro"
#endif
#ifndef HUGE_VAL
#error "HUGE_VAL is not a macro"
#endif
#ifndef HUGE_VALF
#error "HUGE_VALF is not a macro"
#endif
#ifndef HUGE_VALL
#error "HUGE_VALL is not a macro"
#endif
#ifndef INFINITY
#error "INFINITY is not a macro"
#endif
#ifndef NAN
#error "NAN is not a macro"
#endif
#ifndef MATH_ERRNO
#error "MATH_ERRNO is not a macro"
#endif
#ifndef MATH_ERREXCEPT
#error "MATH_ERREXCEPT is not a macro"
#endif
#ifndef math_errhandling
#error "math_errhandling is not a macro"
#endif
typedef void (*any_function)(void);
static const any_function functions[] = {
    (any_function)&acos,
    (any_function)&acosf,
    (any_function)&acosh,
    (any_function)&acoshf,
    (any_function)&acoshl,
    (any_function)&acosl,
    (any_function)&acospi,
    (any_function)&acospif,
    (any_function)&acospil,
    (any_function)&asin,
    (any_function)&asinf,
    (any_function)&asinh,
    (any_function)&asinhf,
    (any_function)&asinhl,
    (any_function)&asinl,
    (any_function)&asinpi,
    (any_function)&asinpif,
    (any_function)&asinpil,
    (any_function)&atan,
    (any_function)&atan2,
    (any_function)&atan2f,
    (any_function)&atan2l,
    (any_function)&atan2pi,
    (any_function)&atan2pif,
    (any_function)&atan2pil,
    (any_function)&atanf,
    (any_function)&atanh,
    (any_function)&atanhf,
    (any_function)&atanhl,
    (any_function)&atanl,
    (any_function)&atanpi,
    (any_function)&atanpif,
    (any_function)&atanpil,
    (any_function)&canonicalize,
    (any_function)&canonicalizef,
    (any_function)&canonicalizel,
    (any_function)&cbrt,
    (any_function)&cbrtf,
    (any_function)&cbrtl,
    (any_function)&ceil,
    (any_function)&ceilf,
    (any_function)&ceill,
    (any_function)&compoundn,
    (any_function)&compoundnf,
    (any_function)&compoundnl,
    (any_function)&copysign,
    (any_function)&copysignf,
    (any_function)&copysignl,
    (any_function)&cos,
    (any_function)&cosf,
    (any_function)&cosh,
    (any_function)&coshf,
    (any_function)&coshl,
    (any_function)&cosl,
    (any_function)&cospi,
    (any_function)&cospif,
    (any_function)&cospil,
    (any_function)&daddl,
    (any_function)&ddivl,
    (any_function)&dfmal,
    (any_function)&dmull,
    (any_function)&dsqrtl,
    (any_function)&dsubl,
    (any_function)&erf,
    (any_function)&erfc,
    (any_function)&erfcf,
    (any_function)&erfcl,
    (any_function)&erff,
    (any_function)&erfl,
    (any_function)&exp,
    (any_function)&exp10,
    (any_function)&exp10f,
    (any_function)&exp10l,
    (any_function)&exp10m1,
    (any_function)&exp10m1f,
    (any_function)&exp10m1l,
    (any_function)&exp2,
    (any_function)&exp2f,
    (any_function)&exp2l,
    (any_function)&exp2m1,
    (any_function)&exp2m1f,
    (any_function)&exp2m1l,
    (any_function)&expf,
    (any_function)&expl,
    (any_function)&expm1,
    (any_function)&expm1f,
    (any_function)&expm1l,
    (any_function)&fabs,
    (any_function)&fabsf,
    (any_function)&fabsl,
    (any_function)&fadd,
    (any_function)&faddl,
    (any_function)&fdim,
    (any_function)&fdimf,
    (any_function)&fdiml,
    (any_function)&fdiv,
    (any_function)&fdivl,
    (any_function)&ffma,
    (any_function)&ffmal,
    (any_function)&floor,
    (any_function)&floorf,
    (any_function)&floorl,
    (any_function)&fma,
    (any_function)&fmaf,
    (any_function)&fmal,
    (any_function)&fmax,
    (any_function)&fmaxf,
    (any_function)&fmaximum,
    (any_function)&fmaximum_mag,
    (any_function)&fmaximum_mag_num,
    (any_function)&fmaximum_mag_numf,
    (any_function)&fmaximum_mag_numl,
    (any_function)&fmaximum_magf,
    (any_function)&fmaximum_magl,
    (any_function)&fmaximum_num,
    (any_function)&fmaximum_numf,
    (any_function)&fmaximum_numl,
    (any_function)&fmaximumf,
    (any_function)&fmaximuml,
    (any_function)&fmaxl,
    (any_function)&fmin,
    (any_function)&fminf,
    (any_function)&fminimum,
    (any_function)&fminimum_mag,
    (any_function)&fminimum_mag_num,
    (any_function)&fminimum_mag_numf,
    (any_function)&fminimum_mag_numl,
    (any_function)&fminimum_magf,
    (any_function)&fminimum_magl,
    (any_function)&fminimum_num,
    (any_function)&fminimum_numf,
    (any_function)&fminimum_numl,
    (any_function)&fminimumf,
    (any_function)&fminimuml,
    (any_function)&fminl,
    (any_function)&fmod,
    (any_function)&fmodf,
    (any_function)&fmodl,
    (any_function)&fmul,
    (any_function)&fmull,
    (any_function)&frexp,
    (any_function)&frexpf,
    (any_function)&frexpl,
    (any_function)&fromfp,
    (any_function)&fromfpf,
    (any_function)&fromfpl,
    (any_function)&fromfpx,
    (any_function)&fromfpxf,
    (any_function)&fromfpxl,
    (any_function)&fsqrt,
    (any_function)&fsqrtl,
    (any_function)&fsub,
    (any_function)&fsubl,
    (any_function)&hypot,
    (any_function)&hypotf,
    (any_function)&hypotl,
    (any_function)&ilogb,
    (any_function)&ilogbf,
    (any_function)&ilogbl,
    (any_function)&ldexp,
    (any_function)&ldexpf,
    (any_function)&ldexpl,
    (any_function)&lgamma,
    (any_function)&lgammaf,
    (any_function)&lgammal,
    (any_function)&llogb,
    (any_function)&llogbf,
    (any_function)&llogbl,
    (any_function)&llrint,
    (any_function)&llrintf,
    (any_function)&llrintl,
    (any_function)&llround,
    (any_function)&llroundf,
    (any_function)&llroundl,
    (any_function)&log,
    (any_function)&log10,
    (any_function)&log10f,
    (any_function)&log10l,
    (any_function)&log10p1,
    (any_function)&log10p1f,
    (any_function)&log10p1l,
    (any_function)&log1p,
    (any_function)&log1pf,
    (any_function)&log1pl,
    (any_function)&log2,
    (any_function)&log2f,
    (any_function)&log2l,
    (any_function)&log2p1,
    (any_function)&log2p1f,
    (any_function)&log2p1l,
    (any_function)&logb,
    (any_function)&logbf,
    (any_function)&logbl,
    (any_function)&logf,
    (any_function)&logl,
    (any_function)&logp1,
    (any_function)&logp1f,
    (any_function)&logp1l,
    (any_function)&lrint,
    (any_function)&lrintf,
    (any_function)&lrintl,
    (any_function)&lround,
    (any_function)&lroundf,
    (any_function)&lroundl,
    (any_function)&modf,
    (any_function)&modff,
    (any_function)&modfl,
    (any_function)&nan,
    (any_function)&nanf,
    (any_function)&nanl,
    (any_function)&nearbyint,
    (any_function)&nearbyintf,
    (any_function)&nearbyintl,
    (any_function)&nextafter,
    (any_function)&nextafterf,
    (any_function)&nextafterl,
    (any_function)&nextdown,
    (any_function)&nextdownf,
    (any_function)&nextdownl,
    (any_function)&nexttoward,
    (any_function)&nexttowardf,
    (any_function)&nexttowardl,
    (any_function)&nextup,
    (any_function)&nextupf,
    (any_function)&nextupl,
    (any_function)&pow,
    (any_function)&powf,
    (any_function)&powl,
    (any_function)&pown,
    (any_function)&pownf,
    (any_function)&pownl,
    (any_function)&powr,
    (any_function)&powrf,
    (any_function)&powrl,
    (any_function)&remainder,
    (any_function)&remainderf,
    (any_function)&remainderl,
    (any_function)&remquo,
    (any_function)&remquof,
    (any_function)&remquol,
    (any_function)&rint,
    (any_function)&rintf,
    (any_function)&rintl,
    (any_function)&rootn,
    (any_function)&rootnf,
    (any_function)&rootnl,
    (any_function)&round,
    (any_function)&roundeven,
    (any_function)&roundevenf,
    (any_function)&roundevenl,
    (any_function)&roundf,
    (any_function)&roundl,
    (any_function)&rsqrt,
    (any_function)&rsqrtf,
    (any_function)&rsqrtl,
    (any_function)&scalbln,
    (any_function)&scalblnf,
    (any_function)&scalblnl,
    (any_function)&scalbn,
    (any_function)&scalbnf,
    (any_function)&scalbnl,
    (any_function)&sin,
    (any_function)&sinf,
    (any_function)&sinh,
    (any_function)&sinhf,
    (any_function)&sinhl,
    (any_function)&sinl,
    (any_function)&sinpi,
    (any_function)&sinpif,
    (any_function)&sinpil,
    (any_function)&sqrt,
    (any_function)&sqrtf,
    (any_function)&sqrtl,
    (any_function)&tan,
    (any_function)&tanf,
    (any_function)&tanh,
    (any_function)&tanhf,
    (any_function)&tanhl,
    (any_function)&tanl,
    (any_function)&tanpi,
    (any_function)&tanpif,
    (any_function)&tanpil,
    (any_function)&tgamma,
    (any_function)&tgammaf,
    (any_function)&tgammal,
    (any_function)&trunc,
    (any_function)&truncf,
    (any_function)&truncl,
    (any_function)&ufromfp,
    (any_function)&ufromfpf,
    (any_function)&ufromfpl,
    (any_function)&ufromfpx,
    (any_function)&ufromfpxf,
    (any_function)&ufromfpxl,
};
int main(void) {
  float_t ft = 0; double_t dt = 0;
  printf("%zu functions, 39 macros, float_t and double_t: all present (%g)\n", sizeof functions / sizeof functions[0], (double)(ft + dt));
  return 0;
}
