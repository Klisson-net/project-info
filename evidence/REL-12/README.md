# REL-12 evidence (2026-12-14)

> **Archived** on 2026-12-14 from the project's working files, while website_ide PR #27 awaited review. Apart from this note, the files are unchanged; the images are the same 256-colour PNGs as there, without the metadata chunk that the working files' folder adds to images. PR #27 was merged on 2026-12-14 by rebase onto WEB-09 ([`8e6b532`](https://github.com/Klisson-net/website_ide/commit/8e6b53228fd9f17e9c60f95a5d047b8fd7b649a89dadddc094dd47ed8806d68a)), as website_ide [`70c7e4c`](https://github.com/Klisson-net/website_ide/commit/70c7e4c831708245321ac59f4451045a5a405d49744be0446858039cfb20808e) to [`dd9621f`](https://github.com/Klisson-net/website_ide/commit/dd9621f12e9774f01f93934c0b92a00c478082e5a8a9981dfae3064cc2fed245) (17 commits); `7b9a543` below is the branch commit of the last one. On 2026-12-16, after REL-11 moved the module to [`S-L-A-K-E-R/C23_compat`](https://github.com/S-L-A-K-E-R/C23_compat) and removed it from website_ide's `main`, the two links below to `packages/c23-compat` on `main` were pinned to `dd9621f`.

Task: REL-12, a runnable C23 test suite with a lab for each new feature. Each lab is a short, commented C23 program with its exact expected output and a few lines on when to use the feature, under MIT-0 so that other projects can copy it. The labs are also the suite: `pnpm labs` builds each one as strict C23 with the C23 compatibility overlay, runs it and compares its output byte for byte, in CI on every pull request.

Pull request: https://github.com/Klisson-net/website_ide/pull/27 (branch `claude/project-thread-drpwl1`, 17 commits, listed in [`commits.txt`](commits.txt)), based on `main` at `b2db12a`.
Pinned toolchain: `@yowasp/clang` 21.1.4-3 (Clang 21.1.4 built with assertions, wasi-libc `93bd1f60`, target `wasm32-wasip1`), Node 26.14.0, pnpm 12.26.0.
Plain command line: Ubuntu clang 21.1.8 from apt.llvm.org with `libclang-rt-21-dev-wasm32`, the pinned wasi-libc, Wasmtime 51 (through wasmtime-py 51.0.0).
Native reference: GCC 14.2 and Clang 21.1.8 with glibc 2.39, x86-64 Linux. C23 text: N3220.

