// WEB-08 evidence, raised defaults: screenshots of each limit in the built
// IDE, in each engine, and the run time limit measured in real time.
// Usage: node take-screenshots.mjs <outDir>  (with `vite preview --port 4173` running in apps/ide)
import { createRequire } from "node:module";
import { mkdirSync, writeFileSync } from "node:fs";

const require = createRequire("/home/user/website_ide/apps/ide/package.json");
const { chromium, firefox, webkit, devices } = require("@playwright/test");
const out = process.argv[2];
const BASE = "http://localhost:4173/";

const RUN_TIME_LIMIT =
  "Stopped the program: it ran for more than 30 seconds, its time limit. Press Run to start again.";
const OUTPUT_LIMIT =
  "Stopped the program: it wrote more than 50.0 MB of output, its output limit. Press Run to start again.";
const BUILD_TIME_LIMIT =
  "Stopped compiling main.c: it took more than 120 seconds, the build time limit. Press Run to start again.";

const INFINITE_LOOP = `#include <stdio.h>

int main(void) {
    char line[64];
    if (fgets(line, sizeof line, stdin) != NULL) {
        printf("read: %s", line);
    }
    fputs("now looping for ever\\n", stderr);
    volatile unsigned long turns = 0;
    for (;;) {
        turns++;
    }
}
`;
const ENDLESS_OUTPUT = `#include <stdio.h>

int main(void) {
    fputs("writing for ever\\n", stderr);
    for (unsigned long line = 0;; line++) {
        printf("%09lu\\n", line);
    }
}
`;
const GREEDY = `#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    size_t mebibytes = 0;
    for (char *block; (block = malloc(1024 * 1024)) != NULL; mebibytes++) {
        memset(block, 1, 1024 * 1024);
    }
    printf("malloc gave %zu MiB, then NULL\\n", mebibytes);
    return 0;
}
`;
const BIG_ARRAY = `static int grid[4096][4096];

int main(void) {
    grid[1][2] = 3;
    return grid[1][2];
}
`;

const status = (page) => page.getByRole("status");
const runButton = (page) => page.getByRole("button", { name: "Run" });
const wait = (page, text, timeout = 120_000) =>
  page.waitForFunction(
    (expected) => document.querySelector('[role="status"]')?.textContent === expected,
    text,
    { timeout, polling: 100 },
  );

// When the status line changed, by the page's own (real) clock: the polling
// above would add its own delay to a measure.
const recordStatusTimes = () => {
  const times = [];
  window.statusTimes = times;
  new MutationObserver(() => {
    const text = document.querySelector('[role="status"]')?.textContent;
    if (text != null && text !== times.at(-1)?.text) times.push({ text, at: performance.now() });
  }).observe(document, { subtree: true, childList: true, characterData: true });
};
const between = async (page, from, to) => {
  const times = await page.evaluate(() => window.statusTimes);
  const end = times.findLast((t) => t.text === to);
  const start = times.findLast((t) => t.text === from && t.at <= (end?.at ?? Infinity));
  return end && start ? Math.round(end.at - start.at) : NaN;
};

const results = [];
async function shot(page, name) {
  await page.screenshot({ path: `${out}/${name}.png`, fullPage: true });
  console.log(`  ${name}.png: ${await status(page).textContent()}`);
}

async function fresh(browser, device, options = {}) {
  // Tall enough for the whole page: output blocks use content-visibility:
  // auto, so the browser does not draw those outside the viewport, and a
  // full-page capture would show them blank.
  const context = await browser.newContext({
    ...device,
    viewport: { width: 1280, height: 1500 },
    deviceScaleFactor: 2,
    ...options,
  });
  await context.addInitScript(recordStatusTimes);
  const page = await context.newPage();
  return { context, page };
}

const engines = [
  ["chromium", chromium, devices["Desktop Chrome"]],
  ["firefox", firefox, devices["Desktop Firefox"]],
  ["webkit", webkit, devices["Desktop Safari"]],
];

for (const [name, type, device] of engines) {
  const dir = `${out}/${name}`;
  mkdirSync(dir, { recursive: true });
  console.log(`${name} ${type.name()} ${(await type.launch().then(async (b) => { const v = b.version(); await b.close(); return v; }))}`);
  const browser = await type.launch();
  try {
    for (const scheme of name === "chromium" ? ["light", "dark"] : ["light"]) {
      // 1. The run time limit ends an infinite loop, in real time; source, edit, input and output kept.
      const { context, page } = await fresh(browser, device, { colorScheme: scheme });
      await page.goto(BASE);
      await page.getByLabel("Standard input", { exact: true }).fill("kept as typed\n");
      await page.getByLabel("main.c").fill(INFINITE_LOOP);
      await runButton(page).click();
      await wait(page, "Running");
      const box = page.getByLabel("main.c");
      await box.focus();
      await box.evaluate((element) => element.setSelectionRange(element.value.length, element.value.length));
      await page.keyboard.type("// typed while it ran");
      await wait(page, RUN_TIME_LIMIT, 60_000);
      const suffix = scheme === "dark" ? "-dark" : "";
      const ranMs = await between(page, "Running", RUN_TIME_LIMIT);
      results.push({ engine: name, scheme, limit: "run-time 30 s (real time)", ranMs });
      console.log(`  run time limit reached after ${ranMs} ms of real time`);
      await shot(page, `${name}/1-run-time-limit${suffix}`);
      if (scheme === "dark") {
        await context.close();
        continue;
      }
      // 2. The output limit ends endless output; the page says what was kept.
      await page.getByLabel("main.c").fill(ENDLESS_OUTPUT);
      await runButton(page).click();
      await wait(page, OUTPUT_LIMIT, 60_000);
      const outputMs = await between(page, "Running", OUTPUT_LIMIT);
      results.push({ engine: name, limit: "output 50 MB", runningMs: outputMs });
      console.log(`  output limit reached ${outputMs} ms after "Running"`);
      await shot(page, `${name}/2-output-limit`);
      // 3. malloc returns NULL at the memory limit.
      await page.getByLabel("main.c").fill(GREEDY);
      await runButton(page).click();
      await wait(page, "Finished: exit code 0", 60_000);
      const said = (await page.locator("pre.output").textContent())?.trim();
      results.push({ engine: name, limit: "memory 512 MiB", said });
      console.log(`  ${said}`);
      await shot(page, `${name}/3-memory-limit-malloc-null`);
      await context.close();
    }
    // 4. The build time limit, with the page's clock paused and moved by hand.
    const { context, page } = await fresh(browser, device);
    await page.clock.install();
    await page.goto(BASE);
    await page.clock.pauseAt(Date.now() + 60_000);
    await page.getByLabel("main.c").fill(BIG_ARRAY);
    await runButton(page).click();
    await wait(page, "Compiling main.c as C17");
    await page.clock.fastForward(119_000);
    await page.waitForTimeout(1_000);
    const before = await status(page).textContent();
    await page.clock.fastForward(1_000);
    await wait(page, BUILD_TIME_LIMIT, 10_000);
    results.push({ engine: name, limit: "build-time 120 s (page clock)", at119s: before, at120s: "limit" });
    console.log(`  at 119 s of the page clock: ${before}`);
    await shot(page, `${name}/4-build-time-limit`);
    await context.close();
  } finally {
    await browser.close();
  }
}
writeFileSync(`${out}/results.json`, `${JSON.stringify(results, null, 2)}\n`);
