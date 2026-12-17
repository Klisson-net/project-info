# Task evidence

This folder keeps the proof behind each finished checklist task: what was run, on which target and versions, what it printed and what it did not cover. Pull request descriptions summarize a result, and GitHub deletes Actions logs after 90 days, so the full record of every task is kept here, next to the [implementation checklist](../TODO.md) that links to it.

## What a record contains

Each task gets one folder named after its checklist ID, such as `WEB-05/`. A task split into parts gets one folder per part, such as `REL-01c-part1/`. A check that belongs to no task is named after its subject and date, such as `env-check-2026-12-08/`.

| File | Content |
| --- | --- |
| `README.md` (required) | The task, pull request and commits, date, target and tool versions, a table of results, what was injected or changed for the checks, and the limits |
| Raw logs (`.log`, `.txt`, `.json`) | The output of every check reported in the README, including downloaded CI job logs, kept byte for byte |
| Screenshots (`.png`) | Browser or terminal views of a manual or visual check, one folder per browser engine where several are tested |
| Scripts | Any throwaway script that produced a result, such as a fault-injection runner, so the run can be repeated |

The README says which file shows each result, with relative links. A result that is only described, and not backed by a file, says so.

## Rules

- **Add the record with the task.** The record is added in its own commit, `docs(<task ID>): archive the task evidence`, in the pull request that ticks the task in the checklist, or before it. The checklist entry links to the folder.
- **Keep it lean.** Screenshots are re-encoded as 256-colour PNG, which keeps them readable at about a third of their size. Leave out build outputs, browser bundles, videos, traces and files over 1 MB; name what was left out, and why, in the README.
- **Use portable names.** File and folder names use letters, digits, `-`, `_` and `.` only, so the repository checks out on Windows, macOS and Linux.
- **Keep text exact.** Logs are committed as they were produced, so they can be compared with a later run. `.gitattributes` in this folder stops Git from changing their line endings.
- **No secrets or personal data.** Before committing, search the files for tokens, passwords, keys, e-mail addresses and personal paths. GitHub masks secrets in CI logs as `***`; keep that masking. Paths such as `/home/user` or `/home/runner` belong to the build machines, not to a person. Never record student work or private user data.
- **Records are history.** A record describes the state on its date and is not updated afterwards, except for an archive note at the top. A rerun or a correction gets a new record, or a dated subfolder, that links to the old one.

The records are documentation, licensed under [CC BY-SA 4.0](../LICENSES/CC-BY-SA-4.0.txt) like the rest of this handbook. The scripts in them are code examples, under [MIT-0](../LICENSES/MIT-0.txt).

## Records

