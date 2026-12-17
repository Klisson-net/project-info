"""MIT-0. Run from a disposable website_ide checkout after pnpm install."""
import re
import subprocess
from pathlib import Path

panel = Path("apps/ide/src/CompilerMessages.tsx")
view = panel.with_name("run-view.ts")
faults = [
    (view, 'transcript === null ? ""', 'transcript === null ? "None"', "treat no build as a clean build"),
    (view, 'byLine.get(index)', 'byLine.get(index + 1)', "use the next row's position"),
    (panel, '!range || !current', '!range', "keep stale destinations active"),
    (panel, '!range || !current', '!current', "offer a jump for an unknown path"),
    (panel, 'severity === "fatal error"', 'severity === "warning"', "lose the fatal error style"),
    (panel, 'content={line}', 'content={"Go to source"}', "discard the original message"),
    (panel, 'current && hasTarget ? shortcut', 'hasTarget ? shortcut', "advertise a stale shortcut"),
]
for path, before, after, description in faults:
    original = path.read_text()
    assert original.count(before) == 1, before
    try:
        path.write_text(original.replace(before, after))
        result = subprocess.run(
            ["pnpm", "exec", "vitest", "run", "CompilerMessages.test.tsx"],
            capture_output=True, text=True,
        )
    finally:
        path.write_text(original)
    failed = re.search(r"FAIL\s+([^\n]+)", result.stdout + result.stderr)
    print(description, "=>", failed.group(1) if failed else result.stdout[-500:], flush=True)
    assert result.returncode == 1 and failed is not None
print(len(faults), "of", len(faults), "caught")
