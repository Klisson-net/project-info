// WEB-09 evidence: screenshots of the built IDE after each scenario, in each engine.
// Usage: node screens.mjs <apps/ide dir> <out dir>  (a `vite preview` must serve dist on :4174)
import { createRequire } from "node:module";
import { writeFileSync } from "node:fs";
const [ideDir, outDir] = process.argv.slice(2);
const require = createRequire(`${ideDir}/package.json`);
const { chromium, firefox, webkit } = require("@playwright/test");

const SCENARIOS = {
  "own-folder": `#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

static void try_open(const char *path) {
    FILE *file = fopen(path, "r");
    printf("%s: %s\\n", path, file != NULL ? "opened" : strerror(errno));
    if (file != NULL) fclose(file);
}

int main(void) {
    FILE *out = fopen("notes.txt", "w");
    fputs("written by the program\\n", out);
    fclose(out);
    try_open("notes.txt");
    try_open("../notes.txt");
    try_open("/../../etc/passwd");
    try_open("/etc/passwd");
    DIR *folder = opendir("/");
    for (struct dirent *entry; (entry = readdir(folder)) != NULL;)
        printf("in /: %s\\n", entry->d_name);
    closedir(folder);
    return 0;
}
`,
  "network-refused": `#include <stdio.h>
#include <sys/socket.h>

int main(void) {
    puts("never printed");
    char buffer[8];
    return (int)recv(0, buffer, sizeof buffer, 0);
}
`,
  "javascript-import-refused": `__attribute__((import_module("env"), import_name("fetch")))
int fetch(const char *url);

int main(void) {
    return fetch("https://example.org/");
}
`,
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
};

const summary = [];
for (const [name, engine] of [["chromium", chromium], ["firefox", firefox], ["webkit", webkit]]) {
  const browser = await engine.launch();
  const context = await browser.newContext({ viewport: { width: 1280, height: 1500 } });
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
    const files = await page.locator("ul.files li").allTextContents();
    const output = await page.locator("pre.output").textContent();
    const file = `${outDir}/${scenario}-${name}.png`;
    await page.screenshot({ path: file, fullPage: true });
    summary.push({ engine: name, version: browser.version(), scenario, ms, status, files, output });
    console.log(name, scenario, ms, "ms:", status);
  }
  await browser.close();
}
writeFileSync(`${outDir}/screens.json`, JSON.stringify(summary, null, 2));
