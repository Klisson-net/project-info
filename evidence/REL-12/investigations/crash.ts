import { readFileSync } from "node:fs";
import { commands } from "@yowasp/clang";
const chunks: Uint8Array[] = [];
const collect = (b: Uint8Array | null): void => { if (b !== null) chunks.push(b.slice()); };
try {
  await commands.clang(["--target=wasm32-wasip1", "-std=c23", "-c", "main.c", "-o", "main.o"], { "main.c": readFileSync(process.argv[2]!, "utf8") }, { stdout: collect, stderr: collect, decodeASCII: false, fetchProgress: () => undefined });
  console.log("no crash");
} catch (e) {
  console.log("THROWN:", String(e).split("\n")[0]);
}
console.log("OUTPUT:\n" + Buffer.concat(chunks).toString("utf8").slice(0, 3000));
