# WEB-08 — Add timeout, Stop and resource limits: evidence

> **Archived** on 2026-12-13 from the project's working files. Apart from this note and the CI section, text files are unchanged; the screenshots and terminal images were re-encoded as 256-colour PNG (2.7 MB instead of 5.9 MB). PR #25 was open for review when this record was archived. It was merged on 2026-12-14 by rebase as website_ide [`e31357f`](https://github.com/Klisson-net/website_ide/commit/e31357f51be6d74d1942d5c44fa933b106940a69eab421025b9f2761c934e4ef) and [`b2db12a`](https://github.com/Klisson-net/website_ide/commit/b2db12ab81c65539748150fd36bddbc688d8c6497cb769c8c13e8747aa61f91b); `a28ee1b` below is the branch commit of the first. On the same day the founder asked for higher default limits: a second commit, `e64c0e0`, raised them to 120 s to build, 30 s to run, 512 MiB of memory and 50 MB of output. The tables below are the first proposal's (60 s, 10 s, 256 MiB, 10 MB); the new values and their checks are in [raised-defaults-2026-12-13/](raised-defaults-2026-12-13/README.md).

**Done when** (TODO.md): infinite loops and excessive output terminate without loss of source.

- Change: website_ide [PR #25](https://github.com/Klisson-net/website_ide/pull/25), one commit `feat(WEB-08)` (`a28ee1b`) on branch `claude/project-thread-b46m59`, based on `main` at `0a0ecda`, authored and committed as SLAKER. Stop itself landed in WEB-06, as agreed with Celeste on 9 December; WEB-08 adds the limits that end a run by themselves.
- Date: 13 December 2026. Machine: cloud container, Linux x86-64, Node 26.14.0, pnpm 12.26.0, Playwright 1.65.2 with Chromium 159.0.8154.6, Firefox 159.0 and WebKit 27.2 (headless). Toolchain bundle `c-yowasp-clang-21.1.4-3` (pin unchanged, 23.5 MB gzip).
- CI: all three jobs green on Linux (three engines) and WebKit on macOS 26; see [CI](#ci).

## The limits

| Limit | Default | Counted | Past the limit |
| --- | --- | --- | --- |
| Build time | 60 s | from the "compiling" stage; downloading and starting the compiler do not count | the compiler worker is terminated, as Stop does; the next run starts a new one |
| Run time | 10 s | from when the page hands the program to its runner worker | the runner worker is terminated; warnings and the output so far are kept |
| Memory | 256 MiB | the program's whole memory: 1 MiB stack, globals, heap | `malloc` returns `NULL`; a program whose globals alone do not fit does not start |
| Output | 10 MB (10,000,000 bytes) | standard output and error together, kept or not | the write that crosses it is taken up to the limit, then the program is stopped |

The stream limits of WEB-07 (1 MiB kept per stream, 1 MiB of standard input) are unchanged.

## What was checked

| Check | Result | File |
| --- | --- | --- |
| Format, lint, typecheck | pass | [`logs/format-lint-typecheck.log`](logs/format-lint-typecheck.log) |
| Unit tests (`pnpm test`) | 309 of 309, 81 new (228 on `main` at `0a0ecda`) | [`logs/unit-tests.log`](logs/unit-tests.log), [`terminal/2-unit-tests-web-08.png`](terminal/2-unit-tests-web-08.png) |
| Build, toolchain bundle | pass; bundle reproducible and unchanged (manifest SHA-256 `38904d5d…`) | [`logs/build.log`](logs/build.log), [`logs/toolchain-bundle.log`](logs/toolchain-bundle.log) |
| Browser tests, 3 engines (final run) | 84 of 84: toolchain 30, IDE 54, including the 4 new WEB-08 tests in each engine | [`logs/e2e-all-engines.log`](logs/e2e-all-engines.log), [`terminal/1-e2e-all-engines.png`](terminal/1-e2e-all-engines.png) |
| Browser tests, first full run | 83 of 84: the new build-limit test failed in WebKit, a race in the test (see "Found while testing") | [`logs/e2e-all-engines-first-run-webkit-race.log`](logs/e2e-all-engines-first-run-webkit-race.log) |
| New tests on their own, before the full runs | 4 of 4 in Chromium, 8 of 8 in Firefox and WebKit | [`logs/e2e-limits-chromium-first-run.log`](logs/e2e-limits-chromium-first-run.log), [`logs/e2e-limits-firefox-webkit-first-run.log`](logs/e2e-limits-firefox-webkit-first-run.log) |
| Stress: 3 engines in parallel | run time, output and memory tests twice each: 18 of 18; build-limit test 3 times each: 9 of 9 | [`logs/e2e-limits-stress-3-workers.log`](logs/e2e-limits-stress-3-workers.log), [`logs/e2e-build-limit-repeat-3-workers.log`](logs/e2e-build-limit-repeat-3-workers.log) |
| Deliberate faults | 19 of 19 caught (15 unit-level, 4 in the browser) | [`fault-injection/`](fault-injection/results.json), [`terminal/3-fault-injection.png`](terminal/3-fault-injection.png) |
| Screenshots | the 4 limits in each engine; Chromium dark theme | [`screenshots/`](screenshots/) |
| Measurements | browser timings, big-array builds, the compiler's file writes, clang's memory | [`measurements/`](measurements/) |

## Acceptance in each engine

From the final full run ([`logs/e2e-all-engines.log`](logs/e2e-all-engines.log)); every run is in [`measurements/browser-limits.txt`](measurements/browser-limits.txt).

| | Chromium | Firefox | WebKit |
| --- | --- | --- | --- |
| Infinite loop stopped, from "Running" to the limit message (limit 10 s) | 10,001 ms | 10,007 ms | 10,005 ms |
| Endless output stopped at 10 MB, from pressing Run (build included) | 0.85 s | 1.41 s | 1.44 s |
| Longest main-thread pause meanwhile (limit 250 ms) | 29 ms | 16 ms | 24 ms |
| `malloc` in 1 MiB blocks gave, then `NULL` (limit 256 MiB) | 254 MiB | 254 MiB | 254 MiB |
| Build stopped at 60 s of the page's clock, not at 59 s | yes | yes | yes |
| Source, edits made during the run, standard input and output so far kept | yes | yes | yes |
| Next run works (same compiler after a run limit, a new one after the build limit) | yes | yes | yes |

Across all runs: stopped after 9,999 to 10,313 ms; 10 MB of output in 0.85 to 2.0 s; longest pause 11 to 71 ms (3 engines in parallel included).

## What the tests feed the IDE

The programs are in `apps/ide/e2e/limits.e2e.ts` and run with the IDE's default limits:

- `INFINITE_LOOP` reads a line of standard input (`kept as typed`), prints it, writes `now looping for ever` on standard error and spins. The test types `// typed while it ran` into the editor while it runs.
- `ENDLESS_OUTPUT` writes one line on standard error, then numbered 10-byte lines on standard output for ever: 17 + 9,999,983 bytes before the limit.
- `GREEDY` takes 1 MiB blocks with `malloc` and fills them with `memset` until `malloc` returns `NULL`.
- `BIG_ARRAY` is `static int grid[4096][4096];`, 64 MiB of globals, which takes the browser compiler minutes to build.

The build-time test does not wait 60 seconds. It installs Playwright's clock, which replaces the page's timers, and pauses it; clang runs for real in its worker, which that clock does not touch. While the last toolchain file is held back, the test moves the clock 10 minutes: no limit fires, because loading does not count. At "Compiling" it moves the clock 59 s (still compiling, compiler worker alive), then 1 s: the limit fires. The run-time test uses real time.

## Found while testing

1. **Big global arrays build slowly, and quadratically.** Compiling `static char big[N]` takes 0.3 s for 1 MiB, 0.5 s for 4 MiB, 1.7 s for 8 MiB and 7.0 s for 16 MiB; linking takes 60 to 70 ms whatever the size ([`measurements/big-array-compile-link.log`](measurements/big-array-compile-link.log)). The object file holds the zeros (16 MiB `main.o` for 16 MiB of array). The compiler's in-memory file system, in the YoWASP runtime inside `@yowasp/clang`, copies the whole file at every write, and clang writes it 4 KiB at a time. An instrumented copy of the runtime counted 256 writes of 4,096 bytes and 0.23 GiB copied for 1 MiB, and 1,024 writes and 2.42 GiB copied for 4 MiB ([`measurements/yowasp-write-probe.log`](measurements/yowasp-write-probe.log)). As a result, a program with tens of megabytes of globals meets the 60 s build limit before it could meet the memory limit. The fix belongs upstream (grow the file buffer geometrically); nothing was posted there.
2. **The compiler's own memory is not limited.** The bundle's `llvm.core.wasm` defines its memory with 271 pages minimum and 65,536 pages (4 GiB) maximum ([`measurements/wasm-memory-limits.log`](measurements/wasm-memory-limits.log)). Only the build time limit bounds it; capping it means changing the bundle (WEB-12).
3. **A race in the first version of the build-limit test.** Playwright's clock keeps flowing in real time once installed. In WebKit, under the load of the full run, more than a second passed between "Compiling" and the test's 59 s jump, so the limit had already fired when the test checked that the build was still going. The test now pauses the clock; it then passed 9 of 9 with three engines in parallel.
4. **Screenshots of the output need a tall window.** The output view's blocks use `content-visibility: auto`, so a full-page capture of a 720 px window showed the output box blank. That is how the browser skips drawing what is off screen, not a fault of the page. The screenshots here use a 1280 × 1500 window.

## Fault injection (`fault-injection/inject.py`)

Each fault is put into the source alone, the named tests run, and the file is restored; the checksums of every source file were compared afterwards. Results: [`fault-injection/results.json`](fault-injection/results.json); one log per fault.

| Fault | Caught by |
| --- | --- |
| F1 the run time clock never starts | 2 client tests (time limit, 10 s default) |
| F2 the build clock starts with the download | client test "starts the build clock only when clang starts" |
| F3 the build clock starts when the compiler starts | the same test |
| F4 a finished phase leaves its timer running | client tests "no clock running" and "Stop first, limit never fires" |
| F5 a time limit settles without terminating the worker | client test for the build time limit |
| F6 the output limit lets one byte too many through | 11 capture and real-program tests |
| F7 the output limit counts each stream on its own | 3 tests, "both streams together" |
| F8 a write is copied whole, then cut | 2 bounded-copy tests |
| F9 the output limit is reported as a normal exit | 4 real-program tests |
| F10 the memory maximum is twice the limit | 5 memory and real-program tests |
| F11 no check that the program fits to start | 2 tests, "too large to start" |
| F12 a module whose memory cannot be limited runs anyway | 2 refusal tests |
| F13 the build no longer imports its memory | 28 tests (profile, every real program) |
| F14 limits above the maximum are accepted | 6 range tests |
| F15 the IDE gives the time limit in the wrong unit | IDE message test |
| E1 = F1, in Chromium | infinite-loop browser test (status stayed "Running") |
| E2 the build clock never starts, in Chromium | build-limit browser test (status stayed "Compiling main.c as C17") |
| E3 = F9, in Chromium | endless-output browser test ("Finished: exit code 0") |
| E4 = F10, in Chromium | memory browser test (`malloc` gave 510 MiB) |

## CI

All three jobs passed on the branch commit `a28ee1b` (workflow started 2026-12-13 07:44 UTC). GitHub had a macOS runner this time, so WebKit on macOS ran, although that check is optional.

| Job | Result | Log |
| --- | --- | --- |
| Format, lint and unit tests (Linux) | pass: format, lint, 309 of 309 unit tests, C23 check and crosscheck | [`logs/ci-linux-format-lint-unit-job-a28ee1b.log`](logs/ci-linux-format-lint-unit-job-a28ee1b.log) |
| Typecheck, build and browser smoke test (Linux, three engines) | pass: toolchain 30 of 30, IDE 54 of 54 | [`logs/ci-linux-web-job-a28ee1b.log`](logs/ci-linux-web-job-a28ee1b.log) |
| Browser tests in WebKit on macOS 26 | pass: toolchain 10 of 10, IDE 18 of 18 | [`logs/ci-macos-webkit-job-a28ee1b.log`](logs/ci-macos-webkit-job-a28ee1b.log) |

Measured in CI (Chromium, Firefox and WebKit on Linux, then WebKit on macOS): the infinite loop was stopped after 10,001, 10,006, 10,014 and 10,006 ms; 10 MB of output took 1.36, 1.93, 1.40 and 1.06 s from pressing Run, with the page's longest pause at 24, 25, 15 and 22 ms; `malloc` gave 254 MiB, then `NULL`, in all four.

## Limits of this evidence

- Engines through Playwright, not the branded browsers: Chrome, Edge, Safari itself and Firefox ESR were not run. Locally Linux only; CI also runs WebKit on macOS, an optional check since 9 December.
- Time limits are wall-clock time: a slow or busy device does less in 10 seconds.
- The "needs too much memory to start" outcome is tested in Node.js with a 4 MiB limit only. With the default 256 MiB, such a program takes minutes to build (finding 1).
- The memory released when a worker is terminated is shown by the browser reporting the worker as ended, not measured in bytes (WEB-12, WEB-13).
- C cannot catch the output limit; a future C++ program with WebAssembly exceptions might catch it with `catch (...)` (WEB-11), and the time limit would still end it.
- The limits are the runtime's defaults; the IDE cannot change them yet (settings are IDE-17).
