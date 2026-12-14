import { INVENTORY, isOptional } from "/home/user/website_ide/packages/c23-compat/inventory.ts";
import { loadUnits } from "/home/user/website_ide/packages/c23-compat/scripts/units.ts";
import { loadLabs } from "/home/user/website_ide/packages/c23-compat/scripts/load-labs.ts";
const units = loadUnits();
const byUnit = new Map<string, string>();
for (const u of units) for (const id of u.provides) byUnit.set(id, u.id);
const labs = loadLabs();
const covered = new Set(labs.flatMap((l) => l.library));
for (const item of INVENTORY) {
  const unit = byUnit.get(item.id);
  const source = item.upstream === "provided" ? "libc" : unit !== undefined ? `unit ${unit}` : isOptional(item) ? "OPTIONAL" : `missing (${item.plan ?? "?"})`;
  console.log(`${covered.has(item.id) ? "LAB " : "    "}${item.header.padEnd(12)} ${item.clause.padEnd(10)} ${source.padEnd(28)} ${item.id}`);
}
