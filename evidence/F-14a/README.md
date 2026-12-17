# F-14a · Run and Stop from the keyboard

[Web IDE PR #33](https://github.com/Klisson-net/website_ide/pull/33) · [aab4281](https://github.com/Klisson-net/website_ide/commit/aab428153e479d00bd8424d907c642688585d1cbbddea58499f6f35516da58c8) · 17 December 2026 · Awaiting review

Run and Stop now share one command definition each across buttons and keyboard shortcuts. The same registry handles the three folder capacity actions. Press Ctrl+Enter to start, Ctrl+Shift+Enter to stop, or use Command on macOS. In the browser checks the editor keeps focus and a second run uses the edited draft.

## Local verification

Linux x86-64, Node 26.14.0, pnpm 12.26.0, Playwright 1.65.2. Commands run from the Web IDE root.

| Check | Result | Evidence |
| --- | --- | --- |
| Frozen install, format, lint and strict typecheck | Passed | [Install](install.log), [format](format.log), [lint](lint.log), [typecheck](typecheck.log) |
| `pnpm test` | 598 of 598 | [Suite](test.log) |
| `pnpm exec vitest run commands.test.ts App.test.tsx --reporter=verbose` | 22 of 22 | [Command and app cases](focused.log) |
| `pnpm build` | Passed | [Build](build.log) |
| `pnpm --filter @klisson/ide exec playwright test commands.e2e.ts capabilities.e2e.ts --workers=3` | 24 of 24 | [Keyboard and folder actions](browser.log) |
| US, French AZERTY and German QWERTZ | Run and Stop worked in all nine layout and engine combinations | [Key data](layouts.json), [browser log](check.log) |
| axe-core 4.14.1 | Nine scans, no reported violations, some inconclusive checks | [Results by state](check.log) |
| Deliberate faults | All seven caught | [Lint errors and first failing test per change](faults.log) |

## Interface review

The light view shows the keyboard focus ring on Run. In the dark view the program is running and Stop is available. At 340 CSS pixels the actions wrap without widening the page. Screenshots are indexed PNGs with up to 256 colours.

| Engine | Run focused | Running | Stopped at 340 px |
| --- | --- | --- | --- |
| Chromium 159 | [Light](chromium/idle.png) | [Dark](chromium/running.png) | [Narrow](chromium/narrow.png) |
| Firefox 159 | [Light](firefox/idle.png) | [Dark](firefox/running.png) | [Narrow](firefox/narrow.png) |
| WebKit 27.2 | [Light](webkit/idle.png) | [Dark](webkit/running.png) | [Narrow](webkit/narrow.png) |

## Reproduction and limits

- [layouts.py](layouts.py) reads the three PC105 layouts with libxkbcommon. Run `python3 /path/to/layouts.py` to reproduce the JSON. The physical Q, Y and 1 positions vary. Return stays Return with both modifier combinations.
- Keep [check.mjs](check.mjs) next to a copy of the JSON. After building and installing Playwright's engines, run `AXE=/path/to/axe.min.js node /path/to/check.mjs`. It replays synthetic logical keyboard events on the production preview. The committed browser suite also presses the shortcut chords through Playwright. No physical keyboards, screen readers or branded browsers were tested locally.
- The canvas and button colours use system colours. The scanner could not decide the output box's ARIA check in all three engines or stdout contrast in Chromium and WebKit. Zero reported violations is limited to the nine states scanned. The scanner was installed separately from the project.
- In a disposable checkout, run `python3 /path/to/faults.py`. [This script](faults.py) submits a raw button with a click handler to ESLint through stdin. It then changes disabled-state, composition, repeat, Alt, conflict and override handling one at a time, restoring the file after each run.
- This part of F-14 accepts overrides in memory. Settings and persistence depend on IDE-17. The F-14 checkbox stays open.

## Continuous integration

[GitHub Actions run 49952662883](https://github.com/Klisson-net/website_ide/actions/runs/49952662883) passed all three jobs. The archived logs cover [format, lint and unit tests](ci-quality.log), [Linux typecheck, build and browser tests](ci-linux.log) and [WebKit on macOS](ci-macos.log). Linux passed 30 toolchain and 78 IDE cases, macOS 10 and 26.
