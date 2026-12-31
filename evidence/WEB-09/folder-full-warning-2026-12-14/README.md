# WEB-09 follow-up: warning when the temporary folder is full

> **Archived** on 2026-12-31 from the project's working files, which had no README: this page was written then, from the pull request's description and the files here. The logs are unchanged; the CI logs were renamed after their job. The screenshots were re-encoded as 256-colour PNG (0.8 MB instead of 3.3 MB). Merged on 2026-12-16 by rebase as website_ide [`5fe2781`](https://github.com/Klisson-net/website_ide/commit/5fe2781574157abdd805597edf441583fd7171c7d0b28b0ab65826d299934355); `32eb37f` below is its branch commit.

Follow-up to [WEB-09](../README.md), asked for by the founder on 14 December 2026: when a program reaches the limit of its temporary folder (64 MiB of files, or 10,000 files and folders), the browser IDE shows a warning of its own. The next step is [raising the room once](../raise-room-once-2026-12-17/README.md).

- Pull request: website_ide [#28](https://github.com/Klisson-net/website_ide/pull/28), first commit, `32eb37f`.
- Recorded 14 December 2026 on Linux x86-64: Chromium 159.0.8154.6, Firefox 159.0, WebKit 27.2.

| Check | Result | File |
| --- | --- | --- |
| Format, lint, types | pass | [static-checks.log](logs/static-checks.log) |
| Production build | pass | [build.log](logs/build.log) |
| Unit tests | 417 of 417 | [unit-tests.log](logs/unit-tests.log) |
| `capabilities.e2e.ts` in three engines | 15 of 15 | [e2e-capabilities.log](logs/e2e-capabilities.log) |
| CI on `32eb37f`, unit tests | 417 of 417 | [format-lint-unit.log](ci/format-lint-unit.log) |
| CI on `32eb37f`, browsers on Linux | toolchain 30 of 30, IDE 69 of 69 | [typecheck-build-browser-linux.log](ci/typecheck-build-browser-linux.log) |
| CI on `32eb37f`, WebKit on macOS 26 | toolchain 10 of 10, IDE 23 of 23 | [webkit-macos.log](ci/webkit-macos.log) |

## Screenshots

[`screenshots/`](screenshots/) has `<scenario>-<engine>-<light or dark>.png`, taken by [take-screenshots.mjs](screenshots/take-screenshots.mjs) on the built IDE. [screens.json](screenshots/screens.json) has each status, warning and output.

| Scenario | What it shows |
| --- | --- |
| `file-limit` ([example](screenshots/file-limit-chromium-light.png)) | A program writes until the 64 MiB limit: "wrote 67108864 bytes, then: No space left on device", with the warning |
| `many-files` ([example](screenshots/many-files-chromium-light.png)) | A program creates files until the count limit: "made 10000 files, then: No space left on device". The page lists the first 100 files and counts the rest |

What was injected: only the C programs typed into the editor.

## Limits

Playwright's engine builds, not branded browsers. No deliberate faults were planted for this follow-up. The IDE does not count how often the limit is reached: it sends no reports by design.
