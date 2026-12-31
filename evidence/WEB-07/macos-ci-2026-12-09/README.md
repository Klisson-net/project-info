# WEB-07: WebKit on macOS, run after the merge

> **Archived** on 2026-12-31 from the project's working files.

The [WEB-07 record](../README.md) says that GitHub never ran the WebKit-on-macOS check: that is right for the pull request, whose two attempts found no macOS runner. The check did run on `main` just after the merge, on 9 December 2026 from 18:54 to 18:57 UTC, at website_ide [`74994db`](https://github.com/Klisson-net/website_ide/commit/74994db9d55fcc3008beeab23650a94aa34b9985f6f036e94c1a98d2be5a48e5).

| Check | Result | File |
| --- | --- | --- |
| Toolchain browser tests, WebKit on macOS 26 (arm64) | 10 of 10 | [webkit-macos.log](webkit-macos.log) |
| IDE browser tests, WebKit on macOS 26 (arm64) | 14 of 14, including the WEB-07 stream tests | [webkit-macos.log](webkit-macos.log) |
