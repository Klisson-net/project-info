#!/usr/bin/env python3
"""WEB-08 fault injection: break one thing at a time, run the tests that
should notice, record whether they did, and restore the file.

Usage: inject.py unit|e2e  (from the website_ide root)
"""
import json, os, re, shutil, subprocess, sys, time

ROOT = "/home/user/website_ide"
RT = "packages/browser-runtime"
ENV = dict(os.environ, PATH="/opt/node-26.14.0/bin:" + os.environ["PATH"])

UNIT = [
    ("F1", "The run time clock never starts", f"{RT}/src/client.ts",
     "      startClock(request.limits.runTime);\n", "      // fault: no run clock\n",
     [f"{RT}/test/client.test.ts"]),
    ("F2", "The build clock starts with the download, not at compiling", f"{RT}/src/client.ts",
     '              onStage({ stage: "toolchain", progress: message.progress });',
     '              startClock(buildTime);\n              onStage({ stage: "toolchain", progress: message.progress });',
     [f"{RT}/test/client.test.ts"]),
    ("F3", "The build clock starts when the compiler starts, not at compiling", f"{RT}/src/client.ts",
     '              if (message.stage === "compiling") startClock(buildTime);',
     '              startClock(buildTime);',
     [f"{RT}/test/client.test.ts"]),
    ("F4", "A finished phase leaves its timer running", f"{RT}/src/client.ts",
     "      clearTimeout(clock);\n", "      // fault: timer left running\n",
     [f"{RT}/test/client.test.ts"]),
    ("F5", "A time limit settles the run without terminating the worker", f"{RT}/src/client.ts",
     "    const end = (result: Stopped | TimedOut): void => {\n      stop();",
     "    const end = (result: Stopped | TimedOut): void => {\n      if (result !== TIMED_OUT) stop();",
     [f"{RT}/test/client.test.ts"]),
    ("F6", "The output limit lets one byte too many through", f"{RT}/src/streams.ts",
     "this.#output - stdout.written - stderr.written", "this.#output + 1 - stdout.written - stderr.written",
     [f"{RT}/test/streams.test.ts", f"{RT}/test/run.test.ts"]),
    ("F7", "The output limit counts each stream on its own", f"{RT}/src/streams.ts",
     "this.#output - stdout.written - stderr.written", "this.#output - this.#counts[stream].written",
     [f"{RT}/test/streams.test.ts", f"{RT}/test/run.test.ts"]),
    ("F8", "A write is copied whole, then cut to what is kept", f"{RT}/src/streams.ts",
     "{ stream, bytes: copy(keep) }", "{ stream, bytes: copy(length).subarray(0, keep) }",
     [f"{RT}/test/streams.test.ts"]),
    ("F9", "Reaching the output limit is reported as a normal exit", f"{RT}/src/run.ts",
     'return { kind: "limit-exceeded", limit: "output", bytes: error.limit, ...ended() };',
     'return { kind: "exited", exitCode: 0, ...ended() };',
     [f"{RT}/test/run.test.ts"]),
    ("F10", "The program's memory gets twice the limit as its maximum", f"{RT}/src/memory.ts",
     "const maximum = maximumPages === null ? limitPages : Math.min(limitPages, maximumPages);",
     "const maximum = 2 * limitPages;",
     [f"{RT}/test/memory.test.ts", f"{RT}/test/run.test.ts"]),
    ("F11", "No check that the program fits its memory limit to start", f"{RT}/src/memory.ts",
     "  if (initialPages > limitPages) {", "  if (false) {",
     [f"{RT}/test/memory.test.ts", f"{RT}/test/run.test.ts"]),
    ("F12", "A module whose memory cannot be limited runs anyway (fails open)", f"{RT}/src/memory.ts",
     "  const { initialPages, maximumPages } = readMemoryImport(wasm);",
     "  let found;\n  try {\n    found = readMemoryImport(wasm);\n  } catch {\n    return { kind: \"created\", memory: new WebAssembly.Memory({ initial: 1 }) };\n  }\n  const { initialPages, maximumPages } = found;",
     [f"{RT}/test/memory.test.ts", f"{RT}/test/run.test.ts"]),
    ("F13", "The build no longer imports its memory", f"{RT}/src/profile.ts",
     '  "-Wl,--import-memory",\n', "",
     [f"{RT}/test/profile.test.ts", f"{RT}/test/run.test.ts"]),
    ("F14", "Limits above the maximum are accepted", f"{RT}/src/limits.ts",
     "value < min || value > max ||", "value < min ||",
     [f"{RT}/test/limits.test.ts", f"{RT}/test/client.test.ts"]),
    ("F15", "The IDE gives the run time limit in the wrong unit", "apps/ide/src/run-view.ts",
     "it ran for more than ${durationText(outcome.ms)}", "it ran for more than ${durationText(outcome.ms / 1000)}",
     ["apps/ide/src/run-view.test.ts"]),
]

