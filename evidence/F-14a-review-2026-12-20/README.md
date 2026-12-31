# Review of website_ide PR #33 (F-14a), 20 Dec 2026

> **Archived** on 2026-12-31 from the project's working files, unchanged apart from this note. A reading review, with no logs. [PR #33](https://github.com/Klisson-net/website_ide/pull/33) was closed without merging on 2026-12-31, together with [#32](https://github.com/Klisson-net/website_ide/pull/32) (CORE-04) and [#34](https://github.com/Klisson-net/website_ide/pull/34) (IDE-10), when Klisson was continued as Clover Notebook. Their own test records were never merged here; they are kept in the closed project-info [#44](https://github.com/Klisson-net/project-info/pull/44).

Reviewed by reading commit aab4281 (branch codex/f-14a-workspace-commands, stacked on #32).
Not re-run locally: the PR reports CI green (598/598 unit tests, 24/24 command and capability browser tests in three engines).

## Verdict

A sound first brick of F-14. No blocker found: fine to merge after #32, as the PR says. Not approved on GitHub (review only).

What it already does well:
- Run, Stop and the three folder-room buttons go through one registry with stable IDs (`klisson.run`, `klisson.stop`, `klisson.folder.*`).
- Buttons and keyboard share the same availability check; `aria-keyshortcuts` and a visible hint on the buttons.
- Defaults use Enter only (Ctrl/Cmd+Enter run, Ctrl/Cmd+Shift+Enter stop), so they work on US, AZERTY and QWERTZ.
- Composition, key repeat, AltGr and already-handled keys are ignored.
- A lint rule rejects raw buttons, `role="button"` and `onClick` outside the command button.

## What F-14 still needs (an F-14b on top of #33)

1. **Conflicts throw.** A duplicate shortcut raises `ShortcutConflict` while the workspace renders. Once IDE-17 loads saved overrides, one bad saved shortcut would break the whole page. The registry should report the conflict and keep working.
2. **Overrides are not storable yet.** One shortcut per command, kept in memory; no stored format, no handling of a saved shortcut for a command that no longer exists. F-14 asks for them to be persisted through IDE-17: a versioned record kind with `@klisson/storage` (F-13) would let IDE-17 just save it.
3. **Layout risks in the grammar.** Digits 0-9 are allowed, but on AZERTY Ctrl+1 cannot be pressed without Shift. Letters are matched by `event.key` only, so Ctrl+S never matches on a Russian or Greek layout (no `event.code` fallback).
4. **Layout test outside CI.** The AZERTY/QWERTZ replay is an evidence script, not part of `pnpm test:e2e`; F-14 asks for it in the browser tests.
5. **Registry rebuilt on every render**, with definitions inline in the workspace. A command palette, menus and the desktop menu bar need one registry that lives outside a component.
6. **Bypass check is partial.** The lint rule does not see `onKeyDown`, `addEventListener` or other roles such as `menuitem`.
7. Small: the key names on the hints ("Ctrl", "⌘") are written in code rather than in the message catalogue.
