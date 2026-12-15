# Security and engineering quality

**Direction.** Professional TypeScript and Rust engineering and maintained toolchains are requirements from the first implementation. **Proposal.** The controls below are acceptance criteria for future releases. Security claims should identify the exact build, host, capabilities and tests that support them.

## Protect the user's machine and work

Klisson handles untrusted source programs, notebook documents, exercise packs and extension packages. The editor decides which files, inputs and runtime capabilities to provide. A normal browser run should keep source and program input on the device.

| Boundary | Design to implement | Evidence to collect |
| --- | --- | --- |
| Browser compiler and runner | Keep work off the UI thread. Give the guest only the required WASI imports and a disposable virtual directory. Bound compile time, runtime, memory, output and file growth separately. Enforce cancellation from outside the worker. | Stop a long build and a long run. Verify bounded output, a responsive editor, isolated files and a usable next run. |
| Web UI and document rendering | Render program output as text. Sanitize notebook Markdown, use a restrictive Content Security Policy and gate imported resources. Keep host APIs, account data and live folder handles outside the guest. | Import a notebook containing markup. It opens for reading, runs only after a user action, and only approved resources load. |
| Desktop host | Scope IPC commands to selected folders and operations, validate paths after resolution, and account for symlinks. Keep the native compiler and run controls restricted to a deliberately trusted project. | A sandboxed run can read only mounted input. A native run identifies its permission level. Revoking folder access prevents future writes and preserves the edit. |
| Extensions | Prototype versioned manifests with declared capabilities. Evaluate isolated Wasm extensions first. Show the user which project resources an extension requests and make grants revocable. | A sample extension with no filesystem capability cannot access project files. Revoking or disabling it leaves the workspace usable. |
| Distribution and updates | Pin tools, verify digests against a trusted release manifest and authenticate the manifest and desktop updates. Keep release credentials apart from builds of contributor changes. Stage complete bundles before activation. | A corrupted bundle is rejected. An interrupted update recovers to a known-compatible, permitted version. Publish component versions, notices and fixes with the release. |

