import { commands } from "@yowasp/clang";
await commands.clang(undefined, {}, { fetchProgress: () => undefined });
const enc = (s) => new TextEncoder().encode(s);
for (const mib of [1, 4]) {
  globalThis.__probe = undefined;
  const src = `static char big[${mib} * 1024 * 1024]; int main(void) { big[0] = 1; return big[1]; }`;
  const t = performance.now();
  await commands.clang(["--target=wasm32-wasip1", "-std=c17", "-O0", "-c", "main.c", "-o", "main.o"], { "main.c": enc(src) }, { decodeASCII: false });
  const p = globalThis.__probe;
  const top = [...p.sizes.entries()].sort((a, b) => b[1] - a[1]).slice(0, 4);
  console.log(`${mib} MiB array: ${(performance.now() - t).toFixed(0)} ms, ${p.writes} file writes, ${p.bytes} bytes written, ${(p.copied / 2 ** 30).toFixed(2)} GiB copied; most common write sizes ${JSON.stringify(top)}`);
}
