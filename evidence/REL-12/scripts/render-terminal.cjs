// Scratch (REL-12 evidence): renders a terminal transcript (text file) as a PNG.
// Lines starting with "$ " are shown as commands. Usage:
//   node render-terminal.cjs <transcript.txt> <out.png> <title> [width] [columns]
const { chromium } = require("playwright");
const fs = require("fs");
const [file, out, title, width = "1200", columns = "1"] = process.argv.slice(2);
const esc = (s) => s.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;");
const lines = fs.readFileSync(file, "utf8").replace(/\n$/, "").split("\n");
const body = lines
  .map((line) => {
    if (line.startsWith("$ ")) return `<span class="cmd"><span class="prompt">$</span> ${esc(line.slice(2))}</span>`;
    if (/^(FAIL|BUILD-FAIL|DIFF|  FAIL-TEST)/.test(line) || /×/.test(line)) return `<span class="bad">${esc(line)}</span>`;
    if (/^(PASS|All labs passed|All checks passed|precommit OK)|✓| exit 0 |identical/.test(line)) return `<span class="good">${esc(line)}</span>`;
    if (/^(===|---)/.test(line)) return `<span class="head">${esc(line)}</span>`;
    return esc(line);
  })
  .join("\n");
const html = `<!doctype html><meta charset="utf-8"><style>
body{margin:0;background:#1e1e2e;font:13px/1.45 "DejaVu Sans Mono",monospace;color:#cdd6f4}
.bar{background:#313244;color:#bac2de;padding:7px 14px;font:12px sans-serif;display:flex;gap:8px;align-items:center}
.dot{width:11px;height:11px;border-radius:50%;display:inline-block}
pre{margin:0;padding:12px 16px;white-space:pre-wrap;word-break:break-word;column-count:${columns};column-gap:28px}
.cmd{color:#f9e2af}.prompt{color:#a6e3a1}.good{color:#a6e3a1}.bad{color:#f38ba8}.head{color:#89b4fa}
</style><div class="bar"><span class="dot" style="background:#f38ba8"></span><span class="dot" style="background:#f9e2af"></span><span class="dot" style="background:#a6e3a1"></span>&nbsp;${esc(title)}</div><pre>${body}</pre>`;
(async () => {
  const browser = await chromium.launch();
  const page = await browser.newPage({ viewport: { width: Number(width), height: 200 }, deviceScaleFactor: 2 });
  await page.setContent(html);
  await page.screenshot({ path: out, fullPage: true });
  await browser.close();
})();
