// Scratch: runs one unit's asm-*.c tests as check.ts step 5 does. Usage: node asm.ts <unit>
const PKG = "/home/user/website_ide/packages/c23-compat/scripts";
const { buildOverlay } = await import(`${PKG}/overlay.ts`);
const { TARGET_FLAGS, clang } = await import(`${PKG}/toolchain.ts`);
const { loadUnits } = await import(`${PKG}/units.ts`);
const units = loadUnits();
const overlay = await buildOverlay(units);
const unit = units.find((u: { id: string }) => u.id === process.argv[2]);
let failed = 0;
for (const [name, test] of unit.asmTests) {
  const result = await clang([...TARGET_FLAGS, "-std=c23", "-O2", "-S", ...overlay.manifest.compileFlags, "main.c", "-o", "main.s"], { ...overlay.tree, "main.c": test.source });
  const assembly = result.files["main.s"];
  const text = assembly instanceof Uint8Array ? Buffer.from(assembly).toString("utf8") : "";
  const ok = result.ok && test.expect.test(text);
  if (!ok) failed++;
  console.log(`${ok ? "ok" : "FAIL"} ${name}${ok ? "" : ": " + (result.ok ? "no match" : result.output.split("\n")[0])}`);
}
process.exit(failed ? 1 : 0);
