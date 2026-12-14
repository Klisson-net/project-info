import { labCoverage, coverageMarkdown } from "/home/user/website_ide/packages/c23-compat/scripts/coverage.ts";
import { loadLabs } from "/home/user/website_ide/packages/c23-compat/scripts/load-labs.ts";
import { loadUnits } from "/home/user/website_ide/packages/c23-compat/scripts/units.ts";
const c = labCoverage(loadLabs(), loadUnits());
console.error("problems:", c.problems);
process.stdout.write(coverageMarkdown(c));
