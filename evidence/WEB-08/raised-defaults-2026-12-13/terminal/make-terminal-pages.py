# Renders log excerpts as terminal-style HTML pages for the evidence screenshots.
import html, pathlib, re, sys
out = pathlib.Path("/tmp/w8/raised/term")
STYLE = """<!DOCTYPE html><html><head><meta charset="utf-8"><style>
body { margin: 0; background: #1e1e1e; }
.bar { background: #333; color: #ddd; font: 13px system-ui, sans-serif; padding: 6px 12px; }
pre { margin: 0; padding: 12px 14px; color: #e6e6e6; font: 13px/1.45 "DejaVu Sans Mono", monospace; white-space: pre-wrap; }
.ok { color: #7ec27e; } .bad { color: #f07c6c; }
</style></head><body>"""

def page(name, bar, lines):
    body = []
    for line in lines:
        esc = html.escape(line)
        if re.search(r"✓|\bpassed\b|caught|restored", line) and not re.search(r"NOT caught|failed \(", line):
            esc = f'<span class="ok">{esc}</span>'
        if re.search(r"✘|NOT caught|SOURCE DIFFERS", line):
            esc = f'<span class="bad">{esc}</span>'
        body.append(esc)
    (out / f"{name}.html").write_text(f'{STYLE}<div class="bar">{html.escape(bar)}</div><pre>' + "\n".join(body) + "</pre></body></html>\n")

e2e = pathlib.Path("/tmp/w8/raised-e2e-all-engines.log").read_text().splitlines()
ide = e2e[39:116]
page("1-e2e-all-engines", "website_ide: pnpm test:e2e, Chromium + Firefox + WebKit, WEB-08 with the raised default limits (e64c0e0)",
     ["$ pnpm test:e2e   (IDE part; the toolchain part: 30 passed)", ""] + ide)

unit = pathlib.Path("/tmp/w8/raised-unit-tests.log").read_text().splitlines()
picked = [l for l in unit if "(WEB-08)" in l or "test/limits.test.ts" in l]
summary = [l for l in unit if re.match(r"\s*(Test Files|Tests)\s", l)]
page("2-unit-tests-web-08", "website_ide: pnpm test (Vitest), the WEB-08 tests with the raised default limits (e64c0e0)",
     ["$ vitest run --reporter=verbose   (only the WEB-08 tests are shown; full list in logs/unit-tests.log)", ""] + picked + [""] + summary)

fi = pathlib.Path("/tmp/w8/raised/fault-injection/summary.log").read_text().splitlines()
shots = pathlib.Path("/tmp/w8/raised/screenshots/take-screenshots.log").read_text().splitlines()
page("3-real-time-and-faults", "website_ide: the real 30 s run limit in each engine, and two faults planted in the run clock",
     ["$ node take-screenshots.mjs   (real time, no fake clock, for the run time limit)", ""] + shots +
     ["", "$ fault-injection/inject.sh   (Chromium, the rewritten infinite-loop browser test)", ""] + fi)
print("ok", len(ide), len(picked))
