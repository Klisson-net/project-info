// Where does a big static array make the build slow: compiling or linking?
import { Exit, commands } from "@yowasp/clang";
import { wrapClang } from "../src/build.ts";
import { c17BuildArguments } from "../src/profile.ts";

const clang = wrapClang(commands.clang, Exit);
await commands.clang(undefined, {}, { fetchProgress: () => undefined });
const enc = (s: string) => new TextEncoder().encode(s);
const args = c17BuildArguments();
console.log(args.join(" "));
for (const mib of [1, 4, 8, 16]) {
  const src = `static char big[${mib} * 1024 * 1024]; int main(void) { big[0] = 1; return big[1]; }`;
  // Compile only.
  const compileArgs = args.filter((a) => !a.startsWith("-Wl,") && a !== "-o" && a !== "main.wasm");
  let t = performance.now();
  const c = await clang([...compileArgs.filter((a) => a !== "main.c"), "-c", "main.c", "-o", "main.o"], { "main.c": enc(src) });
  const compileMs = performance.now() - t;
  if (!c.ok) { console.log(c.output); process.exit(1); }
  const obj = c.files["main.o"] as Uint8Array;
  // Link only.
  const linkArgs = args.filter((a) => a !== "main.c" && !a.startsWith("-std") && !a.startsWith("-pedantic") && !a.startsWith("-W") || a.startsWith("-Wl,"));
  t = performance.now();
  const l = await clang([...linkArgs, "main.o"], { "main.o": obj });
  const linkMs = performance.now() - t;
  if (!l.ok) { console.log(l.output); process.exit(1); }
  const wasm = l.files["main.wasm"] as Uint8Array;
  console.log(`${mib} MiB: compile ${compileMs.toFixed(0)} ms (main.o ${obj.length} bytes), link ${linkMs.toFixed(0)} ms (main.wasm ${wasm.length} bytes)`);
}
