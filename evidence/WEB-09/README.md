# WEB-09 — Enforce WASI capability limits and virtual files: evidence

> **Archived** on 2026-12-14 from the project's working files. Apart from this note and the file paths of the screenshots, text files are unchanged. The screenshots were re-encoded as 256-colour PNG (0.5 MB instead of 1.2 MB) and moved from `screenshots/<scenario>-<engine>.png` to `screenshots/<engine>/<scenario>.png`; the screenshot script, which writes the first form, is `screenshots/take-screenshots.mjs`. PR #26 was open for review when this record was archived. It was merged on 2026-12-14 by rebase as website_ide [`8e6b532`](https://github.com/Klisson-net/website_ide/commit/8e6b53228fd9f17e9c60f95a5d047b8fd7b649a89dadddc094dd47ed8806d68a); `b20c846` below is its branch commit. Two follow-ups have their own records (added 2026-12-31): the [warning when the folder is full](folder-full-warning-2026-12-14/README.md) and [raising its room once](raise-room-once-2026-12-17/README.md).

Task: **WEB-09 — Enforce WASI capability limits and virtual files.** Done when: guest cannot access arbitrary host resources; unauthorized paths and imports fail.

- Repository: Klisson-net/website_ide, branch `claude/project-thread-4heucz`, commit `b20c846` (`feat(WEB-09): grant programs only listed capabilities and a folder of their own`), on top of `main` `b2db12a`.
- Pull request: https://github.com/Klisson-net/website_ide/pull/26
- Recorded 14 December 2026 in a cloud session: Linux x86-64, Node 26.14.0, pnpm 12.26.0, Playwright browsers Chromium 159.0.8154.6, Firefox 159.0, WebKit 27.2. Compiler: the pinned `@yowasp/clang` 21.1.4 bundle (unchanged by this task).

## Results

| Check | Result | File |
| --- | --- | --- |
| `pnpm format:check`, `pnpm lint`, `pnpm typecheck` | pass | `logs/static-checks.log` |
| `pnpm build` | pass | `logs/build.log` |
| `pnpm test` | 395 of 395 | `logs/unit-tests.log` |
| `pnpm test:e2e`, final code | toolchain 30 of 30; IDE 65 of 66 (see below) | `logs/e2e-all-engines-final.log` |
| `pnpm test:e2e`, earlier run of the same feature (before the last host and docs edits) | toolchain 30 of 30; IDE 66 of 66 | `logs/e2e-all-engines.log` |
| WebKit pause test, this branch, 3 engines' worth of parallel workers, `--repeat-each=3` | 2 of 3 pass (208, 400, 136 ms; limit 250) | `logs/e2e-webkit-responsive-rerun.log` |
| Same test on unchanged `main` `b2db12a`, same command | 1 of 3 pass (296, 287, 117 ms) | `logs/e2e-webkit-responsive-main.log` |
| Same test, this branch, `--workers=1` | 3 of 3 pass (63, 69, 97 ms) | `logs/e2e-webkit-responsive-1worker.log` |
| Deliberate faults | 18 of 18 caught | `faults/` |
| Screenshots | 4 scenarios × 3 engines | `screenshots/` |
| CI on `b20c846` (14 Dec, 04:57 to 05:04 UTC) | all 3 checks green. Unit 395 of 395; Linux browsers: toolchain 30 of 30, IDE 66 of 66 (WebKit pause test passed); WebKit on macOS 26: toolchain 10 of 10, IDE 22 of 22, including the 4 WEB-09 tests | `ci/format-lint-unit.log`, `ci/typecheck-build-browser-linux.log`, `ci/webkit-macos.log` |

The one e2e failure is `responsive.e2e.ts` "the editor stays usable while the compiler downloads, starts and compiles" in WebKit: longest main-thread pause 335 ms (limit 250 ms) while other engines ran in parallel. It is pre-existing and not caused by WEB-09: unchanged `main` fails it more often under the same load, and it passes with one worker. Already noted in the WEB-06 and WEB-08 records.

