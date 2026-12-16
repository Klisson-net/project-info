// Scratch: prints each asm-*.c test's -O2 assembly with the overlay, for the
// toolchain that C23_COMPAT_TARGET selects.
import { buildOverlay } from "/src/scripts/overlay.ts";
import { TARGET_FLAGS, TARGET_NAME, clang } from "/src/scripts/toolchain.ts";
import { loadUnits, unitsFor } from "/src/scripts/units.ts";
import { LIBRARY } from "/src/scripts/toolchain.ts";
const units = unitsFor(loadUnits(), LIBRARY).units;
const overlay = await buildOverlay(units);
console.log(`target ${TARGET_NAME}`);
for (const unit of units) {
  for (const [name, test] of unit.asmTests) {
    const result = await clang([...TARGET_FLAGS, "-std=c23", "-O2", "-S", ...overlay.manifest.compileFlags, "main.c", "-o", "main.s"], { ...overlay.tree, "main.c": test.source });
    const text = Buffer.from(result.files["main.s"] as Uint8Array).toString("utf8");
    console.log(`=== ${unit.id}/${name} ok=${result.ok} match=${test.expect.test(text)}`);
    console.log(text.split("\n").filter((l) => /memset_explicit|fromfp/.test(l)).join("\n"));
  }
}
