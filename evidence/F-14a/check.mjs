// MIT-0. From website_ide after pnpm build.
// Set AXE to the path to axe-core 4.14.1's axe.min.js outside the repo.
import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { resolve } from "node:path";
import { pathToFileURL } from "node:url";
const { chromium, firefox, webkit } = await import(pathToFileURL(resolve("apps/ide/node_modules/@playwright/test/index.mjs")));
const layouts = JSON.parse(readFileSync(new URL("./layouts.json", import.meta.url)));
const report = async (page, state) => {
  const result = await page.evaluate(async () => {
    const r = await window.axe.run();
    return { version: window.axe.version, violations: r.violations.map(v=>[v.id,v.nodes.map(n=>[n.target,n.failureSummary])]), passes:r.passes.length, incomplete:r.incomplete.map(i=>[i.id,i.nodes.map(n=>n.target)]) };
  });
  console.log(state, JSON.stringify(result));
  assert.equal(result.violations.length,0);
};
const {preview} = await import(pathToFileURL(resolve("apps/ide/node_modules/vite/dist/node/index.js")));
const server = await preview({configFile:false,root:resolve("apps/ide"),preview:{port:4912,strictPort:true}});
try {
for (const engine of [chromium, firefox, webkit]) {
  const browser = await engine.launch();
  try {
    console.log(engine.name(), browser.version());
    const page = await browser.newPage({viewport:{width:920,height:820}});
    await page.addInitScript({path:process.env.AXE});
    await page.goto("http://localhost:4912/");
    const editor = page.locator("#source");
    await editor.fill('#include <stdio.h>\n\nint main(void) {\n    puts("Counting...");\n    for (;;) {}\n}\n');
    const status = page.getByRole("status");
    await page.keyboard.press("Tab");
    assert.equal(await page.evaluate(()=>document.activeElement.dataset.command),"klisson.run");
    await report(page,"idle");
    const picture = async state => page.screenshot({path:resolve(import.meta.dirname,engine.name()+"-"+state+".png")});
    await picture("idle");
    await editor.focus();
    const dispatch = async patch => editor.evaluate((e, options) => e.dispatchEvent(new KeyboardEvent("keydown",{bubbles:true,cancelable:true,...options})),patch);
    for(const [layout,row] of Object.entries(layouts)) {
      for (const code of ["KeyQ","KeyY","Digit1"]) {
        assert.equal(await dispatch({code,key:row[code],ctrlKey:true}),true);
      }
      assert.equal(await dispatch(row.run),false);
      await page.getByText("Running",{exact:true}).waitFor({timeout:110000});
      if (layout==="us") {
        await page.emulateMedia({colorScheme:"dark"});
        await report(page,"running");
        await picture("running");
      }
      assert.equal(await dispatch(row.stop),false);
      await page.getByText(/^Stopped the program/).waitFor();
      console.log(layout, "Run, Stop, editor focus",await status.innerText());
      assert.equal(await editor.evaluate(e=>document.activeElement===e),true);
    }
    await page.setViewportSize({width:340,height:780});
    assert.equal(await page.evaluate(()=>document.documentElement.scrollWidth <= innerWidth), true);
    await report(page,"stopped-narrow");
    await picture("narrow");
  } finally { await browser.close(); }
}
} finally { await server.close(); }
