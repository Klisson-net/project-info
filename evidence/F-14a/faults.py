"""MIT-0. Run in a disposable website_ide checkout after pnpm install."""
import subprocess
from pathlib import Path
import re

# Lint an in-memory copy. No unregistered control ever goes into the build.
src = Path("apps/ide/src/App.tsx")
fault = '<button type="button" onClick={() => undefined}>Unregistered</button>'
r = subprocess.run(["pnpm","exec","eslint","--stdin","--stdin-filename",str(src)],
    input=src.read_text().replace("<Workspace />",fault+"<Workspace />"),text=True,capture_output=True)
print(r.stdout, flush=True)
assert r.returncode==1 and r.stdout.count("no-restricted-syntax")==2
path = Path("packages/core/src/commands.ts")
original = path.read_text()
faults = [
    ("if (!command.enabled) return false;", "", "allow disabled commands"),
    ("event.isComposing ||", "", "ignore composition"),
    ("event.repeat ||", "", "accept repeat"),
    ("event.altKey ||", "", "accept AltGr"),
    ("if (previous !== undefined)", "if (false)", "silently replace an existing binding"),
    ("overrides[id] : undefined", "undefined : undefined", "ignore overrides"),
]
for before,after,description in faults:
    assert original.count(before)==1, before
    try:
        path.write_text(original.replace(before,after))
        r = subprocess.run(["pnpm","exec","vitest","run","commands.test.ts"],capture_output=True,text=True)
    finally:
        path.write_text(original)
    failed = re.search(r"FAIL\s+([^\n]+)",r.stdout+r.stderr)
    print(description, "=>", failed.group(1) if failed else r.stdout[-500:], flush=True)
    assert r.returncode==1 and failed is not None
print(len(faults)+1, "of", len(faults)+1, "caught")
