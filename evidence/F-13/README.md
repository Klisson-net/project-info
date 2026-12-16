# F-13 — Define the versioned record envelope, migrations and data inventory: evidence

> **Archived** on 2026-12-15 from the project's working files. Apart from this note and the CI row, text files are unchanged; the CI job logs were downloaded into `ci/`. The screenshots were re-encoded as 256-colour PNG. PR #29 was open for review when this record was archived; `bb03b3a` is its branch commit. PR #29 was rebased as `7764cef` (see below) and rebase-merged by Celeste on 2026-12-16 as `5b5887f`, CI green on `main`.

Task: **F-13.** Done when: the storage contracts define one envelope for every stored record and exported file (kind, format version, random stable ID, revision, last writer's Klisson version, local profile ID) and a registry of every store with its location, user-data or cache status and retention; a migration runner keeps the original bytes until the migrated copy is committed; tests show an older record migrating, an interrupted migration leaving the original intact, a record from a newer version kept byte for byte and reported, and an unregistered store rejected.

- Repository: Klisson-net/website_ide, branch `claude/project-thread-wibott`, commit `bb03b3a` (`feat(F-13): add the versioned record envelope, migrations and data inventory`), on top of `main` `dd9621f`.
- Pull request: https://github.com/Klisson-net/website_ide/pull/29
- Recorded 15 December 2026 in a cloud session: Linux x86-64, Node 26.14.0, pnpm 12.26.0, Playwright 1.65.2 browsers Chromium 159.0.8154.6, Firefox 159.0, WebKit 27.2.

## Results

| Check | Result | File |
| --- | --- | --- |
| `pnpm format:check` | pass | `logs/format-check.log` |
| `pnpm lint` | pass | `logs/lint.log` |
| `pnpm typecheck` | pass | `logs/typecheck.log` |
| `pnpm test` | 553 of 553 (36 files) | `logs/test.log` |
| `@klisson/storage` and `@klisson/core`, verbose | 167 of 167 (130 storage, 37 core of which 7 new) | `logs/storage-core-tests-verbose.log` |
| `pnpm build` | pass | `logs/build.log` |
| `pnpm test:e2e` (app unchanged) | toolchain 30 of 30, IDE 66 of 66, 3 engines | `logs/e2e.log` |
| The package in real engines | 15 of 15 in Chromium, Firefox and WebKit | `logs/cross-engine.log`, `screenshots/` |
| Planted faults | 19 of 19 caught | `logs/faults.log`, `scripts/results.json` |
| CI on `bb03b3a` (15 Dec, 13:44 to 13:56 UTC) | all 3 checks green. Unit 553 of 553 (plus C23 check, labs and accuracy); Linux browsers: toolchain 30 of 30, IDE 66 of 66; WebKit on macOS 26: toolchain 10 of 10, IDE 22 of 22 | `ci/format-lint-unit.log`, `ci/typecheck-build-browser-linux.log`, `ci/webkit-macos.log` |

## Rebase on 16 December 2026

PR #29 conflicted with `main` after REL-11 moved the C23 module out (`1ebb386`, `dbba14f`). The commit was rebased onto `dbba14f` as `7764cef`: `.prettierignore`, `README.md` and `tsconfig.json` lost their `c23-compat` lines and kept the storage ones. The repository scan in `inventory-usage.test.ts` then failed locally on a broken link inside a leftover Playwright `test-results` folder; it now skips test and build output folders and does not follow links (part of `7764cef`). Logs in `rebase-2026-12-16/`.

| Check after the rebase | Result | File |
| --- | --- | --- |
| format, lint, typecheck, build | pass | `rebase-2026-12-16/format-check.log`, `lint.log`, `typecheck.log`, `build.log` |
| `pnpm test` | 523 of 523 (the C23 module's tests left with it) | `rebase-2026-12-16/test.log` |
| Planted faults | 19 of 19 caught | `rebase-2026-12-16/faults.log`, `faults-results.json` |
| `pnpm test:e2e` | toolchain 30 of 30; IDE 65 of 66: the known WebKit pause test, 305 ms under parallel load (limit 250) | `rebase-2026-12-16/e2e.log` |
| That test alone, `--workers=1 --repeat-each=3` | 3 of 3 (61, 81, 63 ms) | `rebase-2026-12-16/e2e-webkit-responsive-1worker.log` |
| CI on `7764cef` | all 3 checks green, WebKit on macOS included | GitHub |

## Planted faults

`scripts/run-faults.py <repo> scripts/faults.json` plants one fault at a time (file, exact text, replacement), runs `vitest --project @klisson/storage`, records whether it fails, and restores the file. `git status` was clean afterwards. `scripts/results.json` lists the first failing test for each fault.

Faults: no journal; journal removed before the commit; no restore of a torn record; no restore of a lost record; migration keeps the old revision; update ignores the expected revision; no profile check; record IDs such as `../x` reach the backend; a newer format read as current; a newer envelope read; migration chain unchecked; migrated body unchecked; an unregistered store opened (inventory returns its first store); evictable user data accepted; the memory backend's swap ignores its expected bytes; NaN accepted as JSON; `encodeRecord` without its check; unknown envelope fields accepted; `localStorage.setItem` planted in `apps/ide/src/App.tsx`.

## Cross-engine run

`scripts/browser/` holds a page (`main.ts`) that runs the package's main scenarios with the platform's own TextEncoder, TextDecoder and Web Crypto: create and read back non-Latin text, the 0.1.0 note migrating, a crash at each of the 3 migration steps (clean and torn), the 3 newer-record fixtures kept byte for byte, invalid UTF-8, an unregistered store, the Klisson inventory. `vite.config.ts` inlines the fixtures (REPO and OUT environment variables); `run.mjs` serves the build and runs it in the three engines, saving a screenshot each. Built with the IDE's Vite 8.4.1; run from `apps/ide` so that `@playwright/test` resolves.

What was injected: nothing in the package; the crashes come from a wrapper backend in the test page, as in the unit tests.

## Limits

- The package has no platform backend yet: IndexedDB and OPFS adapters, with their own crash tests, are IDE-21. The crash tests here use a memory backend that throws, or leaves half a record, at a chosen step.
- No real record kind exists yet; the fixtures are a test kind (`test.note`) written as releases 0.1.0 to 0.3.0 and two future releases would. Real kinds come with IDE-11, IDE-17 and AC-10.
- Linux only, Playwright's engine builds; branded browsers not run. CI adds WebKit on macOS (optional check).
