"""WEB-07 fault injection: put one deliberate bug in the code at a time, run
the tests meant to catch it, record whether they failed, and restore the file.
Run from anywhere: python3 fault-runner.py [F1 F2 ...]"""
import json, os, subprocess, sys

root = "/home/user/website_ide"
env = dict(os.environ, PATH="/tmp/setup/node-v26.14.0-linux-x64/bin:" + os.environ["PATH"])
RT = "packages/browser-runtime/src/"
IDE = "apps/ide/src/"
faults = [
  ("F1", "the output capture ignores the limit", RT + "streams.ts",
   "const keep = Math.min(room, bytes.length);", "const keep = bytes.length;", ("unit-runtime",)),
  ("F2", "standard input is ignored (always end of file)", RT + "streams.ts",
   "const end = Math.min(this.#bytes.length, this.#position + size);", "const end = this.#position;", ("unit-runtime",)),
  ("F3", "standard error is captured as standard output", RT + "run.ts",
   'capture.fd("stderr")', 'capture.fd("stdout")', ("unit-runtime",)),
  ("F4", "the runner holds output back instead of posting each write", RT + "forward.ts",
   "const immediate = chunk !== null && this.#outputPosts < this.#policy.immediatePosts;", "const immediate = false;",
   ("unit-runtime", "e2e:output appears while the program runs")),
  ("F5", "a stopped run loses the output that arrived", RT + "client.ts",
   'return { kind: "stopped", during: "running", diagnostics, ...received };',
   'return { kind: "stopped", during: "running", diagnostics, output: [], counts: NO_OUTPUT };', ("unit-runtime",)),
  ("F6", "the IDE does not check the input's size", IDE + "Workspace.tsx",
   "if (input.length > DEFAULT_STREAM_LIMITS.stdin) {", "if (input.length > Number.MAX_SAFE_INTEGER) {",
   ("e2e:an input over its limit",)),
  ("F7", "the output view drops the newline that ends a block", IDE + "run-view.ts",
   "add(stream, text.slice(start, afterNewline), newlines);", "add(stream, text.slice(start, afterNewline - 1), newlines);",
   ("unit-ide", "e2e:kept up to its limit")),
  ("F8", "the parts of a gathered write are not joined", RT + "run.ts",
   "  gatherWrites(wasi);\n", "", ("unit-runtime",)),
  ("F9", "the runner does not send the last grouped output before reporting the end", RT + "runner-worker.ts",
   "    forwarder.flush();\n", "", ("e2e:kept up to its limit",)),
  ("F10", "the browser lays out every block of output (no content-visibility)", "apps/ide/src/app.css",
   "  content-visibility: auto;\n", "", ("e2e:floods its output",)),
]

def run(check):
    if check == "unit-runtime":
        cmd = "pnpm --filter @klisson/browser-runtime test 2>&1 | tail -60"
    elif check == "unit-ide":
        cmd = "pnpm --filter @klisson/ide test 2>&1 | tail -60"
    else:
        grep = check.split(":", 1)[1]
        cmd = ("pnpm --filter @klisson/ide build >/dev/null 2>&1 && cd apps/ide && "
               "while pgrep -f '[v]ite preview' >/dev/null; do sleep 1; done; "
               f"timeout 400 npx playwright test e2e/streams.e2e.ts --project=chromium --reporter=line -g '{grep}' 2>&1 | tail -60")
    out = subprocess.run(cmd, shell=True, cwd=root, env=env, capture_output=True, text=True).stdout
    caught = (" failed" in out) or ("✘" in out) or ("FAIL" in out)
    return caught, out

which = sys.argv[1:]
results = []
for fid, name, path, old, new, checks in faults:
    if which and fid not in which:
        continue
    full = f"{root}/{path}"
    orig = open(full).read()
    assert orig.count(old) == 1, fid
    open(full, "w").write(orig.replace(old, new, 1))
    try:
        log = []
        entry = {"fault": fid, "what": name, "file": path, "checks": {}}
        for check in checks:
            caught, out = run(check)
            entry["checks"][check] = "caught" if caught else "missed"
            log.append(f"===== {fid} {name} | {check}: {'CAUGHT' if caught else 'MISSED'}\n{out}")
        entry["caught"] = all(v == "caught" for v in entry["checks"].values())
        results.append(entry)
        open(f"/tmp/faults/{fid}.log", "w").write("\n".join(log))
        print(fid, name, entry["checks"], flush=True)
    finally:
        open(full, "w").write(orig)
# Leave the build matching the unchanged source.
subprocess.run("pnpm --filter @klisson/ide build >/dev/null 2>&1", shell=True, cwd=root, env=env)
json.dump(results, open("/tmp/faults/results-" + ("-".join(which) or "all") + ".json", "w"), indent=2)
