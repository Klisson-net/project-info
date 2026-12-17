// MIT-0. From website_ide after pnpm build. AXE points at axe-core 4.14.1's axe.min.js.
import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { resolve } from "node:path";
import { pathToFileURL } from "node:url";

const load = path => import(pathToFileURL(resolve(path)));
const { chromium, firefox, webkit } = await load("apps/ide/node_modules/@playwright/test/index.mjs");
const { preview } = await load("apps/ide/node_modules/vite/dist/node/index.js");
const layouts = JSON.parse(readFileSync(new URL("./layouts.json", import.meta.url)));
const server = await preview({
  configFile: false, root: resolve("apps/ide"), preview: { port: 4915, strictPort: true }
});

async function check(browser, engine) {
  const page = await browser.newPage({viewport: {width: 960, height: 1280}});
  await page.addInitScript({path: process.env.AXE});
  await page.goto("http://localhost:4915/");
  const editor = page.locator("#source");
  const targets = page.locator("pre.diagnostics button");
  const output = page.getByRole("group", {name: "Program output"});
  const isFocused = (locator) => locator.evaluate(el => document.activeElement === el);
  const position = () => editor.evaluate(field => field.selectionStart);

  async function compile(source, match) {
    await editor.fill(source);
    await page.keyboard.press("Control+Enter");
    await targets.filter({hasText: match}).waitFor({timeout: 110000});
    assert.equal(await editor.inputValue(), source);
  }

  async function capture(state) {
    const report = await page.evaluate(async () => {
      const r = await window.axe.run();
      return {
        version: window.axe.version, passes: r.passes.length,
        violations: r.violations.map(v => [v.id,v.nodes.map(n => [n.target, n.failureSummary])]),
        incomplete: r.incomplete.map(i => [i.id, i.nodes.map(n => n.target)])
      };
    });
    console.log(state, JSON.stringify(report));
    assert.equal(report.violations.length, 0);
    assert.ok(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth));
    await page.screenshot({path: resolve(import.meta.dirname, engine + "-" + state + ".png")});
  }

  const source = [
    "#include <stdio.h>", "",
    "int main(void) {",
    "    int unused;",
    '    puts("Score: 17");',
    "    fflush(stdout);",
    '    fputs("main.c:1:1: error: example from the program\\n", stderr);',
    "    return 0;", "}", ""
  ].join("\n");
  await page.emulateMedia({colorScheme:"dark"});
  await compile(source, /warning: unused variable/);
  await page.getByText("Finished: exit code 0", {exact: true}).waitFor();
  assert.equal(await targets.count(), 1);
  assert.equal(await output.locator(".stdout").textContent(), "Score: 17\n");
  assert.equal(await output.locator(".stderr").textContent(), "main.c:1:1: error: example from the program\n");
  assert.equal(await output.locator("button").count(), 0);
  const styles = await page.locator("pre.output .stdout, pre.output .stderr").evaluateAll(nodes =>
    nodes.map(n => [n.className, getComputedStyle(n).color, getComputedStyle(n).fontStyle]));
  assert.notEqual(styles[0][1], styles[1][1]);
  assert.deepEqual(styles.map(s => s[2]), ["normal", "italic"]);
  console.log("One compiler jump, no output actions", JSON.stringify(styles));
  await output.focus();
  await capture("streams");
  await targets.click();
  assert.equal(await position(),source.indexOf("unused"));

  const example = [
    "#include <stdio.h>", "",
    "int main(void) {",
    "    int score = 17;",
    '    /* Résultat */ printf("%d", scroe);',
    "    return 0;", "}", ""
  ].join("\n");
  await page.emulateMedia({colorScheme:"light"});
  await page.setViewportSize({width:980,height:1040});
  await compile(example, /scroe/);
  for (const [layout,row] of Object.entries(layouts)) {
    await editor.focus();
    const dispatch = patch => editor.evaluate((e, options) => e.dispatchEvent(
      new KeyboardEvent("keydown",{bubbles:true, cancelable:true, ...options})),patch);
    for(const code of ["KeyQ","KeyY","Digit1"]) {
      assert.equal(await dispatch({code,key:row[code],ctrlKey:true}),true);
    }
    assert.equal(await dispatch(row.next),false);
    assert.ok(await isFocused(targets.first()));
    console.log(layout, "Ctrl+F8 focused the error");
  }
  await editor.focus();
  await page.keyboard.press("Control+F8");
  assert.ok(await isFocused(targets.first()));
  await capture("error");
  await page.keyboard.press("Enter");
  assert.equal(await position(),example.indexOf("scroe"));
  assert.ok(await isFocused(editor));
  console.log("Error offset",await position(),"scroe");

  await page.emulateMedia({colorScheme:"dark"});
  await editor.fill("// changed\n"+example);
  await page.getByText(/^The source has changed/).waitFor();
  assert.equal(await targets.count(),0);
  await page.keyboard.press("Control+F8");
  assert.ok(await isFocused(editor));
  await capture("stale");

  await editor.fill(example.replace("int score", "int unused;\n    int score").replace("scroe","score"));
  await page.keyboard.press("Control+Enter");
  await page.getByText("Finished: exit code 0", {exact:true}).waitFor();
  await targets.click();
  assert.equal(await editor.evaluate(e=>e.value.slice(e.selectionStart,e.selectionStart+6)), "unused");
  assert.equal(await output.textContent(),"17");
  await page.setViewportSize({width:980, height:1280});
  await capture("warning");
  await page.setViewportSize({width:340,height:780});
  await page.emulateMedia({colorScheme:"light"});
  await page.keyboard.press("Control+F8");
  await targets.scrollIntoViewIfNeeded();
  await capture("narrow");

  async function go(index, expected, token) {
    const button = targets.nth(index);
    const message = await button.textContent();
    await page.keyboard.press("Control+F8");
    if (index === 1) await page.keyboard.press("Control+F8");
    assert.ok(await isFocused(button));
    await page.keyboard.press("Space");
    assert.ok(await isFocused(editor));
    assert.equal(await position(),expected);
    assert.equal((await editor.inputValue()).slice(expected, expected + token.length), token);
    console.log(message,"=>",expected,token);
  }
  const bom = "\uFEFFint main(void) { return wrong; }\n";
  await compile(bom, /wrong/);
  await go(0,bom.indexOf("wrong"),"wrong");
  const macro = "#define SCORE bad_name\nint main(void) { return SCORE; }\n";
  await compile(macro, /expanded from macro/);
  assert.equal(await targets.count(),2);
  await go(0,macro.lastIndexOf("SCORE"),"SCORE");
  await go(1,macro.indexOf("bad_name"),"bad_name");
  const wide = "int main(void) { /* expérience */ return " + " ".repeat(180) + "unknown; }\n";
  await compile(wide,/unknown/);
  await editor.evaluate(field => { field.scrollLeft = 0; });
  await go(0,wide.indexOf("unknown"),"unknown");
  await page.waitForFunction(() => document.querySelector("#source").scrollLeft > 0);
  assert.ok(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth));
  console.log("Editor scrolled horizontally. No document overflow.");
}

try {
  for (const engine of [firefox,chromium,webkit]) {
    const browser = await engine.launch();
    try {
      console.log(engine.name(),browser.version());
      await check(browser,engine.name());
    } finally { await browser.close(); }
  }
} finally { await server.close(); }
