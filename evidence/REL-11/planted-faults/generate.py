# Writes units/<id>/faults.json in c23_compat from the fault records kept with
# the REL-01b and REL-01c evidence (collected.json) and the REL-01a table of
# CONFORMANCE.md, recreated here against the current sources.
import json, os, collections, sys
ROOT = '/home/user/c23_compat'
collected = json.load(open('/tmp/rel11/faults/collected.json'))

# Records not carried over: duplicates, and two that are not faults.
DROP = {
    4: 'equivalent: the formatting engine already returns -1 for a failed write (CONFORMANCE.md)',
    57: 'first variant of #48, which broke the build of every source (errno undeclared); #48 is the recorded run',
}
RENAME = {
    141: 'iszero not defined',
    146: 'iseqsig not defined',
    147: 'rsqrtl not declared',
    148: 'FP_INT_UPWARD not defined',
    151: 'rsqrt type-generic macro not defined',
    142: 'no __STDC_VERSION_MATH_H__ macro',
    143: '__STDC_VERSION_MATH_H__ is 202311, without the L',
    144: '__STDC_VERSION_MATH_H__ is (202311L), in parentheses',
    145: '__STDC_VERSION_MATH_H__ is 202312L',
    149: 'no __STDC_VERSION_TGMATH_H__ macro',
    150: '__STDC_VERSION_TGMATH_H__ is 202311, without the L',
    24: 'llogb(±inf) not special-cased, so it returns ilogb\'s INT_MAX',
}
REL13 = 'REL-13 tracks it'
MISSED = {
    24: 'Cannot change any result on wasm32: ilogb(±inf) is INT_MAX, and long is as wide as int, so LONG_MAX is the same value. ' + REL13 + '.',
    67: 'May never change a result: the term decides the rounding only when the larger parts of the result add up exactly, and none of 20 million cases built near ties changed. ' + REL13 + '.',
    78: 'Changes a float result only when the double value falls exactly halfway between two floats, about once in 2^29 arguments. ' + REL13 + '.',
    79: 'Off by 2^-113, far below the precision of a float or double result; the long double arc functions stay within their 2-ulp bound. ' + REL13 + '.',
    27: 'The dropped term is below 2^-90 of the result, so it can change a double result only within 2^-37 ulp of halfway. ' + REL13 + '.',
    29: 'The dropped part is below 2^-66 of the result, so it can change a double result only within 2^-13 ulp of halfway. ' + REL13 + '.',
    105: 'Cannot change any result: the double and float results it gets wrong are the exact and halfway ones, which fail Ziv\'s test and fall back to the long double computation, whose exact path is complete. ' + REL13 + '.',
    85: 'The logarithm is then about 2^-142 accurate instead of 2^-153, which can change a long double result only within about 2^-15 ulp of halfway: pnpm accuracy counts one pownl result not correctly rounded, within the 0.501-ulp bound. ' + REL13 + '.',
    87: 'Changes t by about 2^-2p |t| at most, which moved no tested result across a rounding boundary (1 320 rootnl cases next to powers of 2 were tried). ' + REL13 + '.',
}

faults = collections.defaultdict(list)

def add(unit, name, file, old, new, missed=None):
    text = open(os.path.join(ROOT, 'units', unit, file), encoding='utf-8').read()
    n = text.count(old)
    if n != 1:
        sys.exit(f'{unit}/{file}: "{name}": old text occurs {n} times')
    if any(f['fault'] == name for f in faults[unit]):
        sys.exit(f'{unit}: "{name}" twice')
    entry = {'fault': name, 'file': file, 'replace': old, 'with': new}
    if missed: entry['missed'] = missed
    faults[unit].append(entry)

