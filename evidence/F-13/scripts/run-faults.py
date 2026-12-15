"""Plant each fault, run the storage unit tests, restore the file. Usage: run-faults.py <repo> <faults.json>"""
import json, subprocess, sys, pathlib
repo = pathlib.Path(sys.argv[1]); faults = json.load(open(sys.argv[2]))
results = []
for fault in faults:
    path = repo / fault["file"]; original = path.read_text()
    count = original.count(fault["old"])
    if count != 1 and not fault.get("first"):
        results.append({"id": fault["id"], "result": f"NOT PLANTED ({count} matches)"}); continue
    try:
        path.write_text(original.replace(fault["old"], fault["new"], 1))
        run = subprocess.run(["pnpm", "exec", "vitest", "run", "--project", "@klisson/storage"],
                             cwd=repo, capture_output=True, text=True, timeout=300)
        failed = [l.strip() for l in run.stdout.splitlines() if l.strip().startswith(("×", "FAIL"))]
        results.append({"id": fault["id"], "file": fault["file"],
                        "result": "CAUGHT" if run.returncode != 0 else "MISSED",
                        "failing": failed[:6]})
    finally:
        path.write_text(original)
    print(fault["id"], results[-1]["result"], flush=True)
json.dump(results, open(sys.argv[2].replace("faults.json", "results.json"), "w"), indent=2, ensure_ascii=False)
caught = sum(r["result"] == "CAUGHT" for r in results)
print(f"{caught} of {len(results)} planted faults caught")
