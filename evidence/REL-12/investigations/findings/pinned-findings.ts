// Scratch, run from website_ide packages/c23-compat (where @yowasp/clang
// resolves): compile each probe with the pinned Clang and print what it says,
// including the assertion text of a crash, which scripts/toolchain.ts loses.
// Usage: node pinned-findings.ts <file.c>...
import { readFileSync } from "node:fs";
import { basename } from "node:path";
import { commands } from "@yowasp/clang";

const flags = ["-std=c23", "-pedantic-errors", "-Wall", "-Wextra", "-Werror"];
for (const file of process.argv.slice(2)) {
  const chunks: Uint8Array[] = [];
  const collect = (b: Uint8Array | null): void => {
    if (b !== null) chunks.push(b.slice());
  };
  let result: string;
  try {
    await commands.clang(
      ["--target=wasm32-wasip1", ...flags, "-c", "main.c", "-o", "main.o"],
      { "main.c": readFileSync(file, "utf8") },
      { stdout: collect, stderr: collect, decodeASCII: false, fetchProgress: () => undefined },
    );
    result = "compiles";
  } catch (error) {
    result = `refused or crashed: ${String(error).split("\n")[0]}`;
  }
  console.log(`=== ${basename(file)}: ${result}`);
  process.stdout.write(Buffer.concat(chunks).toString("utf8"));
}