| Record | Task | Date | Pull request | Summary |
| --- | --- | --- | --- | --- |
| [WEB-05](WEB-05/README.md) | C17 single-file build and run in the browser IDE | 2026-12-08 | website_ide [#16](https://github.com/Klisson-net/website_ide/pull/16) | Hello world in Chromium, Firefox and WebKit; 152 unit and 45 browser tests; 5 of 5 faults caught; screenshots per engine |
| [WEB-06](WEB-06/README.md) | Worker execution and responsive run state | 2026-12-09 | website_ide [#19](https://github.com/Klisson-net/website_ide/pull/19) | Editor usable during download, compile and run in three engines (longest main-thread pause 142 ms, limit 250 ms); Stop releases the busy worker; 165 unit tests; 7 of 7 faults caught |
| [WEB-07](WEB-07/README.md) | Standard input and bounded, separated output streams | 2026-12-09 | website_ide [#20](https://github.com/Klisson-net/website_ide/pull/20) | Sample reads typed input, stdout and stderr shown apart and live; each stream kept up to 1 MiB; 222 unit tests, 42 of 42 browser tests in CI on Linux (macOS runner unavailable); 10 of 10 faults caught |
| [WEB-08](WEB-08/README.md) | Time, memory and output limits that end a run by themselves | 2026-12-13 | website_ide [#25](https://github.com/Klisson-net/website_ide/pull/25) | In three engines, with the source kept: an infinite loop stopped at 30 s, endless output at 50 MB, `malloc` returning `NULL` at 512 MiB, a slow build at 120 s (defaults raised at the founder's request from 10 s, 10 MB, 256 MiB and 60 s); 309 unit and 84 browser tests; 21 of 21 faults caught; big global arrays build quadratically slowly (WEB-16) |
| [WEB-09](WEB-09/README.md) | WASI capability limits and virtual files | 2026-12-14 | website_ide [#26](https://github.com/Klisson-net/website_ide/pull/26) | In three engines: programs asking for network access or JavaScript functions are refused before they start; a program works in its own in-memory folder, `..` and absolute paths cannot leave it, 64 MiB and 10,000-file limits give `ENOSPC`, 1,024 open files `EMFILE`; 395 unit and 96 browser tests; 18 of 18 faults caught |
| [REL-01b](REL-01b/README.md) | C23 binary and exact-width formatted I/O and `0b` parsing | 2026-12-09 | website_ide [#17](https://github.com/Klisson-net/website_ide/pull/17) | 4 new C23 compatibility units identical to glibc in crosscheck; 11 of 11 observable planted faults caught |
| [REL-01c-part1](REL-01c-part1/README.md) | C23 `<math.h>` exact functions and `<float.h>` macros, first part of REL-01c | 2026-12-09 | website_ide [#18](https://github.com/Klisson-net/website_ide/pull/18) | 4 new units identical to glibc in crosscheck; 13 of 14 planted faults caught, the 14th unobservable on wasm32; a Clang crash reproducer |
| [REL-01c-part2](REL-01c-part2/README.md) | C23 `<math.h>` functions that round a result, their `<tgmath.h>` macros and the version macros, second part of REL-01c | 2026-12-13 | website_ide [#21](https://github.com/Klisson-net/website_ide/pull/21) | 9 new units; 255 684 MPFR cases within bounds and 5 `float` functions right on every argument; 124 of 134 planted faults caught, each miss rare or unobservable; `<math.h>` and `<tgmath.h>` complete but for optional parts |
| [REL-11](REL-11/README.md) | C23 compatibility module as a standalone library, taken by the browser IDE as a pinned package | 2026-12-16 | C23_compat [#1](https://github.com/S-L-A-K-E-R/C23_compat/pull/1), [#2](https://github.com/S-L-A-K-E-R/C23_compat/pull/2); website_ide [#30](https://github.com/Klisson-net/website_ide/pull/30), [#31](https://github.com/Klisson-net/website_ide/pull/31) | Module moved with its 34 commits to `S-L-A-K-E-R/C23_compat`, all MIT-0; CI on every pull request with the pinned toolchain (27 units, 71 labs, 145 of 157 planted faults caught) and natively with musl on 64-bit Arm (25 units, 131 of 143 caught); releases v0.1.0 and v1.0.0 with SHA-256 manifests, packed reproducibly; the browser IDE takes the release by its SHA-512, with an identical overlay at v0.1.0 |
| [REL-12](REL-12/README.md) | Runnable C23 test suite with a lab for each new feature | 2026-12-14 | website_ide [#27](https://github.com/Klisson-net/website_ide/pull/27) | 71 labs, each a strict C23 program with its exact expected output, run in CI; every language feature the pinned Clang supports (41 of 47) and every library item the browser target provides (110 of 145) has a lab, the others listed with the reason; the same output from a plain command line with Wasmtime; 5 of 5 planted faults caught; the pinned Clang crashes on a valid C23 structure copy |
| [F-13](F-13/README.md) | Versioned record envelope, migrations and data inventory | 2026-12-15 | website_ide [#29](https://github.com/Klisson-net/website_ide/pull/29) | `@klisson/storage`: one envelope for every record and exported file; an older record migrates, a migration crashed at each step (also with a torn write) keeps the original, newer records kept byte for byte, unregistered stores refused; 553 unit tests (130 new), 15 of 15 package scenarios in Chromium, Firefox and WebKit; 19 of 19 faults caught |
| [I18N-01](I18N-01/README.md) | Language-readiness rules for every interface | 2026-12-09 | project-info [#26](https://github.com/Klisson-net/project-info/pull/26) | Rules page and I18N tasks; 0 broken links; upstream right-to-left limits confirmed open; audit of the browser IDE with 9 gaps assigned to I18N-03 and I18N-05 |
| [F-08a](F-08a/README.md) | Klisson stays free: pledge, no commercial licence, permissive-first dependencies | 2026-12-09 | project-info [#28](https://github.com/Klisson-net/project-info/pull/28) | Founder decisions recorded; 0 broken links; every shipped component permissive; no outside contributions |
| [env-check-2026-12-08](env-check-2026-12-08/README.md) | None: cloud environment check | 2026-12-08 | None | All website_ide checks pass on `main` at `2597393` in a new cloud setup; Playwright needed a browser-path workaround |
| [CORE-04](CORE-04/README.md) | Source ranges for compiler diagnostics | 2026-12-17 | website_ide [#32](https://github.com/Klisson-net/website_ide/pull/32) | Errors in a C file and UTF-8 header mapped in three engines, 49 focused tests and eight deliberate faults |
| [F-14a](F-14a/README.md) | Shared commands and Run and Stop shortcuts | 2026-12-17 | website_ide [#33](https://github.com/Klisson-net/website_ide/pull/33) | Three keyboard layouts replayed in three engines, 24 browser checks and seven deliberate faults. Persistence awaits IDE-17. |
