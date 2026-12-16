# Collects the planted faults recorded in project files and checks each one
# against the current sources of c23_compat (old text must occur exactly once).
import json, glob, os, collections
ROOT = '/home/user/c23_compat'
PF = '/mnt/project-files'
sources = []
d = json.load(open(f'{PF}/rel-01b-2026-12-09/fault-injection.json'))
sources += [('rel-01b', f) for f in d['planted']]
sources += [('rel-01c-part1', f) for f in json.load(open(f'{PF}/rel-01c-part1-2026-12-09/fault-injection-faults.json'))]
for p in sorted(glob.glob(f'{PF}/rel-01c-part2-2026-12-09/faults/*/faults*.json')):
    tag = 'rel-01c-part2/' + os.path.relpath(p, f'{PF}/rel-01c-part2-2026-12-09/faults')
    sources += [(tag, f) for f in json.load(open(p))]
out = []
stats = collections.Counter()
seen = set()
for tag, f in sources:
    key = (f['file'], f['old'], f['new'])
    dup = key in seen
    seen.add(key)
    path = os.path.join(ROOT, f['file'])
    if not os.path.exists(path):
        status = 'no file'
    else:
        n = open(path, encoding='utf-8').read().count(f['old'])
        status = 'ok' if n == 1 else f'old occurs {n} times'
    stats[status if not dup else 'duplicate'] += 1
    out.append({'source': tag, 'status': status, 'duplicate': dup, **f})
json.dump(out, open('/tmp/rel11/faults/collected.json', 'w'), indent=1, ensure_ascii=False)
print(stats)
for o in out:
    if o['status'] != 'ok' or o['duplicate']:
        print(o['source'], '|', o['unit'], '|', o['file'], '|', o['status'], '| dup' if o['duplicate'] else '', '|', o['name'][:90])
