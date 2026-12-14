// Scratch (REL-12 evidence): screenshot one section of COVERAGE.md as GitHub renders it.
// Usage: node github-shot-annex.cjs <url> <out.png> <heading text> [height]
const { chromium } = require("playwright");
const [url, out, heading, height = "2400"] = process.argv.slice(2);
(async () => {
  const browser = await chromium.launch();
  const page = await browser.newPage({ viewport: { width: 1280, height: Number(height) }, deviceScaleFactor: 2, colorScheme: "light" });
  await page.goto(url, { waitUntil: "networkidle", timeout: 60000 });
  const h = page.locator(".markdown-body h2, .markdown-body h3", { hasText: heading }).first();
  await h.scrollIntoViewIfNeeded();
  await page.evaluate(() => window.scrollBy(0, -10));
  const box = await h.boundingBox();
  await page.evaluate((y) => window.scrollTo(0, window.scrollY + y - 20), box.y);
  await page.screenshot({ path: out });
  await browser.close();
})().catch((e) => { console.error(String(e)); process.exit(1); });
