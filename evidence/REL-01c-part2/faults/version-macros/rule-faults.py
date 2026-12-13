# Planted faults for the version-macro rule (REL-01c): each fault is applied
# to inventory.ts, `vitest run` is run in packages/c23-compat, and the file
# is restored. Usage: python3 rule-faults.py results.json
import json, os, re, subprocess, sys
ROOT = '/home/user/website_ide/packages/c23-compat'
env = dict(os.environ, PATH='/opt/node-v26.14.0-linux-x64/bin:' + os.environ['PATH'])
FAULTS = [
    ("requiredGaps counts optional items", "      !isOptional(item) &&\n", ""),
    ("requiredGaps ignores the header", "      item.header === header &&\n", ""),
    ("requiredGaps counts the version macro itself", "      !isVersionMacro(item) &&\n", ""),
    ("isVersionMacro misses the trailing underscores", r"/^__STDC_VERSION_\w+_H__$/", r"/^__STDC_VERSION_\w+_H$/"),
    ("the five Annex F functions no longer marked optional",
     'note: "Optional: Annex F only, for implementations that define __STDC_IEC_60559_BFP__.",',
     'note: "Annex F only, for implementations that define __STDC_IEC_60559_BFP__.",'),
]
path = f'{ROOT}/inventory.ts'
original = open(path).read()
results = []
for name, old, new in FAULTS:
    count = original.count(old)
    assert count >= 1, name
    # The optional note may appear more than once (several Annex F items):
    # plant it in the first one only, which is totalorder.
    planted = original.replace(old, new, 1)
    open(path, 'w').write(planted)
    try:
        run = subprocess.run(['npx', 'vitest', 'run'], cwd=ROOT, env=env, capture_output=True, text=True)
        failed = sorted(set(re.findall(r'FAIL\s+test/units\.test\.ts > (.+?)(?:\n|$)', run.stdout + run.stderr)))
        summary = re.findall(r'Tests\s+(.+)', run.stdout)
        results.append({'fault': name, 'exit': run.returncode, 'tests': summary[-1].strip() if summary else '',
                        'failed': failed})
    finally:
        open(path, 'w').write(original)
    print(json.dumps(results[-1]), flush=True)
json.dump(results, open(sys.argv[1], 'w'), indent=1)