E2E = [
    ("E1", "The run time clock never starts (F1)", f"{RT}/src/client.ts",
     "      startClock(request.limits.runTime);\n", "      // fault: no run clock\n",
     "infinite loop is stopped"),
    ("E2", "The build clock never starts", f"{RT}/src/client.ts",
     '              if (message.stage === "compiling") startClock(buildTime);\n', "",
     "build longer than its time limit"),
    ("E3", "Reaching the output limit is reported as a normal exit (F9)", f"{RT}/src/run.ts",
     'return { kind: "limit-exceeded", limit: "output", bytes: error.limit, ...ended() };',
     'return { kind: "exited", exitCode: 0, ...ended() };',
     "endless output is stopped"),
    ("E4", "The program's memory gets twice the limit as its maximum (F10)", f"{RT}/src/memory.ts",
     "const maximum = maximumPages === null ? limitPages : Math.min(limitPages, maximumPages);",
     "const maximum = 2 * limitPages;",
     "memory stops growing"),
]


def run(cmd, timeout):
    started = time.time()
    p = subprocess.run(cmd, cwd=ROOT, env=ENV, capture_output=True, text=True, timeout=timeout)
    return p.returncode, p.stdout + p.stderr, time.time() - started


def apply(path, old, new):
    full = os.path.join(ROOT, path)
    original = open(full).read()
    assert original.count(old) == 1, f"{path}: pattern found {original.count(old)} times: {old!r}"
    shutil.copyfile(full, "/tmp/w8/fault/backup")
    open(full, "w").write(original.replace(old, new, 1))
    return full


def restore(full):
    shutil.copyfile("/tmp/w8/fault/backup", full)


def unit():
    rows = []
    for fid, what, path, old, new, tests in UNIT:
        full = apply(path, old, new)
        try:
            code, out, secs = run(["pnpm", "exec", "vitest", "run", *tests], 600)
        finally:
            restore(full)
        failed = re.findall(r"^\s+(?:×|✗|FAIL)\s+(.*)$", out, re.M)
        summary = re.search(r"Tests\s+(.*)", out)
        names = sorted(set(re.findall(r"FAIL\s+\S+\s+>\s+(.*?)(?:\s+\d+ms)?$", out, re.M)))
        rows.append({"id": fid, "fault": what, "file": path, "exit": code,
                     "tests": summary.group(1).strip() if summary else "?",
                     "failing": names, "seconds": round(secs, 1)})
        open(f"/tmp/w8/fault/{fid}.log", "w").write(out)
        print(f"{fid} exit={code} {rows[-1]['tests']} ({what})", flush=True)
    json.dump(rows, open("/tmp/w8/fault/unit.json", "w"), indent=2)


def e2e():
    rows = []
    for fid, what, path, old, new, grep in E2E:
        full = apply(path, old, new)
        try:
            bcode, bout, _ = run(["pnpm", "build"], 600)
            assert bcode == 0, bout
            code, out, secs = run(["pnpm", "--filter", "@klisson/ide", "exec", "playwright", "test",
                                   "e2e/limits.e2e.ts", "--project=chromium", "--trace", "off",
                                   "--retries=0", "-g", grep], 900)
        finally:
            restore(full)
        summary = re.findall(r"^\s+(\d+ (?:passed|failed|flaky|skipped).*)$", out, re.M)
        errors = re.findall(r"^\s+(Error: .*)$", out, re.M)
        rows.append({"id": fid, "fault": what, "file": path, "exit": code, "result": summary,
                     "first_error": errors[:1], "seconds": round(secs, 1)})
        open(f"/tmp/w8/fault/{fid}.log", "w").write(out)
        print(f"{fid} exit={code} {summary} {errors[:1]} ({what})", flush=True)
    # Rebuild without faults.
    bcode, bout, _ = run(["pnpm", "build"], 600)
    assert bcode == 0, bout
    json.dump(rows, open("/tmp/w8/fault/e2e.json", "w"), indent=2)


if __name__ == "__main__":
    {"unit": unit, "e2e": e2e}[sys.argv[1]]()
