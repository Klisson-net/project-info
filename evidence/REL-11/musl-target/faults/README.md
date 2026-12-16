# Planted faults on aarch64-linux-musl

`node scripts/faults.ts --native-outputs /out/glibc-outputs [units] [--shard i/n]`, run with `C23_COMPAT_TARGET=native C23_COMPAT_CC=clang-21 KLISSON_NATIVE_CC=clang-21` in the CI image (Alpine 3.25, musl 1.2.6-r7, Clang 21.1.8), emulated arm64 under QEMU on the x86-64 cloud container, with glibc's outputs saved on Ubuntu 24.04 arm64. Each fault takes about two minutes under emulation, so the 143 faults ran in parallel containers, over three runs:

| Logs | What ran | Why |
| --- | --- | --- |
| `run7-worker1..3.log` | The whole suite in three shards (`--shard 1/3` to `3/3`). 99 faults were done when the local Docker service reached its two-hour limit and stopped the containers. | First full run. It found the `math-narrowing` fault that trusts `fma` not caught on musl (FAIL in worker 3), which then got its musl-only note, and `free_sized`'s fault not caught under emulation (FAIL in worker 1). |
| `run8-containerA..D.log` | The units the first run had not reached, in four containers (B: `math-version` to `stdbit`; C: `stdint-widths` to `timespec_getres`), and `math-narrowing` again with its note (D: 7 caught, 2 missed as recorded). Container A (`tgmath-c23`) had 11 of 16 faults done when a restart of the cloud machine stopped it. | Finish the suite. |
| `run9-tgmath-c23-shard1..4.log` | All 16 faults of `tgmath-c23`, in four shards. | Replace the cut run8 A. |

## Result

Counted once per fault: run7 without `math-narrowing` and `math-version` (both run again in full later), run8 B, C and D, and run9.

**143 faults in the 25 units of the musl overlay: 130 caught, 12 missed as recorded, 1 not caught (`free_sized`).**

- Missed as recorded (12): `memccpy` declared without `restrict` (no program can see it); nine of the ten faults that REL-13 tracks (six in `math-exp-log-pow`, two in `math-pi`, `ffma` without its last error term); `call_once` running the function on every call (musl defines `call_once` itself, so the unit's definition is not compiled there); `ffma` trusting the C library's `fma` when the product underflows (musl's `fma` on 64-bit Arm is the processor's, which keeps the sign of the zero result, so no result changes).
- The tenth REL-13 fault, `llogb(±∞)` falling through to `ilogb`, is caught on musl (`math-ieee-bits`, 7 of 7), since `long` has 64 bits there; its note now says it is missed on wasm32-wasip1 only.
- Not caught: `free_sized` that does not free. Its test only fails when a program's memory is limited; native programs get a 512 MiB ceiling (`ulimit -v`), which QEMU's user mode ignores. Natively, on x86-64 musl, B catches it (`../memory-ceiling/faults-free_sized-x86_64-musl.log`). On CI's arm64 runner, with no emulator, the ceiling applies.

## Pinned toolchain, final branch

With the pinned toolchain (wasm32-wasip1), see `../wasm-fresh-clone-6e20b5c/` (157 faults, 145 caught, 12 missed as recorded) and the fresh-clone run of the final branch, `../wasm-fresh-clone-final/`.