A browser worker keeps the UI responsive. The guest's actual authority comes from its host imports and the browser origin's privileges. A Wasm linear-memory cap covers guest memory only. Measure and bound the compiler, host buffers and virtual files separately. Assess stricter origin separation before the runner shares a site with any authenticated service. [WebAssembly security](https://webassembly.org/docs/security/) · [Tauri capabilities](https://v2.tauri.app/security/capabilities/) · [OWASP web frontend guidance](https://cheatsheetseries.owasp.org/cheatsheets/Web_Frontend_Security_Cheat_Sheet.html)

## Minimal threat model

**Proposal, 2026-12-07 (F-10).** This model covers the first release: the browser IDE compiling and running programs on the learner's device, served as static files, with no accounts. The desktop host and extensions come later and are listed for completeness. A mitigation counts as done only when its task is ticked in the [checklist](../TODO.md) with evidence.

**What to protect.** The learner's source, drafts, program input and progress; the device and the browser's other data; folders the learner opens; the integrity of the toolchain that Klisson serves; release signing keys; and trust in the Klisson web address.

**Where untrusted input comes from.** A project, notebook or exercise pack shared by a classmate or downloaded from a forum; a learner's own program, which can loop forever or allocate without limit by mistake; a program written to escape on purpose; a tampered file on the hosting service or a mirror; a compromised dependency or upstream toolchain; and, later, a third-party extension.

**Out of scope.** A compromised operating system or browser, physical access to the device, and hosted execution or account data, which do not exist in the first release. A browser engine bug that lets Wasm escape its sandbox is handled by supporting only current browsers ([First targets](architecture.md#first-targets)).

| Boundary | What crosses it | Main threats | Mitigations | Tasks |
| --- | --- | --- | --- | --- |
| Source to compiler | Project files, headers and the language profile | `..` or absolute paths in file names and `#include`; inputs that exhaust compiler time or memory; compiler options smuggled in through a project file, such as plugins, response files or output paths | The compiler sees only a captured snapshot and the pinned sysroot in a virtual filesystem with normalized paths. Options come from the profile model; a project cannot pass raw options. Compile time and memory are bounded, and Stop terminates the worker from outside. | CORE-02, CORE-03, CORE-08, WEB-06, WEB-08 |
| Compiler to guest program | The compiled Wasm module, its input and its virtual files | Host access through unexpected imports; reading other files; endless loops, memory growth and output floods | Check the module's imports before instantiation and reject anything beyond the allowed WASI functions. Mount only a disposable directory with the project's input files. No network. Separate limits for time, memory, output and file growth, enforced outside the guest. | WEB-07, WEB-08, WEB-09, WEB-12 |
| Program output to the interface | Standard output and error, exit status and compiler diagnostics | Markup or terminal escape sequences that inject content, open links or write the clipboard; output that freezes the page; diagnostics that point outside the project | Show output as text. Turn off terminal features that act outside the terminal unless the user acts. Bound buffers. Map diagnostics only to files in the snapshot. | CORE-04, CORE-05, IDE-10, IDE-20 |
| Imports | Project archives, `.ccnb` notebooks, exercise packs and folders opened through the browser | Archive bombs, path traversal, links, oversized or too many files; malformed or future schema versions; script or remote resources in notebook text; code that runs on open | Validate the schema, with limits on size, file count and depth, before anything is stored. Normalize paths. Keep unknown versions' bytes unchanged and report them. Sanitize Markdown and block remote resources by default. Never run on open. | CORE-08, IDE-14, IDE-15, NB-01, NB-10, AC-01, REL-04 |
| Storage | Drafts, settings and progress in OPFS and IndexedDB; cached toolchain files | Loss through quota limits, eviction or an interrupted write; one tab overwriting another; a corrupted cache; any script injected into the IDE page reading every draft | Keep user data apart from caches. Use transactional saves with a recovery copy. Verify cached toolchain files on load. Offer export when storage fails. Load no third-party script on the IDE pages, and set a restrictive Content Security Policy. | IDE-11, IDE-12, IDE-13, IDE-16, IDE-21, WEB-04 |
| Toolchain download and updates | Compiler, linker, sysroot and their manifest; desktop updates later | A tampered or mixed-version bundle; a rollback to a vulnerable bundle; an interrupted update | Pin versions. Check each file against SHA-256 digests in a manifest shipped with the application build, before activation. Stage the complete bundle and keep the last usable one. Authenticate desktop updates. | WEB-02, WEB-03, WEB-04, WEB-15, DESK-10 |
| Build and release | Dependencies, CI actions, contributor changes and signing keys | A malicious or vulnerable dependency; a compromised CI action; a pull request that reaches release credentials | Commit lockfiles and pin CI actions by commit. Review dependencies and advisories. Keep signing keys in a protected release workflow that pull requests cannot run. | F-05, F-07, F-09, REL-10 |
| Web origin | The IDE page and its cross-origin isolation headers | Another site framing or reading the IDE; shared memory timers once the page is cross-origin isolated; a future signed-in service sharing the origin | Send COOP, COEP and frame-ancestors headers. Serve the IDE from an origin that holds no account cookies. Load video and other third-party media on separate pages with consent. | WEB-14, WEB-15, SITE-04, SITE-06 |
| Desktop host (later) | IPC commands, selected folders and native toolchains | Commands reaching unselected folders; symlink escapes; imported projects that run native code or scripts | See the desktop host row in the first table: scoped commands, paths validated after resolution, sandboxed runs by default and an explicit trusted native mode. | DESK-02, DESK-03, DESK-04, DESK-07, DESK-08 |
| Extensions (later) | Extension packages and the capabilities they request | Reading project files without permission; a closed extension bundled with Klisson code | Declared, revocable capabilities and isolated Wasm extensions first. | LATER-03 |

**Test that would disprove the model.** REL-04 runs hostile fixtures against each first-release row, such as a path-traversal project, a program importing an unlisted function, an output flood with escape sequences, an archive bomb, a corrupted cached file and a tampered manifest. Any fixture that gets past its mitigation shows a gap to record here.

## Web and Rust implementation and maintenance

- Use TypeScript strict mode, checked runtime schemas for untrusted inputs and worker/IPC boundaries, pinned pnpm dependencies and a committed lockfile. Run type checking, formatting/linting, unit tests (Vitest candidate) and browser end-to-end tests (Playwright candidate), including actual production builds. Keep browser secrets out of client bundles and review dependencies and advisories.

- Prefer maintained dependencies in each applicable ecosystem. For a substantial dependency, record what it provides, the alternatives considered, its licence, update source and test coverage. Compilers, platform webviews and accessibility-capable editors are sensible places to evaluate that trade-off.
- Keep workarounds for upstream gaps removable, and review them on a schedule. The browser C23 library compatibility module (REL-01a) is checked against musl and wasi-libc every three months; each check is logged with the next due date in its [upstream log](https://github.com/S-L-A-K-E-R/C23_compat/blob/main/UPSTREAM.md). After 20 checks (about five years), the routine stops and the approach returns to the owner for a decision. Since REL-11 the module is a standalone library for other projects, [S-L-A-K-E-R/C23_compat](https://github.com/S-L-A-K-E-R/C23_compat), tested in CI against wasi-libc and musl, and the browser IDE takes a pinned release of it; the log moved with it.
- Pin a supported stable Rust release in `rust-toolchain.toml`, declare the minimum supported Rust version where relevant and commit the application `Cargo.lock`. Update through reviewed changes that run the target matrix. Track LLVM, sysroots and web dependencies as well as Cargo packages. [Rust toolchain overrides](https://rust-lang.github.io/rustup/overrides.html) · [Cargo lockfiles](https://doc.rust-lang.org/cargo/guide/cargo-toml-vs-cargo-lock.html)
- Use safe Rust by default. Keep necessary `unsafe` or FFI in small modules with documented safety invariants and focused tests. Bound parsing and allocations. Handle recoverable errors explicitly and give users a way to export an unsaved edit.
- Watch upstream security advisories, including RustSec. Triage affected targets, test a fix and publish the affected and fixed versions. If a pinned runtime becomes unsafe to offer, retain access to project source and explain how to choose a supported profile. [RustSec Advisory Database](https://rustsec.org/)

## Review a candidate release

| Area | Acceptance evidence |
| --- | --- |
| Web and integration | Run the documented pnpm typecheck, lint, test, production build and browser end-to-end checks; record browser versions and results. |
| Rust and integration (when present) | Run `cargo fmt --all -- --check`, `cargo clippy --workspace --all-targets --locked -- -D warnings` and `cargo test --workspace --locked` in the applicable implementation workspace. Build the actual Wasm and native targets with their supported features. |
| C/C++ profiles | Compile, link and execute programs on each advertised profile. Include a multi-file case, standard-library use and a diagnostic tied to the correct editor line. Document gaps with the compiler version. |
| Persistence | Round-trip an export, load the previous supported format, simulate an interrupted write and keep both copies of concurrent edits. Check a fresh browser profile and a desktop project folder. |
| Notebook and Academy | Check out-of-order cells, failure recovery and a clean run in page order. Reproduce the same assigned exercise bytes and reference answer on both clients. |
| Classroom usability | Measure first download and warm runs on named hardware and browsers. Complete the essential workflow with a keyboard, both themes, reduced motion and a screen reader. |

These are checks for implementation repositories as they appear. A documentation change here can be verified by following the links, validating the examples and checking the stated source.

## Optional Academy assistance

Treat model input and output as untrusted. Enforce scope, consent, source revisions, approved hints, resource limits and the no-solution policy outside the model. Keep learner code local by default, avoid exposing answer keys, verify model downloads and disable inference when assistance is off. Require adversarial, bilingual pedagogical, privacy and performance checks before release. [Companion release evidence](academy/companion.md#guardrails-and-release-evidence)

## If accounts or hosted services are proposed

Map which source files, progress records and identifiers leave the device and for what purpose. Design authorization for each project, private storage, transport security, account recovery, retention, deletion and export before enabling uploads. Keep diagnostics free of source text and personal data by default. Hosted execution would introduce a separate service for running untrusted programs and would need its own isolation, resource and abuse review.

[Execution and storage](architecture.md) · [Roadmap](roadmap.md)
