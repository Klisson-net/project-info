// Prints the memory section and memory imports of a Wasm module (limits in pages).
import { readFileSync } from "node:fs";
const bytes = readFileSync(process.argv[2]);
let p = 8;
const u = () => { let r = 0n, s = 0n, b; do { b = bytes[p++]; r |= BigInt(b & 0x7f) << s; s += 7n; } while (b & 0x80); return r; };
const name = () => { const n = Number(u()); const t = bytes.subarray(p, p + n).toString(); p += n; return t; };
const limits = () => { const f = bytes[p++]; const min = u(); const max = f & 1 ? u() : null; return { flags: f, min, max }; };
while (p < bytes.length) {
  const id = bytes[p++]; const size = Number(u()); const end = p + size;
  if (id === 2) {
    const n = Number(u());
    for (let i = 0; i < n; i++) {
      const m = name(), f = name(); const k = bytes[p++];
      if (k === 0) u(); else if (k === 1) { p++; limits(); } else if (k === 2) console.log("import memory", m, f, limits()); else if (k === 3) { p += 2; } else if (k === 4) { p++; u(); }
    }
  } else if (id === 5) {
    const n = Number(u());
    for (let i = 0; i < n; i++) console.log("memory", limits());
  }
  p = end;
}
