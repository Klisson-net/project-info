// Scratch (REL-12 evidence): screenshot a page of the public repository as GitHub renders it.
// Usage: node github-shot.cjs <url> <out.png> [height]
const { chromium } = require("playwright");
const [url, out, height = "2200"] = process.argv.slice(2);
(async () => {
  const browser = await chromium.launch();
  const page = await browser.newPage({ viewport: { width: 1280, height: Number(height) }, deviceScaleFactor: 2, colorScheme: "light" });
  const response = await page.goto(url, { waitUntil: "networkidle", timeout: 60000 });
  console.log("status", response && response.status());
  await page.waitForSelector("article.markdown-body, .markdown-body", { timeout: 30000 });
  await page.screenshot({ path: out, fullPage: false });
  await browser.close();
})().catch((e) => { console.error(String(e)); process.exit(1); });
