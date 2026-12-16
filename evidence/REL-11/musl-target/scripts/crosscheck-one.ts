// Scratch: pnpm crosscheck for the units named, with the pinned toolchain or
// C23_COMPAT_TARGET=native (then --native-outputs <dir> is required).
import { mkdtempSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { checkCrossCheck, nativeOutput, savedNativeOutput } from "/home/user/c23_compat/scripts/native.ts";
import { buildOverlay } from "/home/user/c23_compat/scripts/overlay.ts";
import { loadUnits, unitsFor } from "/home/user/c23_compat/scripts/units.ts";
import { LIBRARY } from "/home/user/c23_compat/scripts/toolchain.ts";
const args = process.argv.slice(2);
const saved = args.includes("--native-outputs") ? args[args.indexOf("--native-outputs") + 1] : null;
const names = args.filter((a, i) => !a.startsWith("--") && args[i - 1] !== "--native-outputs");
const units = unitsFor(loadUnits(), LIBRARY).units;
const overlay = await buildOverlay(units);
const work = mkdtempSync(join(tmpdir(), "xc-"));
let failed = false;
for (const unit of units.filter((u) => names.includes(u.id))) {
  if (unit.crossCheck === null) { console.log(`skip ${unit.id}`); continue; }
  const native = saved === null ? nativeOutput(unit, unit.crossCheck, work) : savedNativeOutput(unit, saved);
  if ("problem" in native) { console.log(native.problem); failed = true; continue; }
  const result = await checkCrossCheck(unit, unit.crossCheck, overlay, native.stdout);
  for (const p of result.problems) { console.log(`FAIL ${p}`); failed = true; }
  console.log(`${unit.id}: ${JSON.stringify(result)}`.slice(0, 300));
}
process.exit(failed ? 1 : 0);
