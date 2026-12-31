# Review of the ChatGPT pull requests (13 Dec 2026)

> **Archived** on 2026-12-31 from the project's working files, unchanged apart from this note. Afterwards, website_ide [#22](https://github.com/Klisson-net/website_ide/pull/22) and [#24](https://github.com/Klisson-net/website_ide/pull/24) were merged on 13 December 2026; [#23](https://github.com/Klisson-net/website_ide/pull/23) and project-info [#32](https://github.com/Klisson-net/project-info/pull/32) were closed without merging, on 14 and 16 December. The logs are in [logs/](logs/).

Read-only review. Nothing was approved, commented or pushed.

| PR | Verdict |
| --- | --- |
| website_ide #22 Unicode pair fix (WEB-07) | Merge as is |
| website_ide #24 output flood speed-up (WEB-07) | Merge, small notes |
| website_ide #23 Signal sweep study (IDE-01) | Do not merge into main as is |
| project-info #32 companion pilot (AI-01) + study evidence | Needs fixes / decision |

Setup: Linux x86-64 cloud container, Node 26.14.0, pnpm 12.26.0, Playwright 1.65.2 engines.
- Each branch: format:check, lint, typecheck, test, build all exit 0 (logs/<pr>-*.log). Tests: #22 223, #23 226, #24 227, #22+#24 merged 228.
- #22 regression test run against main's code: fails (1 of 23), passes with the fix.
- #22+#24 merged locally (`combo`): responsive, run and streams e2e in Chromium, Firefox, WebKit: 39/39 passed; flood pause 47 / 14 / 7 ms (limit 250).
- #23 studio build: ok (logs/pr23-studio-build.log).
- project-info #32: `node examples/companion-choice.ts` prints PASS; relative links OK; merges cleanly with main.
