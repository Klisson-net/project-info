// MIT-0. From the website_ide root after pnpm install and Playwright setup.
// Compile the fixture once using the pinned Wasm compiler in Node. Bundle
// the actual browser adapter with Vite and run the same transcript in each engine.
import assert from "node:assert/strict";
import { resolve } from "node:path";
import { pathToFileURL } from "node:url";
const load = path => import(pathToFileURL(resolve(path)).href);
const { build } = await load("apps/ide/node_modules/vite/dist/node/index.js");
const { chromium, firefox, webkit } = await load("apps/ide/node_modules/@playwright/test/index.mjs");
const { clang, loadClang, bytes } = await load("packages/browser-runtime/test/helpers.ts");
const { c17BuildArguments } = await load("packages/browser-runtime/src/profile.ts");
const { createFileId } = await load("packages/core/src/ids.ts");
const sources = [
  { id: createFileId(crypto), path: "main.c", text: '#include "sub/é.h"\r\nint main(void) { return unknown; }\r\n' },
  { id: createFileId(crypto), path: "sub/é.h", text: "\ufeff// test\r\n\tint x = /*é中🌍*/ missing;\r\n" }
];
await loadClang();
const result = await clang(c17BuildArguments(), {
  "main.c": bytes(sources[0].text),
  sub: { "é.h": bytes(sources[1].text) }
});
assert.equal(result.ok, false);
console.log(result.output);
const bundle = await build({
  configFile: false, logLevel: "error",
  build: {
    write: false, lib: {
      entry: resolve("packages/browser-runtime/src/diagnostics.ts"),
      name: "klisson", formats: ["iife"]
    }
  }
});
const code = (Array.isArray(bundle) ? bundle[0] : bundle).output[0].code;
for (const engine of [chromium, firefox, webkit]) {
  const browser = await engine.launch();
  try {
    const page = await browser.newPage();
    await page.addScriptTag({ content: code });
    const parsed = await page.evaluate(({output, sources}) =>
      window.klisson.clangDiagnostics(output, sources), {
        output: result.output + "../main.c:1:1: error: outside\nmain.c:1:99: warning: past end\nwasm-ld: error: absent\n",
        sources
      });
    assert.equal(parsed.length, 5);
    for (const [i, source, column, word] of [[0, sources[1], 19, "missing"], [1, sources[0], 25, "unknown"]]) {
      const expected = { line: 2, column, offset: source.text.indexOf(word) };
      assert.deepEqual(parsed[i].range, {fileId: source.id, start: expected, end: expected});
    }
    assert.deepEqual(parsed.slice(2).map(d => d.range), [null, null, null]);
    console.log(engine.name(), browser.version(), "5/5", JSON.stringify(parsed));
  } finally {
    await browser.close();
  }
}
