# Fault injection for REL-01c part 2: plants each fault, runs the unit's
# test.c (B), crosscheck.c against native glibc (C) and `pnpm accuracy` (K),
# then restores the file. Usage: python3 faults.py faults.json results.json [baseline accuracy log]
# With a baseline, a K run within its bounds still reports functions with fewer correctly rounded results.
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

def run_wasm(file):
    return subprocess.run(['node', '/tmp/scratch/run.ts', file, '--overlay', '--std=c23'], cwd=ROOT, env=env,
                          capture_output=True, text=True, stdin=subprocess.DEVNULL)

def differing(a, b):
    a, b = a.splitlines(), b.splitlines()
    return sum(1 for x, y in zip(a, b) if x != y) + abs(len(a) - len(b))

faults = json.load(open(sys.argv[1]))
BASELINE = {}
for line in open(sys.argv[3]).read().splitlines() if len(sys.argv) > 3 else []:
    m = re.match(r'ok (\S+): (\d+) cases, .* (\d+) correctly rounded', line)
    if m: BASELINE[m.group(1)] = int(m.group(3))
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
        if os.path.exists(f'{ROOT}/units/{unit}/accuracy.c'):
            accuracy = subprocess.run(['node', 'scripts/accuracy.ts', unit], cwd=ROOT, env=env,
                                      capture_output=True, text=True)
            if accuracy.returncode != 0:
                result['K'] = [' '.join(l.split())[:240] for l in accuracy.stderr.splitlines() if l.startswith('FAIL')][:3]
            else:
                # passes its bounds: report the functions with fewer correctly rounded results
                fewer = []
                for line in accuracy.stderr.splitlines():
                    m = re.match(r'ok (\S+): (\d+) cases, .* (\d+) correctly rounded', line)
                    if m and m.group(1) in BASELINE and int(m.group(3)) < BASELINE[m.group(1)]:
                        fewer.append(f'{m.group(1)} {int(m.group(2)) - int(m.group(3))} not correctly rounded')
                result['K'] = 'passes' if not fewer else 'passes its bounds, but ' + ', '.join(fewer)
    finally:
        open(path, 'w').write(original)
    results.append(result)
    print(json.dumps(result), flush=True)
json.dump(results, open(sys.argv[2], 'w'), indent=1)
