# WEB-07 evidence: standard input and bounded, separated output streams

> **Archived** on 2026-12-09 from the project's working files. Apart from this note and the CI rows, text files are unchanged; the screenshots were re-encoded as 256-colour PNG (1.6 MB instead of 4.2 MB). PR #20 was merged on 2026-12-09 by rebase as website_ide [`74994db`](https://github.com/Klisson-net/website_ide/commit/74994db9d55fcc3008beeab23650a94aa34b9985f6f036e94c1a98d2be5a48e5); `a8c901e` below is the branch commit. The WebKit-on-macOS check did run on `main` after the merge, and passed: see [macos-ci-2026-12-09](macos-ci-2026-12-09/README.md) (added 2026-12-31).

Task: WEB-07, "Add stdin and stream capture". Done when a sample program consumes input and emits separated, bounded streams.

Change: website_ide [PR #20](https://github.com/Klisson-net/website_ide/pull/20), commit `a8c901e`, branch `claude/project-thread-55upjp`.
Local run: 9 Dec 2026 on Linux x86-64 (cloud container), with Node 26.14.0, pnpm 12.26.0 and Playwright 1.65.2 (Chromium 159.0.8154.6, Firefox 159.0, WebKit 27.2, headless). Toolchain bundle `c-yowasp-clang-21.1.4-3`, pin unchanged.

## Results

| Check | Result | Raw output |
| --- | --- | --- |
| Format, lint, typecheck | pass | [logs/format-lint-typecheck.log](logs/format-lint-typecheck.log) |
| Unit tests (`pnpm test`) | 222 of 222 pass (57 new; 165 before) | [logs/unit-tests.log](logs/unit-tests.log) |
| Build and toolchain bundle | pass, 23.5 MB gzip, pin unchanged | [logs/build.log](logs/build.log), [logs/toolchain-bundle.log](logs/toolchain-bundle.log) |
| Toolchain browser tests, 3 engines | 30 of 30 | [logs/e2e-toolchain-all-engines.log](logs/e2e-toolchain-all-engines.log) (its IDE part did not start: a leftover local preview server held Vite's lock; rerun on the next line) |
| IDE browser tests, 3 engines | 41 of 42; all 15 new WEB-07 tests pass. The failure was WEB-06's WebKit "downloads, starts and compiles" pause test (555 ms with three engines in parallel, limit 250 ms); 4 of 4 when rerun alone (72 to 210 ms). The WEB-06 record already shows 142 ms there; the test involves almost no output | [logs/e2e-ide-all-engines.log](logs/e2e-ide-all-engines.log) |
| Deliberate faults | 10 of 10 caught | [fault-injection/](fault-injection/) |
| Measurements | postMessage cost, layout of 1 MiB, decoding, page pauses, prompt order | [measurements/results.txt](measurements/results.txt) |
| CI on PR #20 (`a8c901e`), Linux | both jobs green: format, lint, 222 unit tests; build, 30 toolchain and 42 of 42 IDE browser tests in Chromium, Firefox and WebKit | [logs/ci-linux-format-lint-unit-job-a8c901e.log](logs/ci-linux-format-lint-unit-job-a8c901e.log), [logs/ci-linux-web-job-a8c901e.log](logs/ci-linux-web-job-a8c901e.log) |
| CI on PR #20, WebKit on macOS | **not run**: twice cancelled after 15 minutes without a GitHub macOS arm64 runner ("The job was not acquired by Runner of type hosted even after multiple attempts"; GitHub notice of macOS capacity constraints). No step ran, so there is no log. Celeste made the check optional on 2026-12-09 | [attempt 1](logs/ci-macos-webkit-attempt1-not-acquired.json), [attempt 2](logs/ci-macos-webkit-attempt2-not-acquired.json) |

## The sample

`packages/browser-runtime/fixtures/c17-stdin-sum` reads `12`, `30`, `forty` and `-2`. It prints `1: 12`, `2: 30`, `4: -2` and `Sum of 3 numbers: 40` on stdout, prints `line 3: not a whole number: "forty"` on stderr, and exits with code 1. It was checked in Node.js (unit test), in each browser engine with the input typed into the page (browser test), and natively with gcc, which gave the same output.

The page shows the stderr line between lines 2 and 4, in the order it was written ([screenshot](screenshots/chromium/1-stdin-sample-separated-streams.png)).

## Bounded streams

Each output stream keeps its first 1 MiB; the rest is counted and dropped. A program that writes 3,000,000 bytes to stdout and one line to stderr shows exactly 1,048,576 bytes of stdout, ending in the middle of line 104857, followed by the whole stderr line. The page says: "Standard output reached its limit: the first 1.0 MB are shown, the remaining 2.0 MB were not kept." ([screenshot](screenshots/webkit/4-stdout-cut-at-limit.png)). An input over 1 MiB is refused before anything starts ([screenshot](screenshots/chromium/6-input-over-limit-refused.png)).

## Page responsiveness with a lot of output

The first version drew the output as one text and froze the page for 637 ms during a 3 MB flood in Chromium. Laying out 1 MiB of text in one `<pre>` takes 400 to 750 ms in every engine. The output is now drawn as blocks of up to 64 lines with `content-visibility: auto`, which takes 2 to 10 ms, and decoded only as it arrives.

| Engine | Longest main-thread pause during the flood (limit 250 ms) |
| --- | --- |
| Chromium | 139 to 157 ms locally (three engines in parallel); 130 ms in CI |
| Firefox | 27 to 92 ms locally; 29 ms in CI |
| WebKit | 31 to 138 ms locally; 41 ms in CI |

## Fault injection

[fault-injection/fault-runner.py](fault-injection/fault-runner.py) puts one fault into the source at a time, runs the named checks and restores the file.

| Fault | Caught by |
| --- | --- |
| F1 the capture ignores the limit | runtime unit tests |
| F2 stdin ignored (always end of file) | runtime unit tests |
| F3 stderr captured as stdout | runtime unit tests |
| F4 the runner holds output back | runtime unit tests and the "output while running" browser test |
| F5 a stopped run loses its output | runtime unit tests |
| F6 the IDE does not check the input size | "input over its limit" browser test |
| F7 the output view drops a block's newline | IDE unit tests and the "kept up to its limit" browser test |
| F8 the parts of a gathered write are not joined | runtime unit tests |
| F9 the runner does not flush before reporting the end | "kept up to its limit" browser test |
| F10 no `content-visibility` on output blocks | flood pause test, narrowly (272 ms against 250 ms) |

[results-all.json](fault-injection/results-all.json) lists F10 as missed: in that run the browser test could not start because the previous fault's preview server still held Vite's lock. F10 was rerun alone and was caught ([results-F10.json](fault-injection/results-F10.json), [F10.log](fault-injection/F10.log)).

## Screenshots

[screenshots/](screenshots/) holds one folder per engine: the sample with input, output while a program runs, output kept after Stop, stdout cut at its limit (end and start of the box), and input over its limit refused. Chromium also has the dark theme. All were taken at device scale factor 2, with no page errors.

## Left out

- The WebKit-on-macOS CI result, which GitHub never ran (see above).
- The scratch scripts for the order experiment and for the layout and long-task measurements: their outputs are in [measurements/results.txt](measurements/results.txt). The postMessage benchmark is kept as [measurements/postmessage-cost.mjs](measurements/postmessage-cost.mjs).

## Limits

- Input is given in advance. Typing while the program waits is WEB-14. wasi-libc, like musl, does not write out a pending prompt before reading stdin ([measurements/results.txt](measurements/results.txt), item 5), which WEB-14 has to handle.
- Output past a limit is dropped while the program keeps running. WEB-08 stops such programs.
- After the first 10,000 writes, output is grouped, so up to 16 ms of the newest output can be lost on Stop.
- Only browser engines were tested, not branded browsers. The contracts are provisional until CORE-05.
