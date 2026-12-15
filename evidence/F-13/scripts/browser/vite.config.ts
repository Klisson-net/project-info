import { readdirSync, readFileSync } from "node:fs";
import { defineConfig } from "vite";
const repo = process.env.REPO!;
const dir = `${repo}/packages/storage/fixtures/records`;
const fixtures = Object.fromEntries(readdirSync(dir).map((n) => [n, readFileSync(`${dir}/${n}`).toString("base64")]));
export default defineConfig({
  define: { FIXTURES: JSON.stringify(fixtures) },
  resolve: { alias: { "@klisson/core": `${repo}/packages/core/src/index.ts`, "@klisson/storage": `${repo}/packages/storage/src/index.ts` } },
  build: { target: "es2022", outDir: process.env.OUT!, emptyOutDir: true },
});
