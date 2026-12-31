// WEB-09 follow-up evidence: raising the temporary folder's room once, in each engine.
// Usage: node take-screenshots.mjs <apps/ide dir> <out dir>  (a `vite preview` must serve dist on :4174)
import { createRequire } from "node:module";
const [ideDir, outDir] = process.argv.slice(2);
const require = createRequire(`${ideDir}/package.json`);
const { chromium, firefox, webkit } = require("@playwright/test");
const FILL = `#include <errno.h>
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
`;
const finished = async (page) => page.getByRole("status").getByText("Finished").waitFor({ timeout: 120_000 });
for (const [name, engine] of [["chromium", chromium], ["firefox", firefox], ["webkit", webkit]]) {
  for (const scheme of ["light", "dark"]) {
    const browser = await engine.launch();
    const page = await (await browser.newContext({ viewport: { width: 1280, height: 1100 }, colorScheme: scheme })).newPage();
    await page.goto("http://localhost:4174/");
    await page.getByLabel("main.c").fill(FILL);
    await page.getByRole("button", { name: "Run" }).click();
    await finished(page);
    const shot = (step) => page.screenshot({ path: `${outDir}/${step}-${name}-${scheme}.png` });
    await shot("1-offer");
    await page.getByRole("button", { name: "Give programs more room…" }).click();
    await shot("2-question");
    await page.getByRole("button", { name: "Give more room" }).click();
    await shot("3-done");
    await page.getByRole("button", { name: "Run" }).click();
    await page.getByRole("status").getByText("Running").waitFor({ timeout: 30_000 }).catch(() => {});
    await finished(page);
    await shot("4-spent");
    console.log(name, scheme, await page.getByRole("alert").innerText());
    await browser.close();
  }
}
