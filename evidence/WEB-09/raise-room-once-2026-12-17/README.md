# WEB-09 follow-up: raising the temporary folder's room once

> **Archived** on 2026-12-31 from the project's working files, which had no README: this page was written then, from the pull request's description and the files here. The logs are unchanged; the CI logs were renamed after their job. The screenshots were re-encoded as 256-colour PNG (1.2 MB instead of 3.4 MB). Merged on 2026-12-16 (UTC) by rebase as website_ide [`99baeff`](https://github.com/Klisson-net/website_ide/commit/99baeff573039c5e69d77c11bad11ef07d0a29ea886828563c255c53f154868a); `e095b6d` below is its branch commit.

Follow-up to [the folder-full warning](../folder-full-warning-2026-12-14/README.md) of [WEB-09](../README.md), asked for by the founder on 17 December 2026 (Paris time): the warning offers, after a confirmation, to raise the limits to 256 MiB and 40,000 files and folders, once, until the page is closed or reloaded.

- Pull request: website_ide [#28](https://github.com/Klisson-net/website_ide/pull/28), second commit, `e095b6d`.
- Recorded 16 December 2026 (UTC) on Linux x86-64: Chromium 159, Firefox 159, WebKit 27.2.

| Check | Result | File |
| --- | --- | --- |
| Format, lint, types | pass | [static-checks.log](logs/static-checks.log) |
| Production build | pass | [build.log](logs/build.log) |
| Unit tests | 423 of 423 | [unit-tests.log](logs/unit-tests.log) |
| `capabilities.e2e.ts` in three engines | 18 of 18, with the offer, Cancel, the confirmation, a run that writes 256 MiB, and the defaults again after a reload | [e2e-capabilities.log](logs/e2e-capabilities.log) |
| CI on `e095b6d` merged with `main`, unit tests | 531 of 531 (more than locally: `main` had gained tests) | [format-lint-unit.log](ci/format-lint-unit.log) |
| CI on `e095b6d`, browsers on Linux | toolchain 30 of 30, IDE 72 of 72 | [typecheck-build-browser-linux.log](ci/typecheck-build-browser-linux.log) |
| CI on `e095b6d`, WebKit on macOS 26 | toolchain 10 of 10, IDE 24 of 24 | [webkit-macos.log](ci/webkit-macos.log) |

## Screenshots

[`screenshots/`](screenshots/) has `<step>-<engine>-<light or dark>.png`, taken by [take-screenshots.mjs](screenshots/take-screenshots.mjs) on the built IDE.

| Step | What it shows |
| --- | --- |
| [`1-offer`](screenshots/1-offer-chromium-light.png) | The warning at the default limit, with the button that offers more room |
| [`2-question`](screenshots/2-question-chromium-light.png) | The confirming question |
| [`3-done`](screenshots/3-done-chromium-light.png) | The confirmation that later runs get the raised limits |
| [`4-spent`](screenshots/4-spent-chromium-light.png) | The raised limit reached: it cannot be raised again |

What was injected: only the C program typed into the editor.

## Limits

Playwright's engine builds, not branded browsers. No deliberate faults were planted for this follow-up. The warning's desktop link stayed hidden, because Klisson had no desktop download.
