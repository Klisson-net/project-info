# WEB-08, raised default limits: evidence

> **Archived** on 2026-12-13 from the project's working files. Apart from this note, text files are unchanged; the screenshots and terminal images were re-encoded as 256-colour PNG (2.7 MB instead of 5.8 MB). PR #25 was open for review when this record was archived. It was merged on 2026-12-14 by rebase, this commit as website_ide [`b2db12a`](https://github.com/Klisson-net/website_ide/commit/b2db12ab81c65539748150fd36bddbc688d8c6497cb769c8c13e8747aa61f91b); `e64c0e0` below is its branch commit.

**Done when** (TODO.md, unchanged): infinite loops and excessive output terminate without loss of source.

- Change: website_ide [PR #25](https://github.com/Klisson-net/website_ide/pull/25), second commit `feat(WEB-08): raise the default limits for slower devices and later uses` (`e64c0e0`), on top of the first WEB-08 commit `a28ee1b`, authored and committed as SLAKER. The first commit's record is the [parent folder](../README.md).
- Why: on 13 December 2026 the founder asked for higher default limits before WEB-08 merges, so that later uses (C++, slower school devices, bigger exercises) do not run into them. The founder also asked to keep the slow builds of big global arrays in sight: that is now task WEB-16 in project-info [PR #34](https://github.com/Klisson-net/project-info/pull/34).
- Date: 13 December 2026 (UTC). Machine: cloud container, Linux x86-64, 4 cores, Node 26.14.0, pnpm 12.26.0, Playwright 1.65.2 with Chromium 159.0.8154.6, Firefox 159.0 and WebKit 27.2 (headless). Toolchain bundle `c-yowasp-clang-21.1.4-3`, unchanged.
- CI: all three jobs green on `e64c0e0`, WebKit on macOS 26 included; see [CI](#ci).

## The new defaults

| Limit | Before | Now | Why |
| --- | --- | --- | --- |
| Build time | 60 s | **120 s** | A C file builds in under a second on the test machines, but a low-end device may be several times slower (WEB-13 measures classroom hardware), and C++ with its standard library headers (WEB-11) builds slower than C. Two minutes still ends a build that would take many minutes. |
| Run time | 10 s | **30 s** | Room for a correct but slow program on a slow device. A program still running then is almost always stuck in a loop, and Stop ends it sooner. |
| Memory | 256 MiB | **512 MiB** | Twice a common memory limit for programming exercises, and still room for the browser and the compiler on the 4 GB minimum device. |
| Output | 10 MB | **50 MB** | Each stream keeps only its first 1 MiB anyway, so this limit decides only when a program that prints too much is stopped: 50 MB of endless output is reached in 2.9 to 5.1 s, well before the run time limit. |

Unchanged: the allowed ranges (times up to 10 min, memory up to 4 GiB, output up to 1 GiB), the stream limits of WEB-07 (1 MiB kept per stream, 1 MiB of standard input), and how each limit works. Every limit can still be set for one run through `limits`.

## What was checked

| Check | Result | File |
| --- | --- | --- |
| `pnpm format:check`, `pnpm lint`, `pnpm typecheck` | pass | [`logs/format-check.log`](logs/format-check.log), [`logs/lint.log`](logs/lint.log), [`logs/typecheck.log`](logs/typecheck.log) |
| `pnpm build` | pass | [`logs/build.log`](logs/build.log) |
| Unit tests (`vitest run`) | 309 of 309; the default-limit tests now expect 120 s, 30 s, 512 MiB (506 to 511 MiB given by `malloc`) and 50 MB | [`logs/unit-tests.log`](logs/unit-tests.log), [`terminal/2-unit-tests-web-08.png`](terminal/2-unit-tests-web-08.png) |
| WEB-08 browser tests, 3 engines | 12 of 12 | [`logs/e2e-limits-first-run.log`](logs/e2e-limits-first-run.log) |
| Stress: WEB-08 browser tests repeated 3 times, 3 workers | 36 of 36 | [`logs/e2e-limits-stress-3-workers.log`](logs/e2e-limits-stress-3-workers.log) |
| Whole browser suite (`pnpm test:e2e`), 3 engines | 84 of 84: toolchain 30, IDE 54 | [`logs/e2e-all-engines.log`](logs/e2e-all-engines.log), [`terminal/1-e2e-all-engines.png`](terminal/1-e2e-all-engines.png) |
| The run time limit in real time, each engine | 30,001 to 30,006 ms | [`screenshots/take-screenshots.log`](screenshots/take-screenshots.log), [`screenshots/results.json`](screenshots/results.json) |
| Deliberate faults in the run clock | 2 of 2 caught by the rewritten browser test | [`fault-injection/`](fault-injection/summary.log), [`terminal/3-real-time-and-faults.png`](terminal/3-real-time-and-faults.png) |
| Screenshots | the 4 limits in each engine with the new values; Chromium dark theme | [`screenshots/`](screenshots/) |

## Acceptance in each engine

| | Chromium | Firefox | WebKit |
| --- | --- | --- | --- |
| Infinite loop stopped, real time from "Running" to the limit message (limit 30 s; screenshot script) | 30,001 ms | 30,006 ms | 30,005 ms |
| Infinite loop, browser test with Playwright's clock: still running at 29 s, stopped at 30 s | yes | yes | yes |
| Endless output stopped at 50 MB, from pressing Run, build included (final full run) | 3.40 s | 5.04 s | 2.92 s |
| Longest main-thread pause meanwhile (limit 250 ms) | 27 ms | 20 ms | 60 ms |
| `malloc` in 1 MiB blocks gave, then `NULL` (limit 512 MiB) | 510 MiB | 510 MiB | 510 MiB |
| Build still compiling at 119 s of the page's clock, stopped at 120 s | yes | yes | yes |
| Source, edits made during the run, standard input and output so far kept; next run works | yes | yes | yes |

Across all local runs (15 per limit): 50 MB of output in 2.9 to 5.1 s; longest pause 17 to 82 ms (3 engines in parallel included); `malloc` gave 510 MiB every time.

## The infinite-loop browser test now uses the page's clock

With the first proposal, the browser test waited the real 10 seconds. Waiting the real 30 seconds would keep a CPU core spinning three times longer in each engine, slowing the suite and the timing tests that run beside it (the WEB-06 and WEB-07 main-thread pause tests). The test now does what the build-limit test already did: it installs Playwright's clock, which replaces the page's timers, where the page counts both time limits, and pauses it. The program really spins in its runner worker, which that clock does not touch. The test moves the clock 29 s (the program still runs and its worker is alive), then 1 s more (the page ends it). That checks the boundary exactly. The real 30 s were measured separately, once in each engine, by the screenshot script, which uses no fake clock.

## Fault injection (`fault-injection/inject.sh`)

Each fault is put into `packages/browser-runtime/src/client.ts` alone, the IDE is rebuilt, the rewritten infinite-loop browser test runs in Chromium, and the file is restored (SHA-256 compared afterwards).

| Fault | Caught by |
| --- | --- |
| E5 the run clock never starts | the infinite-loop test: the status stayed "Running" after 30 s of the page's clock ([`E5.log`](fault-injection/E5.log)) |
| E6 the run clock fires one second early | the infinite-loop test: the limit message was already there at 29 s ([`E6.log`](fault-injection/E6.log)) |

The 19 faults of the first commit are in the [parent record](../README.md#fault-injection-fault-injectioninjectpy). They were not planted again; the tests that caught them all pass with the new defaults.

## CI

All three jobs passed on `e64c0e0` (workflow started 2026-12-13 23:44 UTC), WebKit on macOS 26 included.

| Job | Result | Log |
| --- | --- | --- |
| Format, lint and unit tests (Linux) | pass: format, lint, 309 of 309 unit tests, C23 check and crosscheck | [`logs/ci-linux-format-lint-unit-job-e64c0e0.log`](logs/ci-linux-format-lint-unit-job-e64c0e0.log) |
| Typecheck, build and browser smoke test (Linux, three engines) | pass: toolchain 30 of 30, IDE 54 of 54 | [`logs/ci-linux-web-job-e64c0e0.log`](logs/ci-linux-web-job-e64c0e0.log) |
| Browser tests in WebKit on macOS 26 | pass: toolchain 10 of 10, IDE 18 of 18 | [`logs/ci-macos-webkit-job-e64c0e0.log`](logs/ci-macos-webkit-job-e64c0e0.log) |

Measured in CI (Chromium, Firefox and WebKit on Linux, then WebKit on macOS): 50 MB of output took 2.88, 3.45, 2.35 and 3.30 s from pressing Run, with the page's longest pause at 21, 20, 23 and 41 ms; `malloc` gave 510 MiB, then `NULL`, in all four. CI checks the run time limit with Playwright's clock, so it has no real-time figure for it.

## Limits of this evidence

- The new values are a judgement, not a measurement on the target devices: "several times slower" for a low-end Chromebook is an assumption until WEB-13 measures classroom hardware.
- Engines through Playwright, not the branded browsers; locally Linux only.
- Time limits are wall-clock time: a slow or busy device does less in 30 seconds.
- With 512 MiB, a program whose globals alone exceed the memory limit takes far longer than the build limit to build (WEB-16), so the "needs too much memory to start" message is reachable only with a smaller limit; unit tests cover it with a 4 MiB limit.
- The limits are the runtime's defaults; the IDE cannot change them yet (settings are IDE-17).
