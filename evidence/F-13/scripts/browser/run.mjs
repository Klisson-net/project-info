// node run.mjs <dist dir> : serves the built page and runs it in Chromium, Firefox and WebKit.
import { createServer } from "node:http";
import { readFileSync } from "node:fs";
import { extname, join } from "node:path";
import { chromium, firefox, webkit } from "@playwright/test";
const dist = process.argv[2];
const types = { ".html": "text/html", ".js": "text/javascript" };
const server = createServer((req, res) => {
  const path = join(dist, req.url === "/" ? "index.html" : req.url.split("?")[0]);
  let body;
  try { body = readFileSync(path); } catch { res.writeHead(404); res.end(); return; }
  res.writeHead(200, { "content-type": types[extname(path)] ?? "application/octet-stream" });
  res.end(body);
}).listen(0, "127.0.0.1");
await new Promise((r) => server.once("listening", r));
const url = `http://127.0.0.1:${server.address().port}/`;
let failures = 0;
for (const [name, engine] of [["chromium", chromium], ["firefox", firefox], ["webkit", webkit]]) {
  const browser = await engine.launch();
  const page = await browser.newPage();
  await page.goto(url);
  const result = await page.waitForFunction(() => window.f13, null, { timeout: 30000 }).then((h) => h.jsonValue());
  console.log(`== ${name} ${browser.version()}`);
  console.log(await page.locator("#out").textContent());
  await page.screenshot({ path: join(process.env.SHOTS, `${name}.png`) });
  if (result.passed !== result.total) failures += 1;
  await browser.close();
}
server.close();
process.exit(failures);
