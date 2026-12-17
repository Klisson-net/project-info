# CORE-04 · Mapping compiler messages to source files

[Web IDE PR #32](https://github.com/Klisson-net/website_ide/pull/32) · [7eecd34](https://github.com/Klisson-net/website_ide/commit/7eecd347307ebdaec661c255cc14232c06a060d70a3257f4b07740ec342cc236) · 17 December 2026 · Awaiting review

The test compiles a C17 translation unit and a quoted header with errors in both. The header starts with a UTF-8 byte-order mark and uses CRLF. On line 2 a tab and `/*é中🌍*/` precede `missing`. Clang reports byte column **24**. The editor position is **19** in `sub/é.h`. The second error points at `unknown` in `main.c` at line 2, column 25. Neither location is deduced from the width of the caret row.

## Local verification

Linux x86-64, Node 26.14.0, pnpm 12.26.0, Clang 21.1.4 from `@yowasp/clang` 21.1.4-3, Playwright 1.65.2. The browser versions appear in [engines.log](engines.log). Commands run from the Web IDE root.

| Check | Result | Log |
| --- | --- | --- |
| Frozen install, format, lint and strict typecheck | Passed | [Install](install.log), [format](format.log), [lint](lint.log), [typecheck](typecheck.log) |
| `pnpm test` | 580 of 580 | [Suite](test.log) |
| `pnpm exec vitest run diagnostics.test.ts --reporter=verbose` | 49 of 49 | [Cases](focused.log) |
| `pnpm build` | Passed with the pinned 23.6 MB gzip bundle | [Build](build.log) |
| `pnpm --filter @klisson/ide exec playwright test smoke.e2e.ts run.e2e.ts --workers=3` | 15 of 15 | [Regression](regression.log) |
| [Browser probe](engines.mjs) | 5 of 5 in each of Chromium 159, Firefox 159 and WebKit 27.2 | [Transcript and mappings](engines.log) |
| [Deliberate faults](faults.py) | 8 of 8 caught | [First failing test for each change](faults.log) |

Run `node /path/to/engines.mjs` after installing the browsers. It compiles the fixture once in Node with the pinned WebAssembly compiler, then runs the Vite-built adapter on that transcript in each engine. Three additional messages check an outside path, a column beyond the line and a linker error. In a disposable checkout, `python3 /path/to/faults.py` changes one expression at a time and restores it in a finally block.

## Limits

This task adds the portable types, mapper and compiler adapter. It has no new interface to screenshot. A plain-text caret gives a point. The adapter does not infer a token length from display columns. A `#line` directive can name an unexpected position within a valid snapshot file. Unknown paths never become navigation targets. The browser probe uses Playwright engines on Linux. It does not cover branded browsers or physical school hardware.

## Continuous integration

[GitHub Actions run 49951234071](https://github.com/Klisson-net/website_ide/actions/runs/49951234071) passed all three jobs. The archived job logs cover [format, lint and unit tests](ci-quality.log), [Linux typecheck, build and browser tests](ci-linux.log) and [WebKit on macOS](ci-macos.log). Linux passed 30 toolchain and 72 IDE cases, macOS 10 and 24.
