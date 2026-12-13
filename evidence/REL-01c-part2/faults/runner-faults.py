# Fault injection for REL-01c part 2: plants each fault, runs the unit's
# test.c (B), crosscheck.c against native glibc (C), its fail-*.c (G), asm-*.c (H) and `pnpm accuracy` (K),
# its same-*.c with and without the overlay (J), then restores the file.
# Usage: python3 faults.py faults.json results.json
import json, os, re, subprocess, sys
ROOT = '/home/user/website_ide/packages/c23-compat'
env = dict(os.environ, PATH='/opt/node-v26.14.0-linux-x64/bin:' + os.environ['PATH'], TZ='UTC')
NATIVE = '/tmp/scratch/native'
os.makedirs(NATIVE, exist_ok=True)

def native_output(unit):
    path = f'{NATIVE}/{unit}.txt'
    if not os.path.exists(path):
        subprocess.run(['clang', '-std=c23', '-pedantic-errors', '-Wall', '-Wextra', '-Werror', '-O2',
                        f'{ROOT}/units/{unit}/crosscheck.c', '-o', f'{NATIVE}/{unit}', '-lm'], check=True)
        run = subprocess.run([f'{NATIVE}/{unit}'], capture_output=True, text=True, env=env, check=True)
        open(path, 'w').write(run.stdout)
    return open(path).read()

def run_wasm(file, overlay=True):
    return subprocess.run(['node', '/tmp/scratch/run.ts', file] + (['--overlay'] if overlay else []) +
                          ['--std=c23', '-Wall', '-Wextra', '-Werror'], cwd=ROOT, env=env,
                          capture_output=True, text=True, stdin=subprocess.DEVNULL)

def differing(a, b):
    a, b = a.splitlines(), b.splitlines()
    return sum(1 for x, y in zip(a, b) if x != y) + abs(len(a) - len(b))

faults = json.load(open(sys.argv[1]))
results = []
for fault in faults:
    unit = fault['unit']
    path = f"{ROOT}/{fault['file']}"
    original = open(path).read()
    assert original.count(fault['old']) == 1, fault['name']
    cross = os.path.exists(f'{ROOT}/units/{unit}/crosscheck.c')
    native = native_output(unit) if cross else None
    open(path, 'w').write(original.replace(fault['old'], fault['new']))
    result = {'fault': fault['name']}
    try:
        hello = run_wasm('/tmp/scratch/hello.c')
        if 'buildArchive' in hello.stderr or 'buildOverlay' in hello.stderr:
            result['overlay'] = 'does not build: ' + ' '.join(hello.stderr.split())[:240]
            results.append(result)
            print(json.dumps(result), flush=True)
            continue
        test = run_wasm(f'units/{unit}/test.c')
        if test.returncode == 2:
            result['B'] = 'build error: ' + ' '.join(test.stderr.split())[:240]
        else:
            expected = open(f'{ROOT}/units/{unit}/test.expected.txt').read()
            fails = [l for l in test.stdout.splitlines() if l.startswith('FAIL')]
            result['B'] = f'{differing(expected, test.stdout)} lines differ, {len(fails)} FAIL lines'
            result['B_first'] = (fails[0] if fails else '')[:240]
        if cross:
            check = run_wasm(f'units/{unit}/crosscheck.c')
            result['C'] = 'build error' if check.returncode == 2 else \
                f'{differing(native, check.stdout)} of {len(native.splitlines())} lines differ'
        else:
            result['C'] = 'no crosscheck'
        fails_g = sorted(f for f in os.listdir(f'{ROOT}/units/{unit}') if f.startswith('fail-'))
        if fails_g:
            # As check.ts does: each fail-*.c must not compile, and its
            # compiler output must contain the text of its expect-error line.
            missed = []
            for f in fails_g:
                expect = re.search(r'^// expect-error: (.+)$', open(f'{ROOT}/units/{unit}/{f}').read(), re.M).group(1)
                build = run_wasm(f'units/{unit}/{f}')
                if build.returncode != 2:
                    missed.append(f'{f} compiles')
                elif expect not in build.stderr:
                    missed.append(f'{f} fails with another message: ' + ' '.join(build.stderr.split())[:160])
            result['G'] = f'{len(missed)} of {len(fails_g)} fail-*.c compile or fail with another message' + \
                (f': {missed}' if missed else '')
        if any(f.startswith('asm-') for f in os.listdir(f'{ROOT}/units/{unit}')):
            asm = subprocess.run(['node', '/tmp/rel01c4/faults/asm.ts', unit], cwd=ROOT, env=env,
                                 capture_output=True, text=True)
            result['H'] = ' '.join(asm.stdout.split())[:200]
        same = sorted(f for f in os.listdir(f'{ROOT}/units/{unit}') if f.startswith('same-'))
        if same:
            changed = []
            for f in same:
                a, b = run_wasm(f'units/{unit}/{f}', False), run_wasm(f'units/{unit}/{f}')
                if a.returncode != 0 or b.returncode != 0:
                    changed.append(f'{f} (does not build or run)')
                elif a.stdout != b.stdout:
                    changed.append(f'{f} ({differing(a.stdout, b.stdout)} lines differ)')
            result['J'] = f'{len(changed)} of {len(same)} same-*.c print differently' + (f': {changed}' if changed else '')
        if os.path.exists(f'{ROOT}/units/{unit}/accuracy.c'):
            accuracy = subprocess.run(['node', 'scripts/accuracy.ts', unit], cwd=ROOT, env=env,
                                      capture_output=True, text=True)
            result['K'] = 'passes' if accuracy.returncode == 0 else \
                [' '.join(l.split())[:240] for l in accuracy.stderr.splitlines() if l.startswith('FAIL')][:3]
    finally:
        open(path, 'w').write(original)
    results.append(result)
    print(json.dumps(result), flush=True)
json.dump(results, open(sys.argv[2], 'w'), indent=1)
