#!/usr/bin/env python3
"""WEB-09 deliberate faults: plant each fault in the source, run the unit tests
that should catch it, record whether they fail, and restore the file.
Run from the website_ide root: python3 -I run-faults.py faults.json results.json"""
import json, subprocess, sys, pathlib, os

faults = json.load(open(sys.argv[1]))
results = []
env = dict(os.environ)
for fault in faults:
    path = pathlib.Path(fault["file"])
    original = path.read_text()
    if original.count(fault["find"]) != 1:
        results.append({"id": fault["id"], "error": "pattern not found exactly once"})
        print(fault["id"], "PATTERN NOT FOUND", flush=True)
        continue
    try:
        path.write_text(original.replace(fault["find"], fault["replace"]))
        proc = subprocess.run(
            ["pnpm", "exec", "vitest", "run", *fault["tests"]],
            cwd=fault.get("cwd", "packages/browser-runtime"),
            capture_output=True, text=True, timeout=900, env=env,
        )
        out = proc.stdout + proc.stderr
        failed = [line.strip() for line in out.splitlines() if line.strip().startswith("×")]
        caught = proc.returncode != 0
        results.append({"id": fault["id"], "what": fault["what"], "caught": caught,
                        "exit": proc.returncode, "failing_tests": failed[:8]})
        print(fault["id"], "CAUGHT" if caught else "MISSED", len(failed), flush=True)
    finally:
        path.write_text(original)
json.dump(results, open(sys.argv[2], "w"), indent=2, ensure_ascii=False)
print(sum(r.get("caught", False) for r in results), "of", len(results), "caught")
