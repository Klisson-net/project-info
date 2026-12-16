// Times each check of scripts/faults.ts on the clean overlay, for a few units.
import { mkdtempSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { buildReference, measureUnit, tallyProblems } from "/home/user/c23_compat/scripts/mpfr.ts";
import { checkHeaderText, checkIncludeOrder, checkNames } from "/home/user/c23_compat/scripts/names.ts";
import { checkCrossCheck, nativeOutput } from "/home/user/c23_compat/scripts/native.ts";
import { STANDARDS, buildOverlay } from "/home/user/c23_compat/scripts/overlay.ts";
import { checkAsmTests, checkFailTests, checkNoSideEffects, checkProvided, checkReplacements, checkSameTests, checkUnitTest } from "/home/user/c23_compat/scripts/unit-checks.ts";
import { loadUnits } from "/home/user/c23_compat/scripts/units.ts";
const units = loadUnits();
const work = mkdtempSync(join(tmpdir(), "t-"));
const ref = buildReference("clang", work);
if ("problem" in ref) throw new Error(ref.problem);
let t = performance.now();
const overlay = await buildOverlay(units, { cache: new Map() });
const lap = (label: string, n: number) => { const now = performance.now(); console.log(label.padEnd(28), ((now - t) / 1000).toFixed(1), "s", n); t = now; };
lap("overlay", 0);
for (const id of process.argv.slice(2)) {
  const unit = units.find((u) => u.id === id)!;
  const headers = new Set([...unit.headers.keys(), ...unit.extends.keys()]);
  t = performance.now();
  lap(`${id} start`, 0);
  lap(`${id} A/B`, (await checkUnitTest(unit, overlay)).length);
  lap(`${id} G`, (await checkFailTests(unit, overlay)).length);
  lap(`${id} H`, (await checkAsmTests(unit, overlay)).length);
  lap(`${id} J`, (await checkReplacements(unit, overlay)).length + (await checkSameTests(unit, overlay)).length);
  lap(`${id} P`, (await checkProvided(unit, overlay)).length);
  lap(`${id} I`, (await checkNoSideEffects(overlay)).length);
  lap(`${id} E`, (await checkHeaderText(units, "c23", new Set([id]))).length);
  lap(`${id} D`, (await checkNames(units, overlay, STANDARDS, headers)).length);
  lap(`${id} F`, (await checkIncludeOrder(units, overlay, STANDARDS, headers)).problems.length);
  if (unit.crossCheck) { const out = nativeOutput(unit, unit.crossCheck, work); if ("stdout" in out) lap(`${id} C`, (await checkCrossCheck(unit, unit.crossCheck, overlay, out.stdout)).problems.length); }
  if (unit.accuracyTest) { const m = await measureUnit(unit, unit.accuracyTest, overlay, ref.reference); lap(`${id} K`, m.problems.length + tallyProblems(m.tallies).length); }
}
