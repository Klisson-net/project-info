// Scratch: the per-unit checks (A/B, G, H, J) for the units named (all by
// default), for the target that C23_COMPAT_TARGET selects, with full output.
import { buildOverlay } from "/src/scripts/overlay.ts";
import { checkAsmTests, checkFailTests, checkReplacements, checkSameTests, checkUnitTest } from "/src/scripts/unit-checks.ts";
import { LIBRARY, TARGET_NAME } from "/src/scripts/toolchain.ts";
import { loadUnits, unitsFor } from "/src/scripts/units.ts";
const named = process.argv.slice(2);
const units = unitsFor(loadUnits(), LIBRARY).units;
const started = performance.now();
const overlay = await buildOverlay(units);
console.log(`target ${TARGET_NAME}, overlay built in ${((performance.now() - started) / 1000).toFixed(0)} s`);
for (const unit of units.filter((u) => named.length === 0 || named.includes(u.id))) {
  const t = performance.now();
  const problems = [
    ...(await checkUnitTest(unit, overlay)),
    ...(await checkFailTests(unit, overlay)),
    ...(await checkAsmTests(unit, overlay)),
    ...(await checkReplacements(unit, overlay)),
    ...(await checkSameTests(unit, overlay)),
  ];
  console.log(`=== ${unit.id}: ${problems.length === 0 ? "ok" : `${String(problems.length)} problem(s)`} (${((performance.now() - t) / 1000).toFixed(0)} s)`);
  for (const p of problems) console.log(p);
}
