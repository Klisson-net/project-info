import { createRequire } from "node:module";
const require = createRequire("/home/user/website_ide/apps/ide/package.json");
const { chromium } = require("@playwright/test");
const browser = await chromium.launch();
const page = await browser.newPage({ viewport: { width: 1200, height: 400 }, deviceScaleFactor: 2 });
for (const name of ["1-e2e-all-engines", "2-unit-tests-web-08", "3-real-time-and-faults"]) {
  await page.goto(`file:///tmp/w8/raised/term/${name}.html`);
  await page.screenshot({ path: `/tmp/w8/raised/terminal/${name}.png`, fullPage: true });
}
await browser.close();
