# Plants mistakes in scripts/plant.ts, one at a time, and checks that
# test/faults.test.ts fails for each; restores the file after each.
import subprocess, shutil, sys
ROOT = '/home/user/c23_compat'
P = f'{ROOT}/scripts/plant.ts'
orig = open(P).read()
mutations = [
    ('replacement text read as a pattern ($& expands)', 'text.replace(fault.replace, () => fault.with)', 'text.replace(fault.replace, fault.with)'),
    ('text found 0 times accepted', 'if (count !== 1) {', 'if (count > 1) {'),
    ('any file accepted', 'const FILE = /^(src\\/[a-z0-9_]+\\.[ch]|include\\/[a-z0-9_]+\\.h|extends\\/[a-z0-9_]+\\.h)$/;', 'const FILE = /^.+$/;'),
    ('a fault in include/ planted in extends/', 'if (folder === "include") return { ...unit, headers: swap(unit.headers) };', 'if (folder === "include") return { ...unit, extends: swap(unit.headers) };'),
    ('duplicate names accepted', 'if (names.has(fault)) throw', 'if (names.has(fault) && false) throw'),
    ('an empty missed note accepted', 'if (missed !== undefined && (typeof missed !== "string" || missed.trim() === ""))', 'if (missed !== undefined && typeof missed !== "string")'),
]
results = []
try:
    for name, old, new in mutations:
        assert orig.count(old) == 1, name
        open(P, 'w').write(orig.replace(old, new))
        r = subprocess.run(['bash', '-c', f'source /tmp/env26.sh && cd {ROOT} && npx vitest run test/faults.test.ts'], capture_output=True, text=True)
        failed = [l.strip() for l in r.stdout.splitlines() if l.strip().startswith('×') or 'FAIL' in l]
        results.append((name, r.returncode, failed[:3]))
        print(f'{"caught" if r.returncode != 0 else "MISSED"}: {name} (exit {r.returncode})')
        for l in failed[:3]: print('   ', l[:150])
finally:
    open(P, 'w').write(orig)
print('restored', open(P).read() == orig)
