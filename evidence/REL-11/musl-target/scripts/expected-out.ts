// Scratch: writes what each named unit's test.c prints on this target (c23
// and c2y must agree) to /out/<unit>.<target>.txt, for review before copying.
import { writeFileSync } from "node:fs";
import { buildOverlay } from "/src/scripts/overlay.ts";
import { buildProgram } from "/src/scripts/probe.ts";
import { LIBRARY, TARGET_NAME, runProgram } from "/src/scripts/toolchain.ts";
import { loadUnits, unitsFor } from "/src/scripts/units.ts";
const named = process.argv.slice(2);
const units = unitsFor(loadUnits(), LIBRARY).units;
const overlay = await buildOverlay(units);
for (const unit of units.filter((u) => named.includes(u.id))) {
  const outputs: string[] = [];
  for (const standard of ["c23", "c2y"]) {
    const build = await buildProgram(unit.test.source, { standard, overlay, flags: ["-Wall", "-Wextra", "-Werror"], linkFlags: unit.testLinkFlags ?? [] });
    if (build.program === null || build.output.trim() !== "") throw new Error(`${unit.id} ${standard}: ${build.output}`);
    const run = await runProgram(build.program);
    if (run.exitCode !== 0 || run.stderr !== "") throw new Error(`${unit.id} ${standard}: exit ${String(run.exitCode)} ${run.stderr}`);
    outputs.push(run.stdout);
  }
  if (outputs[0] !== outputs[1]) throw new Error(`${unit.id}: c23 and c2y differ`);
  writeFileSync(`/out/${unit.id}.${TARGET_NAME}.txt`, outputs[0] ?? "");
  console.log(`${unit.id}: ${String(outputs[0]?.length)} bytes`);
}