# REL-01a, CONFORMANCE.md's first table (2026-12-07), recreated.
stdbit_generic_old = 'unsigned _BitInt(32): __name##_ui,                                       \\\n      unsigned _BitInt(64): __name##_ull)(__value)'
add('stdbit', 'stdc_bit_ceil(0) returns 0', 'src/stdbit.c', 'if (value <= 1) return 1;', 'if (value == 1) return 1;')
add('stdbit', 'the stdc_* type-generic forms drop unsigned _BitInt(64)', 'include/stdbit.h', stdbit_generic_old, 'unsigned _BitInt(32): __name##_ui)(__value)')
add('stdbit', '<stdbit.h> includes all of <stdint.h>', 'include/stdbit.h', '#define __STDC_VERSION_STDBIT_H__ 202311L\n', '#include <stdint.h>\n#define __STDC_VERSION_STDBIT_H__ 202311L\n')
add('memset_explicit', 'memset_explicit declared __attribute__((pure)), so a call can vanish', 'extends/string.h', 'void *memset_explicit(void *, int, size_t);', '__attribute__((pure)) void *memset_explicit(void *, int, size_t);')
add('time-posix-names', 'timegm takes a const struct tm *', 'extends/time.h', 'time_t timegm(struct tm *);', 'time_t timegm(const struct tm *);')
add('call_once', 'extra macro ONCE_FLAG_DONE in <stdlib.h>', 'extends/stdlib.h', '#define ONCE_FLAG_INIT 0\n#endif\n', '#define ONCE_FLAG_INIT 0\n#endif\n#define ONCE_FLAG_DONE 1\n')
add('stdint-widths', 'INT_FAST16_WIDTH is 32', 'extends/stdint.h', '#define INT_FAST16_WIDTH 16', '#define INT_FAST16_WIDTH 32')
add('memalignment', 'memalignment off by one in the mask (1 - address for -address): wrong at odd addresses', 'src/memalignment.c', 'address & -address', 'address & (1 - address)')
add('free_sized', 'free_sized does not free', 'src/free_sized.c', 'void free_sized(void *ptr, size_t size) {\n  (void)size;\n  free(ptr);\n}', 'void free_sized(void *ptr, size_t size) {\n  (void)size;\n  (void)ptr;\n}')
add('timespec_getres', 'timespec_getres accepts any non-zero base', 'src/timespec_getres.c', 'if (base != TIME_UTC) return 0;', 'if (base == 0) return 0;')
add('strfrom', 'strfromd accepts a field width', 'src/strfrom.c', '  *precision = -1;\n  if (*format == \'.\') {', '  *precision = -1;\n  while (*format >= \'0\' && *format <= \'9\') format++;\n  if (*format == \'.\') {')
add('strfrom', 'strfromf ignores the precision', 'src/strfrom.c', '  return strfromd(s, n, format, (double)fp);', '  int precision;\n  char conversion = parse_format(format, &precision);\n  if (conversion == 0) return invalid(s, n);\n  const char pattern[] = {\'%\', conversion, \'\\0\'};\n  return snprintf(s, n, pattern, (double)fp);')
add('call_once', 'call_once runs the function on every call', 'src/call_once.c', '  if (*flag != ONCE_FLAG_INIT) return;\n', '')
add('string-posix-names', 'memccpy declared with a char for its int argument c', 'extends/string.h', 'void *memccpy(void *restrict, const void *restrict, int, size_t);', 'void *memccpy(void *restrict, const void *restrict, char, size_t);')
add('string-posix-names', 'memccpy declared without restrict', 'extends/string.h', 'void *memccpy(void *restrict, const void *restrict, int, size_t);', 'void *memccpy(void *, const void *, int, size_t);',
    'C ignores qualifiers such as restrict on parameters when it compares function types (C23 6.7.6.3), so no check and no program can see it: the declarations are reviewed by hand (CONFORMANCE.md, "What the checks cannot prove").')

# REL-01b and REL-01c, from the records.
for i, o in enumerate(collected):
    if o['duplicate'] or i in DROP:
        continue
    _, owner, file = o['file'].split('/', 2)
    if o['status'] != 'ok':
        continue  # the three stale ones are rewritten below
    add(owner, RENAME.get(i, o['name']), file, o['old'], o['new'], MISSED.get(i))

# The three records whose text has changed since, rewritten for the current code.
add('math-exp-log-pow', 'log2 adds n/4095 instead of n/4096', 'src/kernel.h', '*y0 = (T)k + n / 4096;', '*y0 = (T)k + n / 4095;')
reduction = '  PAIR a = P(sum)(A.hi, -n / 4096), d = P(sum)(a.hi, B.hi);\n  PAIR r = P(sum)(d.hi, d.lo + ((a.lo + A.lo) + B.lo));'
add('math-exp-log-pow', 'the low parts of t dropped from the reduced argument r', 'src/power.h', '  PAIR r = P(sum)(d.hi, d.lo + ((a.lo + A.lo) + B.lo));', '  PAIR r = P(sum)(d.hi, d.lo + a.lo);')
add('math-exp-log-pow', 'A.hi - n/4096 rounded to the type instead of kept as an exact pair (the code before its fix)', 'src/power.h', reduction,
    '  PAIR d = P(sum)(A.hi - n / 4096, B.hi);\n  PAIR r = P(sum)(d.hi, d.lo + (A.lo + B.lo));')
add('math-exp-log-pow', 'the integer part of t not kept apart: A = y y0 added to B before the reduction (the method before the split)', 'src/power.h', reduction,
    '  PAIR whole = P(add)(A, B);\n  PAIR r = P(sum)(whole.hi - n / 4096, whole.lo);',
    'Changes t by about 2^-2p |t| at most, like rootn\'s y0/n through 1/n, which moved no tested result across a rounding boundary. ' + REL13 + '.')

units = sorted(os.listdir(os.path.join(ROOT, 'units')))
units = [u for u in units if os.path.isdir(os.path.join(ROOT, 'units', u))]
missing = [u for u in units if u not in faults]
if missing: sys.exit(f'units without faults: {missing}')
total = 0
for unit in units:
    caught_expected = [f for f in faults[unit] if 'missed' not in f]
    if not caught_expected: sys.exit(f'{unit}: every fault is missed')
    path = os.path.join(ROOT, 'units', unit, 'faults.json')
    with open(path, 'w', encoding='utf-8') as out:
        json.dump({'faults': faults[unit]}, out, indent=2, ensure_ascii=False)
        out.write('\n')
    total += len(faults[unit])
    print(f'{unit:20} {len(faults[unit]):3} faults, {sum("missed" in f for f in faults[unit])} missed')
print('total', total, 'missed', sum('missed' in f for u in faults for f in faults[u]))
