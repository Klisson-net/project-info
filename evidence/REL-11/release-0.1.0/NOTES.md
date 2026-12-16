The first release from this repository. The module and its history come from `packages/c23-compat` of Klisson's browser IDE ([Klisson-net/website_ide](https://github.com/Klisson-net/website_ide) at `dd9621f`), where it was written from 7 to 14 December 2026.

- **27 units** for the C library of `@yowasp/clang` 21.1.4-3 (wasi-libc `93bd1f60`, target `wasm32-wasip1`): `<stdbit.h>`, `memset_explicit`, `memccpy` and `strndup`, `free_sized`, `memalignment`, `strfromd` and its relatives, `call_once`, `timegm` and the `_r` time functions, `timespec_getres`, the `<stdint.h>` widths, `0b` in `strtol` and its relatives, `%b`, `%wN` and `%wfN` in the `printf` and `scanf` families, the `PRIb` and `SCNb` macros, and every C23 addition to `<math.h>`, `<float.h>` and `<tgmath.h>` but the optional ones. With the overlay, 110 of the 145 C23 library items that [INVENTORY.md](https://github.com/S-L-A-K-E-R/C23_compat/blob/v0.1.0/INVENTORY.md) tracks are provided, against 11 without it.
- **71 C23 labs**, 37 of the language and 34 of the library, each a commented example and a test.
- **The same overlay** as Klisson's last build of the module: its 42 files and `manifest.json` are byte for byte the same.
- **MIT-0** for the whole repository, scripts and tests included.
- **Checks on every pull request**: the units in C23 and C2y, the inventory and header checks, the C17 check, the labs, the cross-check with glibc, the accuracy check with GNU MPFR, and the checks themselves: 155 planted faults, each of which must be caught or missed as recorded ([Planted faults](https://github.com/S-L-A-K-E-R/C23_compat/blob/v0.1.0/README.md#planted-faults)).

Not yet: a native musl target in CI, planned before 1.0.0.

## Files

- `c23-compat-0.1.0.tgz`: the package. Its `dist/c23-compat/` folder is the overlay, built with @yowasp/clang 21.1.4-3 (`clang version 21.1.4 (https://github.com/YoWASP/llvm-project c37f6c36d202f1454181a98a68fda9fb44b45671)`) for the target wasm32-wasip1 and the standards c23 and c2y.
- `c23-compat-0.1.0.manifest.json`: the package's `dist/manifest.json`, with the SHA-256 of each of the 42 overlay files.
- `SHA256SUMS`: the SHA-256 of both files. After downloading them, `sha256sum -c SHA256SUMS` checks them.

[Using it](https://github.com/S-L-A-K-E-R/C23_compat#using-it) explains how to install the package or use the overlay from a plain Clang command line.