## Deliberate faults

`scripts/run-faults.py` plants one fault at a time (`scripts/faults.json`: file, exact text to replace, replacement, tests to run), runs the named unit tests, records whether they fail, and restores the file. `git status` was clean of faults afterwards.

- `faults/faults-run1.log`, `faults/results-run1.json`: the first run, 18 of 18 reported caught. One of them, `no-emfile` (no limit on open descriptors), was not caught honestly: its test opened files in an endless loop, so without the limit it ran until I stopped the hung test after 13 minutes, and the kill counted as a failure.
- The test's loop was then bounded to `MAX_OPEN_FILES + 10` opens (in the commit). `faults/faults-emfile.log`, `faults/results-emfile.json`: that fault alone again, caught in 4 s by "refuses more than 1024 open files with EMFILE".

The faults: grant a socket function; skip the import check; give the program every shim function; let `..` above the folder stay at the root; let absolute paths out; ignore read-only and write-only rights; remove the byte limit for writes and for resizing; remove the file-count limit; never release bytes of deleted files; allow renaming a folder into itself; no open-descriptor limit; let non-UTF-8 paths through; use the shim's `stat` layout; let the host use the module's exported memory; let the client skip the input-file check; make the IDE say "Finished" for a refused program.

## Screenshots

`screenshots/take-screenshots.mjs` drives the built IDE (`vite preview` on port 4174) in each engine at 1280×1500, types each scenario's program, presses Run and saves the page. `screenshots/screens.json` has each status line, output, listed files and the time from Run.

| Scenario | What it shows |
| --- | --- |
| `<engine>/own-folder.png` | The program writes `notes.txt` and reads it back; `../notes.txt` and `/../../etc/passwd` give "Capabilities insufficient"; `/etc/passwd` gives "No such file or directory"; `/` lists `.`, `..`, `notes.txt`; the page lists `notes.txt (23 bytes)` |
| `<engine>/network-refused.png` | A program calling `recv` is not started; the status names network access and `sock_recv`; no output |
| `<engine>/javascript-import-refused.png` | A program importing `env.fetch` is not started; the status names it |
| `<engine>/file-limit.png` | A program writes 1 MiB blocks until `fwrite` comes up short: "wrote 67108864 bytes, then: No space left on device", the 64 MiB notice, `big.bin (67.1 MB)` |

What was injected: only the C programs typed into the editor. Nothing in the page or runtime was patched for the screenshots.

## Findings

- `@bjorn3/browser_wasi_shim` 0.4.2's in-memory file system is not used: wasi-libc passes rights as `max & fs_rights_inheriting`, which the shim reports as 0, so rights are never enforced; no size limit (one `ftruncate` allocates the whole size); it copies a whole file on every growing write; `Filestat.write_bytes` writes atim/mtim/ctim at offsets 38/46/52 instead of 40/48/56 (fixed on the shim's main branch, not released); `path_open` always appends a descriptor; `sock_*` and `proc_raise` throw strings.
- `<signal.h>` does not compile with the current profile: wasi-libc requires `-D_WASI_EMULATED_SIGNAL`. Candidate follow-up (compiler profile), not tried here.
- musl's `fputs` on a stream opened `"r"` returns `EOF` and sets the error flag but not `errno`.
- File sizes are shown in decimal units (MB) and limits in binary ones (MiB), as in WEB-07 and WEB-08: to unify with I18N-02.

## Limits of this evidence

- Linux only, Playwright's engine builds; branded Chrome, Edge, Safari and Firefox ESR not run locally. CI adds WebKit on macOS (optional check).
- CI job logs were downloaded with `gh api repos/Klisson-net/website_ide/actions/jobs/<id>/logs` (jobs 151406070669, 151406070408, 151406070795); secrets appear masked.
