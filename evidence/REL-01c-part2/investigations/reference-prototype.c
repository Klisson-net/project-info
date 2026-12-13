/* Prototype of the MPFR reference: reads "name arg... = result" lines and
 * prints the error of each result in ulps of its type. */
#include <ctype.h>
#include <math.h>
#include <mpfr.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { int prec; mpfr_exp_t emin, emax; const char *name; } format;
/* MPFR exponents: x = m * 2^e with 0.5 <= |m| < 1. emin is for the smallest subnormal. */
static const format BINARY32 = {24, -148, 128, "float"};
static const format BINARY64 = {53, -1073, 1024, "double"};
static const format BINARY128 = {113, -16493, 16384, "long double"};

enum kind { R1, R2, RN /* (R, long long) */, R3 };
typedef int (*f1)(mpfr_ptr, mpfr_srcptr, mpfr_rnd_t);
typedef int (*f2)(mpfr_ptr, mpfr_srcptr, mpfr_srcptr, mpfr_rnd_t);
typedef int (*fn)(mpfr_ptr, mpfr_srcptr, long, mpfr_rnd_t);
typedef int (*f3)(mpfr_ptr, mpfr_srcptr, mpfr_srcptr, mpfr_srcptr, mpfr_rnd_t);

static int my_pown(mpfr_ptr r, mpfr_srcptr x, long n, mpfr_rnd_t rnd) { return mpfr_pow_si(r, x, n, rnd); }
static int my_rootn(mpfr_ptr r, mpfr_srcptr x, long n, mpfr_rnd_t rnd) { return mpfr_rootn_si(r, x, n, rnd); }
static int my_compoundn(mpfr_ptr r, mpfr_srcptr x, long n, mpfr_rnd_t rnd) { return mpfr_compound_si(r, x, n, rnd); }
static int my_add(mpfr_ptr r, mpfr_srcptr x, mpfr_srcptr y, mpfr_rnd_t rnd) { return mpfr_add(r, x, y, rnd); }
static int my_sub(mpfr_ptr r, mpfr_srcptr x, mpfr_srcptr y, mpfr_rnd_t rnd) { return mpfr_sub(r, x, y, rnd); }
static int my_mul(mpfr_ptr r, mpfr_srcptr x, mpfr_srcptr y, mpfr_rnd_t rnd) { return mpfr_mul(r, x, y, rnd); }
static int my_div(mpfr_ptr r, mpfr_srcptr x, mpfr_srcptr y, mpfr_rnd_t rnd) { return mpfr_div(r, x, y, rnd); }

typedef struct { const char *base; enum kind kind; void *f; } entry;
static const entry TABLE[] = {
  {"exp", R1, mpfr_exp}, {"expm1", R1, mpfr_expm1}, {"exp2", R1, mpfr_exp2}, {"exp10", R1, mpfr_exp10},
  {"log", R1, mpfr_log}, {"log1p", R1, mpfr_log1p}, {"log2", R1, mpfr_log2}, {"log10", R1, mpfr_log10},
  {"sin", R1, mpfr_sin}, {"cos", R1, mpfr_cos}, {"tan", R1, mpfr_tan},
  {"asin", R1, mpfr_asin}, {"acos", R1, mpfr_acos}, {"atan", R1, mpfr_atan},
  {"sinh", R1, mpfr_sinh}, {"cosh", R1, mpfr_cosh}, {"tanh", R1, mpfr_tanh},
  {"asinh", R1, mpfr_asinh}, {"acosh", R1, mpfr_acosh}, {"atanh", R1, mpfr_atanh},
  {"cbrt", R1, mpfr_cbrt}, {"sqrt", R1, mpfr_sqrt}, {"erf", R1, mpfr_erf}, {"erfc", R1, mpfr_erfc},
  {"tgamma", R1, mpfr_gamma},
  {"atan2", R2, mpfr_atan2}, {"pow", R2, mpfr_pow}, {"hypot", R2, mpfr_hypot},
  {"fma", R3, mpfr_fma},
};

