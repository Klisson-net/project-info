# How the write probe was set up

`yowasp-write-probe.mjs` counts the writes the compiler makes to its in-memory
files. It runs against a copy of `@yowasp/clang` 21.1.4-3 (the package the
toolchain bundle pins) in which only `gen/bundle.js` is copied and changed;
the `.wasm` and `.tar` files are links to the originals.

The change, in `WriteStream.write` of `gen/bundle.js` (the YoWASP runtime's
in-memory file stream), adds four counters before the original code, which
allocates a new buffer and copies the whole file at every write:

```diff
   write(contents) {
+    globalThis.__probe ??= { writes: 0, bytes: 0, copied: 0, sizes: new Map() };
+    globalThis.__probe.writes++;
+    globalThis.__probe.bytes += contents.length;
+    globalThis.__probe.copied += this.file.data.length;
+    globalThis.__probe.sizes.set(contents.length, (globalThis.__probe.sizes.get(contents.length) ?? 0) + 1);
     const offset = Number(this.offset);
     const newData = new Uint8Array(Math.max(this.file.data.length, offset + contents.length));
     newData.set(this.file.data);
     newData.subarray(offset).set(contents);
     this.file.data = newData;
     this.offset += BigInt(contents.length);
   }
```

`copied` adds the size of the file before each write, which is what the
original code copies into the new buffer. The program compiled is
`static char big[N * 1024 * 1024]; int main(void) { big[0] = 1; return big[1]; }`
with `--target=wasm32-wasip1 -std=c17 -O0 -c`.
