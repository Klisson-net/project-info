# IDE-10 · Navigating compiler messages

[Web IDE PR #34](https://github.com/Klisson-net/website_ide/pull/34) · [Initial change](https://github.com/Klisson-net/website_ide/commit/9751dbaf73dae72b5c61f19a15710df0334a627bd7511a94e37084b521c48343) · [Keyboard fix](https://github.com/Klisson-net/website_ide/commit/9a5756418dade7e373935b84226e656ce822b91079707cf114e36d6363e90429) · 17 December 2026 · Awaiting review

A message with a position in the compiled draft opens that location in the editor. Ctrl+F8 or Command+F8 cycles through the available messages, including notes, and Enter or Space opens the focused one. A source change removes the actions until the draft matches the build again. Program output stays text, even when it looks like a diagnostic.

## What to try

1. Run the program in the [error screenshot](chromium/error.png). The comment before the typo contains an accented letter. Clang names byte column 34. The editor places its caret at UTF-16 offset 89, immediately before `scroe`.
2. Edit the draft. The transcript stays readable. The [stale view](firefox/stale.png) explains how to restore the actions, and the shortcut leaves focus in the editor.
3. Correct the name and add an unused variable. The [warning](webkit/warning.png) is still navigable after a successful run. The program prints `17`.
4. Look at [the two output streams](firefox/streams.png). The program deliberately prints an imitation error on standard error. Only the real warning in Compiler messages is clickable. Standard error uses a different colour and italics.

## Test results

The final checkout used Linux x86-64, Node 26.14.0, pnpm 12.26.0, Playwright 1.65.2 and the pinned Clang 21.1.4 toolchain. Commands run from the Web IDE root.

| Check | Result | Record |
| --- | --- | --- |
| Frozen install, format, lint and strict typecheck | Passed | [Install](install.log), [format](format.log), [lint](lint.log), [typecheck](typecheck.log) |
| `pnpm test` | 607 of 607 | [Suite](test.log) |
| `pnpm exec vitest run CompilerMessages.test.tsx --reporter=verbose` | 9 of 9 | [Component cases](focused.log) |
| `pnpm build` | Passed with the pinned 23.6 MB gzip bundle | [Build](build.log) |
| `pnpm --filter @klisson/ide exec playwright test diagnostics.e2e.ts --workers=3` | 9 of 9 | [Focused browser cases](browser.log) |
| `pnpm test:e2e --workers=3` | 30 of 30 toolchain and 87 of 87 IDE cases | [Full browser run](e2e.log) |
| Keyboard layout replay | Ctrl+F8 focused the intended error in all nine layout and engine combinations | [Layout data](layouts.json), [results](check.log) |
| axe-core 4.14.1 | Five scans per engine, 15 in total. No violations or incomplete checks reported | [Per-state results](check.log) |
| Deliberate faults | Seven of seven caught | [First failing test for each change](faults.log) |

## Interface checks

The keyboard test uses the real browser compiler, a tab and `/* é中🌍 */`. It navigates to the missing identifier, fixes the draft and reruns it. Other cases cover an offscreen warning, stdout that resembles a compiler error, an unknown file, a linker error, editing during compilation and restoring a draft with two errors. The supplemental checks cover a byte-order mark on line one, a macro expansion, its definition and horizontal scrolling to an error at byte column 223.

| Engine | Error | Edited draft | Warning | 340 px wide | Both streams |
| --- | --- | --- | --- | --- | --- |
| Chromium 159 | [Focused](chromium/error.png) | [Stale](chromium/stale.png) | [Success](chromium/warning.png) | [Wrapped](chromium/narrow.png) | [Output](chromium/streams.png) |
| Firefox 159 | [Focused](firefox/error.png) | [Stale](firefox/stale.png) | [Success](firefox/warning.png) | [Wrapped](firefox/narrow.png) | [Output](firefox/streams.png) |
| WebKit 27.2 | [Focused](webkit/error.png) | [Stale](webkit/stale.png) | [Success](webkit/warning.png) | [Wrapped](webkit/narrow.png) | [Output](webkit/streams.png) |

### Reproduction

- Run [layouts.py](layouts.py) with Python 3 and libxkbcommon to reproduce [layouts.json](layouts.json) for US, French AZERTY and German QWERTZ. The browser check replays the logical keys from the three layouts. The committed browser tests also press the actual shortcut chords through Playwright.
- Keep a working copy of [check.mjs](check.mjs) beside the JSON. After building and installing the Playwright engines, run `AXE=/path/to/axe.min.js node /path/to/check.mjs`. The external scanner is not an application dependency. The archived screenshots are 256-colour PNGs.
- In a disposable checkout, run `python3 /path/to/faults.py`. [The script](faults.py) changes each condition separately and restores the original file. It checks blank state, row alignment, stale and unknown targets, fatal errors, loss of compiler text and a stale shortcut.

### Failures and corrections

The [initial macOS job](ci-macos-initial.log) in [run 49954050010](https://github.com/Klisson-net/website_ide/actions/runs/49954050010) skipped the button during Tab navigation. The follow-up gives keyboard users a direct route through the messages. The test still checks keyboard focus, a visible outline, the caret and an edit followed by a successful run.

The [initial local probe](check-initial.mjs) encountered a [Firefox page crash](check-initial.log) during a nested Playwright style lookup. The final probe uses a direct selector on the same stdout and stderr elements and runs Firefox first. It keeps all assertions and the accessibility scanner. It completed on all three engines with the same application build. The underlying cause of the probe crash is unknown.

### Compiler startup timing

The [first Linux job on the keyboard fix](ci-linux-initial.log) passed all the new diagnostic cases. One existing responsiveness check recorded a **264 ms** main-thread pause while WebKit downloaded, started and ran the compiler. The limit is **under 250 ms**. The full local run measured 74 ms. We kept both the threshold and the application unchanged for the CI retry.

To compare the code revisions, we ran the same WebKit test five times per checkout on the same Linux machine with one worker. These are separate runs with fresh browser contexts. Five observations per revision are too few to attribute the variation to a change in the application.

| Revision | Longest pause per run, ms | Result | Records |
| --- | --- | --- | --- |
| [IDE-10](https://github.com/Klisson-net/website_ide/commit/9a5756418dade7e373935b84226e656ce822b91079707cf114e36d6363e90429) | 233, 102, 57, 92, 101 | 5 of 5 | [Repeat](webkit-repeat.log) |
| [F-14a](https://github.com/Klisson-net/website_ide/commit/aab428153e479d00bd8424d907c642688585d1cbbddea58499f6f35516da58c8) | 35, 96, 134, 90, 255 | 4 of 5 | [Install](control-install.log), [build](control-build.log), [repeat](webkit-control.log) |
| [Original main](https://github.com/Klisson-net/website_ide/commit/99baeff573039c5e69d77c11bad11ef07d0a29ea886828563c255c53f154868a) | 30, 128, 102, 162, 50 | 5 of 5 | [Install](main-install.log), [build](main-build.log), [repeat](webkit-main.log) |

Each comparison checkout used `git archive` at the linked revision, `pnpm install --frozen-lockfile --offline` with a populated store, and `pnpm build`. The timing command was the same in all three directories.

```sh
pnpm --filter @klisson/ide exec playwright test responsive.e2e.ts --project=webkit --workers=1 --repeat-each=5 --grep 'while the compiler downloads'
```

## Continuous integration

[GitHub Actions run 50008577921](https://github.com/Klisson-net/website_ide/actions/runs/50008577921) passed [format, lint and unit tests](ci-quality.log) and [WebKit on macOS](ci-macos.log), including 10 toolchain and 29 IDE cases. The [Linux job retry](ci-linux.log) on [the same commit](https://github.com/Klisson-net/website_ide/commit/9a5756418dade7e373935b84226e656ce822b91079707cf114e36d6363e90429) passed typecheck, build, 30 toolchain and 87 IDE cases. WebKit measured **94 ms** for the startup check on that retry. The variation in the earlier runs remains worth monitoring.

## Limits

Navigation uses the single open `main.c` draft. Unrecognised headers, invalid positions and linker errors have no jump action. The adapter can only use the position Clang prints. A `#line` directive can name a different valid position in the same file. These checks cover Playwright engines. They do not establish branded browser, physical keyboard or screen reader compatibility.
