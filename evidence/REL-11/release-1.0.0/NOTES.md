The checks now also run with musl, natively, on every pull request. With the planted-fault suite of 0.1.0, this is what [Releases](https://github.com/S-L-A-K-E-R/C23_compat/blob/v1.0.0/README.md#releases) asked of 1.0.0, and it completes this repository's part of REL-11.

- **musl target.** `C23_COMPAT_TARGET=native` builds and checks the overlay with the computer's Clang and musl. CI runs `check`, `crosscheck`, `accuracy` and `faults` with musl 1.2.6 and Clang 21 on Alpine Linux 3.25 for 64-bit Arm ([Other C libraries](https://github.com/S-L-A-K-E-R/C23_compat/blob/v1.0.0/README.md#other-c-libraries)). The overlay for musl leaves out `tgmath-bit-precise` and `tgmath-conj-real`, whose items musl's own `<tgmath.h>` provides, and [INVENTORY.md](https://github.com/S-L-A-K-E-R/C23_compat/blob/v1.0.0/INVENTORY.md#with-musl) lists the 9 items whose status differs with musl.
- **Fixes the musl run found.** `stdint-widths` takes the widths of `int_fast16_t` and `int_fast32_t` from the C library's limits, instead of wasm32's 16 and 32 bits. `call_once` is defined for `wasm32-wasip1` only, so that elsewhere the C library's own, safe for threads, is used. `stdbit` no longer needs the C23 macros of `<limits.h>`. Several tests no longer rely on wasm32's headers and sizes.
- **Checks.** A test can have an expected output for one target, a planted fault can be missed on one target only, the cross-check can compare with outputs saved on another computer, and native programs get a 512 MiB memory ceiling, as WebAssembly programs have 64 MiB. The units list 157 planted faults.
- **The same compiler and units as 0.1.0**, for `@yowasp/clang` 21.1.4-3. The overlay's library is byte for byte the same; the `call_once` and `stdint-widths` headers change, but not what they define for `wasm32-wasip1`, so the manifest's hashes of those two files change.

## Files

- `c23-compat-1.0.0.tgz`: the package. Its `dist/c23-compat/` folder is the overlay, built with @yowasp/clang 21.1.4-3 (`clang version 21.1.4 (https://github.com/YoWASP/llvm-project c37f6c36d202f1454181a98a68fda9fb44b45671)`) for the target wasm32-wasip1 and the standards c23 and c2y.
- `c23-compat-1.0.0.manifest.json`: the package's `dist/manifest.json`, with the SHA-256 of each of the 42 overlay files.
- `SHA256SUMS`: the SHA-256 of both files. After downloading them, `sha256sum -c SHA256SUMS` checks them.

[Using it](https://github.com/S-L-A-K-E-R/C23_compat#using-it) explains how to install the package or use the overlay from a plain Clang command line.

