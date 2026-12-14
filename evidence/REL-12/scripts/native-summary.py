"""Scratch (REL-12 evidence): summarize native-cross-check.log as a table."""
import re, sys, pathlib
log = pathlib.Path(sys.argv[1]).read_text().splitlines()
outdir = pathlib.Path(sys.argv[2])
res = {}
for line in log:
    m = re.match(r'^(PASS|DIFF|BUILD-FAIL) (gcc-14|clang-21) (\S+)', line)
    if m:
        res.setdefault(m.group(3), {})[m.group(2)] = m.group(1)
def first_error(cc, lab):
    p = outdir / f'{cc}-{lab}.log'
    if not p.exists(): return ''
    for l in p.read_text().splitlines():
        if 'error:' in l:
            return re.sub(r'^.*?error: ', '', l)
    return ''
rows = []
for lab, r in res.items():
    g, c = r.get('gcc-14', '?'), r.get('clang-21', '?')
    if g == c == 'PASS': continue
    why = []
    for cc, v in (('gcc-14', g), ('clang-21', c)):
        if v == 'BUILD-FAIL': why.append(f'{cc}: {first_error(cc, lab)}')
        elif v == 'DIFF': why.append(f'{cc}: different output')
    rows.append((lab, g, c, ' | '.join(dict.fromkeys(why))))
both = sum(1 for r in res.values() if r.get('gcc-14') == r.get('clang-21') == 'PASS')
print(f'Labs built natively: {len(res)}. Exact expected output with both compilers: {both}.')
print(f'GCC 14.2: {sum(1 for r in res.values() if r.get("gcc-14") == "PASS")} pass. Clang 21.1.8: {sum(1 for r in res.values() if r.get("clang-21") == "PASS")} pass. Both on glibc 2.39, x86-64.')
print()
print(f'{"lab":24} {"gcc-14":11} {"clang-21":11} first error')
for lab, g, c, why in rows:
    print(f'{lab:24} {g:11} {c:11} {why[:150]}')