static int parse(mpfr_ptr x, const char *s) {
  if (!strcmp(s, "inf")) { mpfr_set_inf(x, 1); return 0; }
  if (!strcmp(s, "-inf")) { mpfr_set_inf(x, -1); return 0; }
  if (!strcmp(s, "nan") || !strcmp(s, "-nan")) { mpfr_set_nan(x); return 0; }
  char *end;
  mpfr_strtofr(x, s, &end, 0, MPFR_RNDN);
  return *end != 0 ? -1 : 0;
}

/* Error of y against the exact value e, in ulps of format t at e. */
static double ulp_error(mpfr_srcptr y, mpfr_srcptr e, const format *t) {
  mpfr_t d;
  mpfr_init2(d, 400);
  mpfr_sub(d, y, e, MPFR_RNDN);
  mpfr_abs(d, d, MPFR_RNDN);
  mpfr_exp_t ee = mpfr_zero_p(e) ? t->emin + t->prec - 1 : mpfr_get_exp(e);
  mpfr_exp_t emin_normal = t->emin + t->prec - 1;
  if (ee < emin_normal) ee = emin_normal;
  mpfr_mul_2si(d, d, -(ee - t->prec), MPFR_RNDN);
  double r = mpfr_get_d(d, MPFR_RNDU);
  mpfr_clear(d);
  return r;
}

int main(void) {
  char line[4096];
  mpfr_t a[3], y, e, r;
  for (int i = 0; i < 3; i++) mpfr_init2(a[i], 128);
  mpfr_init2(y, 128);
  mpfr_init2(e, 300);
  while (fgets(line, sizeof line, stdin)) {
    char *tok[8]; int n = 0;
    for (char *p = strtok(line, " \n"); p && n < 8; p = strtok(NULL, " \n")) tok[n++] = p;
    if (n < 3) continue;
    char name[64]; strncpy(name, tok[0], 63); name[63] = 0;
    size_t len = strlen(name);
    const format *t = &BINARY64;
    char base[64]; strcpy(base, name);
    /* suffix */
    const entry *found = NULL;
    for (size_t i = 0; i < sizeof TABLE / sizeof *TABLE; i++) if (!strcmp(TABLE[i].base, base)) found = &TABLE[i];
    if (!found && len > 1 && (name[len-1] == 'f' || name[len-1] == 'l')) {
      base[len-1] = 0;
      t = name[len-1] == 'f' ? &BINARY32 : &BINARY128;
      for (size_t i = 0; i < sizeof TABLE / sizeof *TABLE; i++) if (!strcmp(TABLE[i].base, base)) found = &TABLE[i];
    }
    if (!found) { printf("unknown %s\n", name); continue; }
    int nargs = found->kind == R1 ? 1 : found->kind == R3 ? 3 : 2;
    if (n != nargs + 3 || strcmp(tok[nargs + 1], "=")) { printf("bad line\n"); continue; }
    for (int i = 0; i < nargs; i++) {
      if (found->kind == RN && i == 1) continue;
      if (parse(a[i], tok[1 + i])) { printf("bad number %s\n", tok[1 + i]); goto next; }
    }
    parse(y, tok[nargs + 2]);
    switch (found->kind) {
      case R1: ((f1)found->f)(e, a[0], MPFR_RNDN); break;
      case R2: ((f2)found->f)(e, a[0], a[1], MPFR_RNDN); break;
      case R3: ((f3)found->f)(e, a[0], a[1], a[2], MPFR_RNDN); break;
      case RN: ((fn)found->f)(e, a[0], atol(tok[2]), MPFR_RNDN); break;
    }
    if (mpfr_nan_p(e) || mpfr_inf_p(e) || mpfr_nan_p(y) || mpfr_inf_p(y)) {
      int same = (mpfr_nan_p(e) && mpfr_nan_p(y)) || (mpfr_inf_p(e) && mpfr_inf_p(y) && mpfr_sgn(e) == mpfr_sgn(y));
      printf("%s %s %s\n", name, same ? "special-ok" : "SPECIAL-MISMATCH", tok[nargs + 2]);
      goto next;
    }
    printf("%s %.4g %s\n", name, ulp_error(y, e, t), tok[1]);
  next:;
  }
  return 0;
}
