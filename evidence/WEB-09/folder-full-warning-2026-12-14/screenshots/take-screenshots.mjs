// WEB-09 follow-up evidence: the temporary-folder-full warning, in each engine, light and dark.
// Usage: node screens.mjs <apps/ide dir> <out dir>  (a `vite preview` must serve dist on :4174)
import { createRequire } from "node:module";
import { writeFileSync } from "node:fs";
const [ideDir, outDir] = process.argv.slice(2);
const require = createRequire(`${ideDir}/package.json`);
const { chromium, firefox, webkit } = require("@playwright/test");

const SCENARIOS = {
  "file-limit": `#include <errno.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    static char block[1 << 20];
    FILE *out = fopen("big.bin", "wb");
    size_t total = 0;
    for (;;) {
        size_t written = fwrite(block, 1, sizeof block, out);
        total += written;
        if (written < sizeof block) break;
    }
    printf("wrote %zu bytes, then: %s\\n", total, strerror(errno));
    fclose(out);
    return 0;
}
`,
  "many-files": `#include <errno.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char name[32];
    int made = 0;
    for (;;) {
        snprintf(name, sizeof name, "f%d", made);
        FILE *file = fopen(name, "w");
        if (file == NULL) break;
        fclose(file);
        made++;
    }
    printf("made %d files, then: %s\\n", made, strerror(errno));
    return 0;
}
`,
};

const summary = [];
for (const [name, engine] of [["chromium", chromium], ["firefox", firefox], ["webkit", webkit]]) for (const scheme of ["light", "dark"]) {
  const browser = await engine.launch();
  const context = await browser.newContext({ viewport: { width: 1280, height: 1500 }, colorScheme: scheme });
  const page = await context.newPage();
  await page.goto("http://localhost:4174/");
  for (const [scenario, source] of Object.entries(SCENARIOS)) {
    await page.getByLabel("main.c").fill(source);
    const started = Date.now();
    await page.getByRole("button", { name: "Run" }).click();
    await page.waitForFunction(() => {
      const button = document.querySelector("button[aria-disabled]");
      return button?.getAttribute("aria-disabled") === "false" &&
        !/^(Starting|Downloading|Checking|Compiling|Running)/.test(document.querySelector('[role="status"]')?.textContent ?? "");
    }, null, { timeout: 120_000 });
    const ms = Date.now() - started;
    const status = await page.getByRole("status").textContent();
    const files = (await page.locator("ul.files li").allTextContents()).slice(0, 3);
    const output = await page.locator("pre.output").textContent();
    const warning = await page.getByRole("alert").allTextContents();
    const file = `${outDir}/${scenario}-${name}-${scheme}.png`;
    await page.screenshot({ path: file, fullPage: true });
    summary.push({ engine: name, version: browser.version(), scheme, scenario, ms, status, warning, files, output });
    console.log(name, scheme, scenario, ms, "ms:", warning);
  }
  await browser.close();
}
writeFileSync(`${outDir}/screens.json`, JSON.stringify(summary, null, 2));
