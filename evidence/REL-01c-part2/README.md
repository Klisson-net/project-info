# REL-01c part 2 evidence (2026-12-09 to 2026-12-13)

> **Archived** on 2026-12-13 from the project's working files, while website_ide PR #21 awaited review. Apart from this note, the README's links and its last section, "Left out", the files are unchanged. On 2026-12-16, after REL-11 moved the module to [`S-L-A-K-E-R/C23_compat`](https://github.com/S-L-A-K-E-R/C23_compat) and removed it from website_ide's `main`, the link below to `CONFORMANCE.md` on `main` was pinned to `c88e370`, the last REL-01c commit.

Task: REL-01c, second part, which completes it: the C23 `<math.h>` functions that round a result (narrowing operations, π functions, exponentials, logarithms and powers), `iseqsig`, the `<tgmath.h>` macros for them, two fixes to the `<tgmath.h>` macros Clang already had, and the version macros `__STDC_VERSION_MATH_H__` and `__STDC_VERSION_TGMATH_H__`. Part 1 (exact functions, `<float.h>` macros) has its own record, [REL-01c-part1](../REL-01c-part1/README.md).

Pull request: https://github.com/Klisson-net/website_ide/pull/21 (branch `claude/project-thread-a3loo9`, 13 commits, listed in `commits.txt`).
Toolchain: `@yowasp/clang` 21.1.4-3 (wasi-libc `93bd1f60`), Node 26.14.0, pnpm 12.26.0. Native reference: Ubuntu clang 18.1.3 and GCC 13.3 with glibc 2.39, GNU MPFR 4.2.1. C23 text: N3220.

The tables in website_ide [`packages/c23-compat/CONFORMANCE.md`](https://github.com/Klisson-net/website_ide/blob/c88e37069b9fa8b4f9eb58458dbf728fd0073a8398e24e0f2f3cdad2d3b867fd/packages/c23-compat/CONFORMANCE.md) say what each fault was and what caught it; this folder holds the raw inputs, outputs and scripts behind them.

## Final state (last code commit `49d0ea7`)

| File | What it shows |
| --- | --- |
| `final-checks/c23-compat-check.log` | `pnpm check --markdown`: all checks pass, 27 units, 145 items, 110 provided with the overlay (the 5 missing `<math.h>` items are Annex F's optional ones), 216 s |
| `final-checks/c23-compat-crosscheck.log` | `pnpm crosscheck`: identical to glibc for every unit that has a `crosscheck.c` |
| `final-checks/c23-compat-accuracy.log` | `pnpm accuracy`: 255 684 cases in 3 units against MPFR, every function within its bound |
| `final-checks/workspace-test.log` | workspace `pnpm test`: 168 tests |
| `final-checks/format.log`, `lint.log`, `typecheck.log` | Prettier, ESLint and `tsc --build`, all exit 0 |
| `final-checks/toolchain-bundle-update-pin.log`, `toolchain-bundle-verify.log` | bundle re-pinned and verified: 23.6 MB gzip of the 30 MB budget |
| `final-checks/c23-compat-build.log` | the overlay build: 42 files |
| `final-checks/summary.txt`, `allchecks.sh` | exit codes and timings, and the script that ran them as CI does |
| `ci/` | CI job logs (see below) |

## Planted faults (`faults/`)

Each `faults.json` lists the faults (file, text replaced, replacement), `faults.log`/`results.json` what each check gave, and `*-rerun*` the second run after tests were added. The runners plant one fault, run the unit's `test.c` (B), `crosscheck.c` (C), `fail-*.c` (G), `asm-*.c` (H), `same-*.c` (J) and `pnpm accuracy` (K), then restore the file.

| Folder | Faults | Result |
| --- | --- | --- |
| `math-narrowing` | 9 | 8 caught; the ninth (an `ffma` error term) changed no result among 20 million cases built for it (`investigations/ffma-error-term-search.c`) |
| `math-pi` | 15 | 13 caught; two change a result about once in 2²⁹ arguments, or never |
| `math-exp-log` | 18 | 16 caught after K gained the largest reduced arguments; two change a result only within 2⁻³⁷ or 2⁻¹³ ulp of halfway |
| `math-powers` | 22 | 18 caught by a failing check; one more shows only in K's count of results not correctly rounded; one cannot be observed and two moved no tested result across a rounding boundary (see CONFORMANCE.md) |
| `math-iseqsig` | 11 | all caught (`faults-errno*`: the `errno` fault planted again with its own declaration) |
| `tgmath-c23` | 15 | all caught (`faults-ufromfpx*`: `fromfpx` and `ufromfpx` planted again once `asm-fromfpx.c` was added, the first run having missed the first of them) |
| `tgmath-conj-real` | 6 | all caught |
| `tgmath-bit-precise` | 8 | all caught (the runner now also checks each `fail-*.c` message, as `pnpm check` does) |
| `version-macros` | 11 + 5 | all caught: 11 in the two units (`faults-iszero*` is the eleventh), 5 in the completeness rule (`rule-faults.py` runs `pnpm test`; `check-rule-fault.*` is the full `pnpm check` that fails with the expected message) |

`runner-faults.py` is the last version of the runner; `runner-faults-before-2026-12-13.py`, `runner-faults-2026-12-10.py` and `runner-faults-powers.py` are the versions used for the earlier units, and `runner-asm.ts` checks the `asm-*.c` files.

## Accuracy (`accuracy/`)

| Folder | What it shows |
| --- | --- |
| `exp-log-exhaustive-float/` | every `float` argument of `exp2m1f`, `exp10m1f`, `exp10f`, `log2p1f` and `log10p1f` (21 390 950 410 in all), checked natively against a glibc `long double` reference and MPFR near halfway cases: 0 wrong (`check.c`, `run-all.sh`, `run-logs.sh`, one log per range) |
| `exp-log/` | `pnpm accuracy` runs of the exponentials and logarithms, normal and enlarged samples, the table generator and a speed benchmark |
| `math-powers/` | `pnpm accuracy` runs while the power functions were written, the runs under two planted faults, small MPFR programs used to check `compoundn` and `powr` edge cases, and the speed measurement (`speed-pow.c`, `.log`) |
| `math-pi/` | two large sample runs of the π functions against MPFR (about 45 000 cases per function), with summaries. The first (`big.*`) found `sinpi` 0.753 ulp off for a subnormal result, which was fixed before the commit; the second (`big2.*`, with more subnormal cases) has every π function within 0.501 ulp, one `cospi` result being 0.50004 ulp off as the method allows, except `asinpil`, `acospil`, `atanpil` and `atan2pil`, within 1.75 ulps |

## Investigations (`investigations/`)

| File | Finding |
| --- | --- |
| `fma-sign-of-zero.c` | the C library's `fma(-0x1p-600, 0x1p-600, 0.0)` returns +0 where −0 is exact (README known limit; not reported upstream) |
| `glibc-exp10-rounding.c`, `.out` | glibc 2.39's `exp10` is not correctly rounded (2 145 of 2 million random arguments), so it cannot be the reference for the unit's correctly rounded `exp10` |
| `musl-long-double-precision.c`, `.out`, `-errors.txt`, `-summary.txt`, `reference-prototype.c` | the C library's `expl`, `logl`, `powl` and the functions built on them (`expm1l`, `log1pl`, `log2l`, `log10l`, the hyperbolic ones) have only `double` precision: errors up to about 10¹⁹ ulps of binary128 |
| `exp-log-native-vs-wasm/` | hashes of the five `float` functions on every 64th argument: a native build with x87 `long double` constants differs from WebAssembly for `log10p1f` (`find-*.txt` narrows it down), the native build with `-mlong-double-128` (`native128.txt`) matches it exactly, so the exhaustive check above was built that way |
| `cmplx-pedantic.c`, `.txt` | the C library's `CMPLX` and `CMPLXF` do not compile with `-pedantic-errors` in C11, C17 or C23 (`-Wcomplex-component-init`): a strict-mode problem for learners, not fixed by this task |
| `narrowing-double-rounding.c` | the double-rounding case that the narrowing operations must avoid |
| `iseqsig-native-glibc.c`, `probe-iseqsig.c`, `probe-fenv.c` | `iseqsig` and the floating-point environment on glibc and on this target (no `FE_INVALID`) |
| `speed.c` | an early measurement of software binary128 arithmetic against `double` in WebAssembly; the timings in the README's known limits come from `accuracy/exp-log/bench.c` and `accuracy/math-powers/speed-pow.c` (`.log`) |

## `<tgmath.h>` (`tgmath/`) and `<math.h>` completeness (`math-audit/`)

| File | What it shows |
| --- | --- |
| `audit-c17-macros.c`, `.out` | each of the 60 macros Clang's `<tgmath.h>` had before C23 compared with the function C23 says it calls, for every standard argument type (12 639 calls, bit for bit): `conj` of a real argument is the only difference |
| `conj-native.c`, `conj-native-clang18.out`, `conj-native-gcc13-glibc.out` | native Clang gives `conj(2.0f)` = 2 + 0i (the fault), GCC 13 with glibc's `<tgmath.h>` 2 − 0i, as `tgmath-conj-real` does |
| `classify-bitint.c`, `bitint-tgmath.c`, `fp16.c` | `__builtin_classify_type` of bit-precise types, the ambiguous `__tg_promote` call, and why a `_Generic` fix was rejected (it changes `__fp16`) |
| `tgmath-c23-gcc-*` | the one-off comparison of `tgmath-c23` with GCC 13 and glibc 2.39's `<tgmath.h>`, for the macros glibc has |
| `math-audit/math-audit.c`, `math-required.txt`, `math-optional.txt` | the one-off audit of every 7.12 name (294 functions, 39 macros), and the required and optional names taken from N3220; `math-version`'s test now does the same check in every build |

Upstream sources checked on 2026-12-13 (read only, nothing posted): llvm-project `main` `clang/lib/Headers/tgmath.h` (has the `conj` fix, no bit-precise overload, no `__STDC_VERSION_TGMATH_H__`), wasi-libc `main` `libc-top-half/musl/include/math.h` (no `__STDC_VERSION_MATH_H__`, no C23 functions, `math_errhandling` 2).

## CI (`ci/`)

`ci-49d0ea7-*.log`: the three CI jobs of the last code commit, all green on 2026-12-13. "Format, lint and unit tests" runs `pnpm check` (27 units, all checks passed), `pnpm crosscheck` and `pnpm accuracy`; "Typecheck, build and browser smoke test" runs the Playwright tests (toolchain 30, IDE 42, in Chromium, Firefox and WebKit); the optional macOS WebKit job passed too (10 and 14 tests). The commit after it, `ad295ea`, changes one README sentence; `ci-ad295ea-*.log` are the same three jobs on it, the pull request's final commit, all green on 2026-12-13. CI tests each commit merged into the current `main` (`0a0ecda`, which has the WEB-07 tests), so its `pnpm test` runs 231 tests where `final-checks/workspace-test.log`, on the branch alone, runs 168.

`webkit-macos-2a7aaa3*.log` and `webkit-macos-27b56f0.log`: earlier runs of the optional macOS WebKit job, which failed on timing tests unrelated to this task (a toolchain download test, then the WEB-07 output flood test at 322 ms against its 250 ms limit) while the required Linux jobs passed.

## Left out

- Binaries (native test programs, object files) and copies of the unit sources taken during development: the sources are in the pull request's history.
- Raw outputs over 1 MB: the π functions' large-sample outputs (`big.out`, `big2.out`, about 56 MB each, summarized in `accuracy/math-pi/big*.summary`), the full value dumps of the native-versus-WebAssembly comparison (29 MB each, summarized by the hashes in `investigations/exp-log-native-vs-wasm/`), and a 5 MB raw case list from the power functions' development.
- The upstream headers read on 2026-12-13 (llvm-project's `tgmath.h`, wasi-libc's `math.h`): what was checked in them is stated above, with their paths.
