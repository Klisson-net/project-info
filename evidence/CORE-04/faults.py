"""MIT-0. Run in a disposable checkout of website_ide after pnpm install."""
from pathlib import Path
import subprocess
import re

core = Path("packages/core/src/diagnostics.ts")
adapter = Path("packages/browser-runtime/src/diagnostics.ts")
faults = [
    (core, "point < 0x10000 ? 1 : 2", "1", "count astral characters as one UTF-16 unit"),
    (core, "point < 0x800 ? 2", "point < 0x800 ? 1", "undercount accented letters"),
    (core, "column === byteColumn", "column >= byteColumn", "round a split byte up"),
    (core, "end.offset < start.offset", "false", "accept reversed ranges"),
    (core, "files.has(path) ? null", "false ? null", "choose the last duplicate"),
    (adapter, 'location.path.replace(/^\\.\\//, "")', "location.path", "lose quoted header locations"),
    (adapter, "if (/^\\s*(?:\\d+\\s*)?\\|/.test(line)) continue;", "", "treat source excerpts as messages"),
    (adapter, "byteColumn: Number(column)", "byteColumn: Number(column) + 1", "shift all Clang columns"),
]
for path, before, after, description in faults:
    original = path.read_text()
    assert original.count(before) == 1, before
    try:
        path.write_text(original.replace(before, after))
        result = subprocess.run(["pnpm", "exec", "vitest", "run", str(path).replace("/src/", "/test/").replace(".ts", ".test.ts")], capture_output=True, text=True)
    finally:
        path.write_text(original)
    failed = re.search(r"FAIL\s+([^\n]+)", result.stdout + result.stderr)
    print(description, "=>", failed.group(1) if failed else result.stdout[-500:], flush=True)
    assert result.returncode == 1 and failed is not None
print(len(faults), "of", len(faults), "caught")
