# REL-11, part 2: the checks with a native musl target

Work of 15 December 2026, evening and night. REL-11 asks that CI run every unit's checks "against the pinned wasi-libc toolchain AND a native musl target (for example Alpine)". These are the runs behind the second C23_compat pull request (the commits from `395f12d` "check the units with a native musl compiler" to the docs and version 1.0.0 commits) and behind its CONFORMANCE.md section "With musl".

## Setup

- Docker 28 in the Claude cloud container (x86-64, 4 cores). The 64-bit Arm containers ran under QEMU's user-mode emulation (`qemu-user-static`, registered with binfmt_misc), about 20 times slower than a real Arm computer. CI runs the same container natively on GitHub's `ubuntu-24.04-arm` runner; that run happens on the pull request itself.
- The musl image is `.github/musl.Dockerfile` of the branch (copy in `images/musl.Dockerfile`): Alpine Linux 3.25, pinned by digest, with the packages of 15 December 2026: musl 1.2.6-r7, clang21 21.1.8-r3, binutils, GCC 15.2.0's runtime files, MPFR 4.2.2 with gmp-dev, Node.js 26. Here it also needed the cloud proxy's certificate authority to download packages (`images/musl-local-with-proxy-ca.Dockerfile`); that addition is not in the repository.
- glibc's outputs for the cross-check came from Ubuntu 24.04 for 64-bit Arm with Clang 18.1.3 and glibc 2.39, as on CI's Arm runner (`images/glibc-arm64-local.Dockerfile`, with the official Node.js 26.14.0 build for arm64 mounted into it).
- The pinned toolchain runs (wasm32-wasip1) used `@yowasp/clang` 21.1.4-3, Node.js 26.14.0 and pnpm 12.26.0 on the container itself, with Clang 18.1.3, glibc 2.39 and MPFR 4.2.1 as the native reference.

## Results

| Command, aarch64-linux-musl | Result |
| --- | --- |
| `check` | Passes with the CI image: 25 units in C23 and C2y, 103 of 145 items provided with the overlay (`check/check-aarch64-musl-ci-image.log`, 1654 s emulated). |
| `crosscheck` | Passes: 16 units print the same as glibc's saved outputs, in C23 and C2y; 9 have no second library (`crosscheck/crosscheck-aarch64-musl.log`). |
| `accuracy` | Passes: 255 684 cases against MPFR 4.2.2, the same largest errors and correctly rounded counts as with the pinned toolchain (`accuracy/accuracy-aarch64-musl.log`). |
| `faults` | 143 faults in 25 units: 130 caught, 12 missed as recorded, and `free_sized`'s not caught under emulation, which ignores the memory ceiling; natively, on x86-64 musl, check B catches it (`memory-ceiling/faults-free_sized-x86_64-musl.log`). Details in `faults/README.md`. |

**Then natively, on GitHub's `ubuntu-24.04-arm` runner**, the musl job of the second pull request's CI (commit `b3e3a72`, `ci-runner/musl-job-pr2-b3e3a72.log`): `check` passes in 42 s (103 of 145 items), `crosscheck` and `accuracy` pass (the 72 accuracy lines identical to the emulated run's), and `faults` gives 143 planted, **131 caught**, 12 missed as recorded, in 269 s: `free_sized`'s fault is caught by B, as the memory ceiling applies there. The same package versions as the emulated runs (musl 1.2.6-r7, clang21 21.1.8-r3, MPFR 4.2.2).

With the pinned toolchain, a fresh clone of an earlier state of the branch (`6e20b5c`) passed every CI command: 60 tests, `check` (244 s), 71 labs, `crosscheck`, `accuracy`, `pack:release 1.0.0`, and `faults`, 157 planted, 145 caught and 12 missed as recorded (`wasm-fresh-clone-6e20b5c/`). The later commits changed notes and documentation only; the one note that can change a verdict, `math-narrowing`'s `ffma` fault missed on musl only, was checked with `pnpm faults math-narrowing` (see `faults/README.md`).

## Folders

| Folder | What it holds |
| --- | --- |
| `first-runs/` | The first full `check` on arm64 musl, before the fixes: 19 failures (units' tests relying on wasm32's headers and sizes, `stdbit`, `stdint-widths`, the asm checks), 1268 s. The x86-64 musl runs (gzipped): the math units fail on the 80-bit `long double`, which is why the scripts refuse x86-64. `unit-tests-aarch64-after-fixes.log`: each unit's test after the fixes. |
| `check/` | `check` on arm64 musl, passing, with the first image (1327 s) and with the CI image (1654 s). `check-wasm32-with-markdown.log`: the pinned-toolchain check that regenerated INVENTORY.md with its new section "With musl" (`INVENTORY-generated.md`, identical to the committed file). |
| `crosscheck/` | `save-native-glibc-arm64.log` and `glibc-outputs-arm64.tar.gz`: glibc's outputs, saved on Ubuntu arm64 with `crosscheck --save-native`. The musl cross-check before the `llogb` change (fails: glibc's `FP_LLOGB0` is `-LONG_MAX` on 64-bit Arm, musl's `LONG_MIN`; both follow C23's rule) and after it (passes). |
| `accuracy/` | `accuracy` on arm64 musl, passing, and the first attempt, which failed because Alpine's `mpfr-dev` does not pull in GMP's headers (`gmp-dev` is now in the Dockerfile). |
| `faults/` | The planted faults on arm64 musl, in three runs: see its README. |
| `ci-runner/` | The musl job's log from GitHub's arm64 runner, the first native run (pull request 2 of C23_compat). |
| `memory-ceiling/` | Why native programs get a 512 MiB address-space ceiling. `demo.log`: `free_sized`'s test built natively with the unit's code (`ok.c`) and with the planted leak (`leak.c`), with and without the limit: only the limit makes the leak fail ("allocation failed in round 202"). `faults-free_sized-x86_64-musl.log`: the planted fault caught by B natively on x86-64 musl (a scratch copy that accepted the 80-bit `long double` for that run only; `free_sized` uses none). `check-x86_64-musl-with-ceiling.log`: `check` on x86-64 musl with the ceiling; its 19 failures all come from the 80-bit `long double`, none from the limit. |
| `expected-outputs/` | The output of the four tests that print sizes on aarch64-linux-musl, committed as `test.expected.aarch64-linux-musl.txt`. |
| `wasm-fresh-clone-6e20b5c/` | Every CI command from a fresh clone with the pinned toolchain, with `summary.txt` and `env.txt`; `git status` stayed clean. |
| `images/` | The Dockerfiles and image build logs. |
| `scripts/` | Helper scripts: the Docker runner, the fresh-clone runner, the commit helper and its file list, the 1.0.0 edits, and small scripts used to look at one unit's outputs. |

## Limits

- The local Arm runs were emulated. QEMU's user mode ignores `setrlimit(RLIMIT_AS)`, so the emulated `faults` run cannot see `free_sized`'s planted leak; CI's Arm runner applies the limit, and caught it.
- The Alpine packages are those of 15 December 2026; an update can change a result, as the README's "Other C libraries" says.
- Most of it was recorded before anything was pushed; `ci-runner/` comes from the second pull request's CI.