The labs and the lists they are checked against are in website_ide `packages/c23-compat`: [`labs/`](https://github.com/Klisson-net/website_ide/tree/dd9621f12e9774f01f93934c0b92a00c478082e5a8a9981dfae3064cc2fed245/packages/c23-compat/labs), its generated [`COVERAGE.md`](https://github.com/Klisson-net/website_ide/blob/dd9621f12e9774f01f93934c0b92a00c478082e5a8a9981dfae3064cc2fed245/packages/c23-compat/labs/COVERAGE.md), `language.ts` (the 47 C23 language features), `annex-m.ts` (the 58 changes of Annex M.2) and `inventory.ts` (the 145 library items, from REL-01a). This folder holds the outputs, logs and scripts behind them. Links to `main` work once PR 27 is merged.

## Done when (TODO.md)

| Condition | Result | Files |
| --- | --- | --- |
| Every C23 addition in the module's inventory and every C23 language feature has a lab, or is listed as unsupported by the pinned toolchain with the reason | 71 labs (37 language, 34 library). 41 of 47 language features have labs; the other 6 are unsupported by Clang 21, each with its reason and a probe that `pnpm labs` compiles to confirm it is still refused. 110 of 145 library items have labs: every item that wasi-libc or a unit provides. The other 35 are not provided yet (29, REL-01d) or optional (6). The coverage check fails when a supported feature or a provided item has no lab, or a lab claims something absent | [`final-checks/c23-compat-labs.log`](final-checks/c23-compat-labs.log), `terminal/1-labs.*`, [`screenshots/`](screenshots/) (`COVERAGE.md` as GitHub renders it), [`faults/`](faults/) |
| Each lab is also a test, built with `-std=c23 -pedantic-errors -Wall -Wextra -Werror` (a lab may silence one warning that the pinned Clang wrongly gives on valid C23, with a comment), its output compared exactly, in CI on every pull request | All 71 pass, and all 39 `fail-*.c` programs are refused with their expected message. Two labs silence one warning each, with the reason beside it: `exact-width-formats` (`-Wformat`, which does not know `%w32d`) and `no-trigraphs` (`-Wtrigraphs`, about character sequences that were trigraphs before C23). `fallthrough` turns `-Wimplicit-fallthrough` on as an error, since `-Wall -Wextra` leave it off in Clang. CI step `pnpm --filter @klisson/c23-compat labs` | [`final-checks/c23-compat-labs.log`](final-checks/c23-compat-labs.log), [`ci/`](ci/) |
| The labs run from a plain command line with the overlay | 71 of 71 print their expected output and 39 of 39 `fail-*.c` are refused, built with a Clang that is not the pinned YoWASP one, and run with Wasmtime. The labs README gives the commands | [`plain-command-line/`](plain-command-line/), `terminal/2-plain.*`, [`final-checks/labs-plain-command-line.log`](final-checks/labs-plain-command-line.log) |
| The browser IDE can later open them as examples | Described, not tested: each lab is one folder with a `lab.json` (title, what it shows, link flags), one program, its expected output and any data file, and nothing else lists them. No IDE change in this task | none |
| REL-01 and REL-07 cite the suite as the C23 coverage evidence | Done in the project-info pull request that archives this record | project-info `TODO.md` |

## Final state (branch head `7b9a543`)

| File | What it shows |
| --- | --- |
| [`final-checks/c23-compat-labs.log`](final-checks/c23-compat-labs.log) | `pnpm labs --markdown`: 71 labs, 39 `fail-*.c`, 6 unsupported-feature probes, coverage 41 of 47 and 110 of 145, all passed in 17.4 s; its output is identical to the committed `labs/COVERAGE.md` |
| [`final-checks/c23-compat-check.log`](final-checks/c23-compat-check.log) | `pnpm check --markdown`: all checks pass, 27 units, 145 items, 110 provided (238 s); identical to `INVENTORY.md`, which the commit moving the Markdown escaping into `scripts/markdown.ts` must not change |
| [`final-checks/workspace-test.log`](final-checks/workspace-test.log) | workspace `pnpm test`: 332 tests, including the new lab layout and coverage tests |
| [`final-checks/format.log`](final-checks/format.log), [`lint.log`](final-checks/lint.log), [`typecheck.log`](final-checks/typecheck.log) | Prettier, ESLint and `tsc --build`, all exit 0 |
| [`final-checks/bundle-verify.log`](final-checks/bundle-verify.log) | toolchain bundle unchanged (the labs are not in it): 23.6 MB gzip |
| [`final-checks/c23-compat-build.log`](final-checks/c23-compat-build.log) | the overlay build used by the plain command line run: 42 files |
| [`final-checks/labs-plain-command-line.log`](final-checks/labs-plain-command-line.log) | the plain command line run of every lab, as in [`plain-command-line/`](plain-command-line/) |
| [`final-checks/summary.txt`](final-checks/summary.txt), [`allchecks.sh`](final-checks/allchecks.sh) | exit codes and timings, and the script that ran them |

`pnpm crosscheck` and `pnpm accuracy` were not run locally, as no unit changed; CI ran both (see [`ci/`](ci/)).

## Plain command line (`plain-command-line/`)

[`scripts/plain.sh`](scripts/plain.sh) builds each lab with `clang-21 --target=wasm32-wasip1 --sysroot=<pinned wasi-libc> -std=c23 -pedantic-errors -Wall -Wextra -Werror -isystem dist/c23-compat/include`, links the overlay library and the lab's link flags, runs it with [`scripts/wasmtime-run.py`](scripts/wasmtime-run.py) (as `wasmtime run program.wasm` does: no arguments, no environment, no folders) and compares its output with `expected.txt`; the program must also exit with status 0 and write nothing on standard error. Each `fail-*.c` must be refused with its message. [`outputs/`](plain-command-line/outputs/) has each lab's output, [`plain-run.log`](plain-command-line/plain-run.log) the result per lab.

The sysroot holds only wasi-libc's `wasm32-wasip1` folders, taken from `@yowasp/clang`'s `gen/llvm-resources.tar`. A first run used the whole archive as the sysroot: `atomic-char8` and `checked-arithmetic` did not build and `header-versions` printed other lines, because the archive's root `include/` also holds YoWASP's Clang resource headers, and the native Clang's `<stdatomic.h>` and `<stdckdint.h>` then include copies with the same include guards and end up empty. The labs README shows how to take only the C library. That first run is described here, not kept.

## Native cross-check (`native/`)

[`scripts/native.sh`](scripts/native.sh) builds each lab natively, without the overlay, with GCC 14.2 and with Clang 21.1.8 on glibc 2.39, with the same strict flags, and compares the output. [`native-cross-check.log`](native/native-cross-check.log) has the raw results, [`native-summary.txt`](native/native-summary.txt) the table (from [`scripts/native-summary.py`](scripts/native-summary.py)), [`outputs/`](native/outputs/) each compiler's messages (`.log`) and the program's output (`.txt`).

- GCC 14.2 prints the expected output for 59 of the 71 labs, Clang 21.1.8 for 59, both for 57.
- The others need what glibc 2.39 or the compiler lacks: `call_once` in `<stdlib.h>`, `free_sized`, `memalignment`, `memset_explicit`, the new `<math.h>` functions, C23's `fromfp` (glibc 2.39 returns `intmax_t`), and the `<tgmath.h>` macros for them; `#embed` and the C23 value of `__STDC_VERSION__` in GCC 14 (it gives `202000`); `FLT_IS_IEC_60559` and `DBL_SNAN` in Clang 21's `<float.h>`. `header-versions` prints "lacks some of C23" for `<math.h>` and `<tgmath.h>` with both, which is that lab's purpose.
- So the labs are portable C23 wherever the C library and compiler have the feature, and the overlay is what makes the rest work on the browser target.

## Planted faults (`faults/`)

| File | Fault | Caught by |
| --- | --- | --- |
| [`coverage-faults.sh`](faults/coverage-faults.sh), [`coverage-faults.log`](faults/coverage-faults.log) | the `unreachable` lab claims `nullptr_t` instead of `unreachable` | 2 vitest tests: "no lab shows unreachable", and `COVERAGE.md` out of date |
| same | `COVERAGE.md` edited by hand (a second lab in the `unreachable` row) | the vitest test comparing it with `pnpm labs --markdown` |
| same | the `atomic-char8` lab also claims `char8_t`, which nothing provides yet | `pnpm labs`: "shows char8_t, which neither the pinned toolchain nor a unit provides" |
| [`language-probe-faults.txt`](faults/language-probe-faults.txt) | the probe of `compound-literal-storage` changed so that it compiles | `pnpm labs`: "now compiles with the pinned toolchain. Mark it supported and write its lab" |
| same | the expected message of the `decimal-floating` probe changed | `pnpm labs`: "rejected, but not with ..." and the compiler's actual message |

The script restores each file and reruns the tests (13 of 13 pass afterwards). [`language-probe-faults.txt`](faults/language-probe-faults.txt) holds the two messages only; the edits to `language.ts` were made by hand and undone.

Writing the expected outputs by hand first also caught two mistakes of mine before they were committed: in `strtol-binary` and `llogb` the hand-worked output was wrong, and the lab's run showed it. The expected outputs of four math labs were also computed independently with mpmath at 300 or 400 bits (`scripts/expect-math-*.py`).

## Findings (`investigations/`)

[`investigations/findings/`](investigations/findings/) reruns the probes behind each finding on 2026-12-14: [`pinned-findings.ts`](investigations/findings/pinned-findings.ts) (run from `packages/c23-compat`, where `@yowasp/clang` resolves) with the pinned Clang, [`native-findings.sh`](investigations/findings/native-findings.sh) with GCC 14.2 and Clang 21.1.8, both with the lab flags and `-c`.

| Finding | Files |
| --- | --- |
| **The pinned Clang crashes on valid C23.** Copying a structure value between two compatible definitions from different scopes (C23 tag compatibility, N3037), such as a file-scope `PAIR(int)` return type and a `(PAIR(int)){...}` compound literal, fails an assertion ("Implicit cast types must be compatible", `CGExprAgg.cpp`) and the compiler ends in a WebAssembly trap. The pinned build has assertions enabled; LLVM issue 174283 describes the same assertion. GCC 14.2 and Clang 21.1.8 from Ubuntu, without assertions, compile it. Pointers between scopes and redefinitions in the same scope work, and the `tag-compatibility` lab uses those. In the IDE a learner would see only "RuntimeError: unreachable": showing that the compiler crashed, with its output, is a follow-up candidate | [`findings/pinned-clang-findings.log`](investigations/findings/pinned-clang-findings.log) (`h1.c`, `h4.c`, `g1.c`, `p1.c`, `p2.c` crash; `h3.c`, `h5.c`, `p3.c`, `p4.c`, `p5.c` compile), [`findings/native-findings.log`](investigations/findings/native-findings.log), [`probes/probe5/`](investigations/probes/probe5/), [`crash.ts`](investigations/crash.ts) (the first reproduction) |
| **Clang 21 refuses a `constexpr` structure member in an integer constant expression** (`static_assert`, enumeration value, array size): "folding it to a constant is a GNU extension". Valid C23 (6.6), accepted by GCC 14.2; LLVM issue 178349, fixed after Clang 21. Initializers work, so the `constexpr` lab uses one | [`findings/pinned-clang-findings.log`](investigations/findings/pinned-clang-findings.log) and [`findings/native-findings.log`](investigations/findings/native-findings.log) (`c1.c` to `c4.c`), [`probes/probe7/`](investigations/probes/probe7/) |
| **Clang 21's `-Wformat` does not know `%wN` and `%wfN`**, so a correct `printf("%w32d", ...)` fails under `-Werror` | [`findings/pinned-clang-findings.log`](investigations/findings/pinned-clang-findings.log) (`nopragma.c`: the `exact-width-formats` lab without its pragma), [`probes/probe12/`](investigations/probes/probe12/) |
| **Clang does not warn about a missing return after a `switch` that covers every enumerator; GCC does** (`-Wreturn-type`), so the `unreachable` lab uses `n % 3`, which both compilers check, rather than an enumeration | [`findings/enum-switch.c`](investigations/findings/enum-switch.c), both logs |
| **GCC 14 refuses `strndup("short", 100)` under `-Werror`** (`-Wstringop-overread`: the bound exceeds the literal's size), although `strndup` stops at the end of the string. The `strdup` lab shows a bound longer than the string through an array of names, which GCC accepts | [`findings/strndup-overread.c`](investigations/findings/strndup-overread.c), [`findings/native-findings.log`](investigations/findings/native-findings.log) |
| **Three warnings of the pinned Clang on valid C23**, which the labs avoid rather than silence: `bool b = nullptr;` (allowed by 6.5.17.2) gives `-Wnull-conversion`; `typedef int bool;` is an error ("redeclaration of C++ built-in type 'bool'"), as it must be in C23; and `-Wall -Wextra` do not enable `-Wimplicit-fallthrough` | [`findings/pinned-clang-warnings.log`](investigations/findings/pinned-clang-warnings.log), [`findings/nullptr-to-bool.c`](investigations/findings/nullptr-to-bool.c), [`probes/probe3/k2.c`](investigations/probes/probe3/k2.c), [`probes/probe/r03_fallthrough.c`](investigations/probes/probe/r03_fallthrough.c) |
| **`BITINT_MAXWIDTH` is 128 on `wasm32`** (8 388 608 for Clang on x86-64, 65 535 for GCC), so the `bitint` lab prints only that it is at least `ULLONG_WIDTH`. **`ATOMIC_CHAR8_T_LOCK_FREE` is 2** on every target checked, which the `atomic-char8` lab relies on with an `#if` | [`findings/target-macros.log`](investigations/findings/target-macros.log), [`probes/probe13/lockfree.c`](investigations/probes/probe13/lockfree.c) |

[`probes/`](investigations/probes/) holds the small programs written while finding out what the pinned Clang accepts, by feature: `probe/` (first survey, all features), `probe2/` (`__has_c_attribute` values, `_FloatN` types), `probe3/` (keywords, `static_assert`), `probe4/` (enumerations, `_BitInt`, `typeof`), `probe5/` (tag compatibility, variably modified types), `probe6/` (`auto`, `constexpr`, empty initializer), `probe7/` (`constexpr` members), `probe8/` (functions, variadics, labels), `probe9/` (attributes), `probe10/` (literals, characters, identifiers), `probe11/` (preprocessor), `probe12/` (exact-width formats), `probe13/` (enumeration switch, lock-free macros). Their outputs at the time were not kept, except where the table above reruns them; what they showed is in the labs, `language.ts` and the findings above.

Nothing was reported upstream.

## Terminal captures (`terminal/`) and screenshots (`screenshots/`)

| File | What it shows |
| --- | --- |
| [`terminal/1-labs.png`](terminal/1-labs.png), `.txt` | `pnpm labs --markdown` on every lab, `COVERAGE.md` compared, then four library labs with their output |
| [`terminal/2-plain.png`](terminal/2-plain.png), `.txt` | the overlay build and the plain command line run of all 71 labs |
| [`terminal/3-native.png`](terminal/3-native.png), `.txt` | the native cross-check and its summary |
| [`terminal/4-faults.png`](terminal/4-faults.png), `.txt` | the three coverage faults, each caught, then restored |
| [`terminal/5-final.png`](terminal/5-final.png), `.txt` | the final checks' summary |
| [`screenshots/6-coverage-github.png`](screenshots/6-coverage-github.png) | the top of `labs/COVERAGE.md` on the pull request's branch, as GitHub renders it: summary and the first language features |
| [`screenshots/7-coverage-annex-github.png`](screenshots/7-coverage-annex-github.png) | its Annex M.2 section: each change of C23 with its labs or why none shows it |
| [`screenshots/8-coverage-uchar-github.png`](screenshots/8-coverage-uchar-github.png) | the end of its `<uchar.h>` section and its `<wchar.h>` section: items that a unit provides, with their labs, and items waiting for REL-01d |

The transcripts are the commands as run and their output; [`scripts/render-terminal.cjs`](scripts/render-terminal.cjs) drew the images from them. The screenshots were taken with Playwright's Chromium ([`scripts/github-shot.cjs`](scripts/github-shot.cjs), `github-shot-annex.cjs`). All images are 256-colour PNG.

## CI (`ci/`)

`ci-7b9a543-*.log`: the three CI jobs of the pull request's head commit, all green on 2026-12-14 (09:45 to 09:52 UTC). CI tests the branch merged into `main` (`2961cf2`, a merge of `7b9a543` into `b2db12a`, which is also the branch's base, so it runs the same code).

| File | Job | Result |
| --- | --- | --- |
| [`ci-7b9a543-format-lint-unit.log`](ci/ci-7b9a543-format-lint-unit.log) | Format, lint and unit tests | `pnpm test` 332 tests; `pnpm check` all passed (27 units); `crosscheck` identical to glibc for every unit it can compare (11 skipped, each with its reason in the log); `accuracy` 255 684 cases within bounds; `pnpm labs`: 71 labs, 39 `fail-*.c`, 6 probes, coverage 41 of 47 and 110 of 145, all passed in 12.1 s |
| [`ci-7b9a543-typecheck-build-browser.log`](ci/ci-7b9a543-typecheck-build-browser.log) | Typecheck, build and browser smoke test | typecheck and build; Playwright: toolchain 30 passed, IDE 54 passed (Chromium, Firefox, WebKit) |
| [`ci-7b9a543-webkit-macos.log`](ci/ci-7b9a543-webkit-macos.log) | Browser tests in WebKit on macOS (optional) | toolchain 10 passed, IDE 18 passed |

The labs change no browser code; the browser jobs show that nothing else moved. GitHub masked the job's token as `***`.

## Scripts (`scripts/`)

[`allchecks.sh`](scripts/allchecks.sh) (final checks), [`precommit.sh`](scripts/precommit.sh) (run before each commit on the labs it touched), [`plain.sh`](scripts/plain.sh) and [`wasmtime-run.py`](scripts/wasmtime-run.py) (plain command line), [`native.sh`](scripts/native.sh) and [`native-summary.py`](scripts/native-summary.py) (native cross-check), [`coverage-faults.sh`](scripts/coverage-faults.sh) (planted faults), [`cov.ts`](scripts/cov.ts) and [`inv-list.ts`](scripts/inv-list.ts) (coverage and inventory listings used while writing the labs), `expect-math-*.py` (independent expected outputs), [`render-terminal.cjs`](scripts/render-terminal.cjs), `github-shot*.cjs` (images). They are scratch scripts with this machine's paths (`/tmp/rel12`, `/home/user/website_ide`, Node under `/tmp/node26`).

## Limits

- **Coverage is measured against the project's own lists.** `language.ts` (47 features) and `annex-m.ts` were written for this task from N3220's Annex M.2 and the C23 papers; `inventory.ts` comes from REL-01a. A C23 change missing from them would not be noticed. Each list names its sources so that it can be reviewed.
- **One target.** The labs run on `wasm32-wasip1` with the pinned wasi-libc, in Node for `pnpm labs` and in Wasmtime for the plain command line. The target differs from a desktop one (`long` is 32 bits, `BITINT_MAXWIDTH` is 128, `long double` is binary128), and the labs avoid printing such values: every lab that builds natively on x86-64 prints the same output there, except the two whose output is about the C library or the compiler (`header-versions`, and `feature-tests` with GCC 14).
- **Native checks ran on Linux x86-64 only**, with the compilers above.
- **A lab shows a feature; it does not test it exhaustively.** Each unit keeps its own tests (`pnpm check`, `crosscheck`, `accuracy`), as REL-12's non-goals say.
- **Not in the REL-11 repository yet.** REL-12 places the labs in `S-L-A-K-E-R/C23_compat`. That repository was empty when this task started, and the labs need the module, which moves there with REL-11; until then they live in `packages/c23-compat/labs/`, already under MIT-0 (`labs/LICENSE`).
- **The browser IDE does not open the labs yet**; the layout allows it.

## Left out

- Build outputs: the overlay (`dist/`, rebuilt by `pnpm build` or `node scripts/build.ts`), every `.wasm` and native program, the probes' binaries and object files.
- The extracted wasi-libc sysroot (about 7 MB, from `@yowasp/clang`'s `gen/llvm-resources.tar`, as the labs README shows) and the Python virtual environment with Wasmtime.
- The N3220 text, `pdftotext` of the public draft from open-std.org.
- The screenshots and terminal images at full colour: they were re-encoded as 256-colour PNG before being added here.
