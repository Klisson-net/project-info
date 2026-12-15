// Runs the F-13 storage contracts in a real browser engine, with the platform's own TextEncoder,
// TextDecoder and Web Crypto. Fixture bytes are inlined by vite.config.ts.
import type { ProfileId, RecordId } from "@klisson/core";
import { createProfileId } from "@klisson/core";
import {
  decodeRecord, defineKindCatalogue, defineRecordKind, defineStoreInventory, KLISSON_STORES,
  memoryBackend, openRecordStore, type JsonValue, type MemoryBackend, type StorageBackend,
} from "@klisson/storage";

declare const FIXTURES: Record<string, string>;
const bytesOf = (name: string): Uint8Array =>
  Uint8Array.from(atob(FIXTURES[name] ?? ""), (c) => c.charCodeAt(0));
const same = (a: Uint8Array | undefined, b: Uint8Array) =>
  a !== undefined && a.length === b.length && a.every((x, i) => x === b[i]);

const PROFILE = "prf_5e1f0c2a9b8d4e3f7a6b5c4d3e2f1a0b" as ProfileId;
const V0 = "rec_00000000000000000000000000000a00" as RecordId;
const key = (id: string) => `profiles/${PROFILE}/records/${id}`;
const isObj = (b: JsonValue): b is Record<string, JsonValue> => typeof b === "object" && b !== null && !Array.isArray(b);
const noteKind = defineRecordKind({
  kind: "test.note", formatVersion: 2,
  migrations: [
    { from: 0, migrate: (b) => ({ title: String((b as { text: string }).text.split("\n")[0]), text: (b as { text: string }).text }) },
    { from: 1, migrate: (b) => ({ ...(b as Record<string, JsonValue>), tags: [] }) },
  ],
  check: (b) => (isObj(b) && typeof b["title"] === "string" && typeof b["text"] === "string" && Array.isArray(b["tags"]) ? [] : [{ code: "invalid-body", message: "not a note" }]),
});
const catalogue = defineKindCatalogue([noteKind]);
const inventory = defineStoreInventory([{ id: "test.notes", name: "klisson-test-notes", location: "indexeddb", content: "user-data", scope: "profile", retention: "until-erased", kinds: ["test.note"], opaqueBytes: false }]);
const open = (backend: StorageBackend, writer = "0.3.0") =>
  openRecordStore({ inventory, store: "test.notes", backends: () => backend, catalogue, writer, profile: PROFILE, random: crypto });

function crashing(inner: MemoryBackend, after: number, torn: boolean): StorageBackend {
  let n = 0;
  return { read: (k) => inner.read(k), list: (p) => inner.list(p), async swap(k, e, next) {
    if (n++ === after) { if (torn && next) await inner.swap(k, await inner.read(k), next.slice(0, next.length >> 1)); throw new Error("crash"); }
    return inner.swap(k, e, next);
  } };
}

const results: { name: string; ok: boolean; detail?: string }[] = [];
async function check(name: string, run: () => Promise<boolean | string>) {
  try { const r = await run(); results.push({ name, ok: r === true, ...(r === true ? {} : { detail: String(r) }) }); }
  catch (e) { results.push({ name, ok: false, detail: String(e) }); }
}

await check("random IDs from Web Crypto", async () => /^prf_[0-9a-f]{32}$/.test(createProfileId(crypto)));
await check("create and read back non-Latin text", async () => {
  const s = open(memoryBackend());
  const c = await s.create(noteKind, { title: "λ 中文 العربية 🙂", text: "x", tags: [] });
  if (c.status !== "ok") return c.status;
  const r = await s.read(c.record.id);
  return r.status === "ok" && (r.record.body as { title: string }).title === "λ 中文 العربية 🙂";
});
await check("older record (Klisson 0.1.0) migrates and commits", async () => {
  const m = memoryBackend([[key(V0), bytesOf("note-v0.json")]]);
  const r = await open(m).read(V0);
  return r.status === "ok" && r.migratedFrom === 0 && r.record.revision === 4 && m.entries().length === 1;
});
for (const torn of [false, true]) for (let after = 0; after < 3; after++) {
  await check(`crash at swap ${after}${torn ? " (torn write)" : ""} keeps the original, then migrates`, async () => {
    const original = bytesOf("note-v0.json");
    const m = memoryBackend([[key(V0), original]]);
    try { await open(crashing(m, after, torn)).read(V0); return "no crash"; } catch { /* expected */ }
    const kept = same(m.entries().find(([k]) => k.includes("/journal/"))?.[1], original) || same(m.entries().find(([k]) => k.includes("/records/"))?.[1], original) || decodeRecord(m.entries().find(([k]) => k.includes("/records/"))?.[1] ?? new Uint8Array(), catalogue).status === "current";
    const r = await open(m).read(V0);
    return kept && r.status === "ok" && r.record.formatVersion === 2 && m.entries().length === 1;
  });
}
for (const name of ["note-v3-future.json", "envelope-v1-future.json", "unknown-kind.json"]) {
  await check(`${name} kept byte for byte and reported`, async () => {
    const original = bytesOf(name);
    const id = (JSON.parse(new TextDecoder().decode(original)) as { id: RecordId }).id;
    const m = memoryBackend([[key(id), original]]);
    const s = open(m);
    const r = await s.read(id);
    await s.update(id, 1, { title: "t", text: "x", tags: [] });
    await s.migrateAll();
    return (r.status === "newer" || r.status === "unknown-kind") && r.writer !== undefined && same(m.entries()[0]?.[1], original) && m.entries().length === 1;
  });
}
await check("invalid UTF-8 reported, not replaced", async () => decodeRecord(new Uint8Array([0x7b, 0xff, 0x7d]), catalogue).status === "invalid");
await check("unregistered store rejected", async () => {
  try { openRecordStore({ inventory, store: "ide.drafts", backends: () => memoryBackend(), catalogue, writer: "0.3.0", profile: PROFILE, random: crypto }); return "opened"; }
  catch (e) { return (e as { code?: string }).code === "unregistered-store"; }
});
await check("Klisson inventory lists the toolchain cache", async () => KLISSON_STORES.require("toolchain.bundles").name === "klisson-toolchain");

const passed = results.filter((r) => r.ok).length;
document.getElementById("out")!.textContent = `${navigator.userAgent}\n${passed} of ${results.length} passed\n` + results.map((r) => `${r.ok ? "PASS" : "FAIL"} ${r.name}${r.detail ? ` (${r.detail})` : ""}`).join("\n");
(window as unknown as { f13: unknown }).f13 = { passed, total: results.length, results };
