import { chromium, firefox, webkit } from "@playwright/test";
const html = `<script>
window.measure = (n, mode) => new Promise((resolve) => {
  const code = \`onmessage = (e) => { const {n, mode} = e.data; const t0 = performance.now();
    let pending = [], last = t0;
    for (let i = 0; i < n; i++) { const b = new Uint8Array(12).fill(65+i%26);
      if (mode === 'each') postMessage({kind:'output', chunks:[{stream:'stdout', bytes:b}]});
      else { pending.push(b); const now = performance.now(); if (now - last >= 16) { postMessage({kind:'output', chunks: pending.map(bytes=>({stream:'stdout',bytes}))}); pending = []; last = now; } }
    }
    if (pending.length) postMessage({kind:'output', chunks: pending.map(bytes=>({stream:'stdout',bytes}))});
    postMessage({kind:'done', workerMs: performance.now() - t0}); }\`;
  const w = new Worker(URL.createObjectURL(new Blob([code])));
  let received = 0, handlerMs = 0, longest = 0; const t0 = performance.now();
  w.onmessage = (e) => { const s = performance.now();
    if (e.data.kind === 'output') received += e.data.chunks.length;
    else { resolve({ workerMs: e.data.workerMs, received, handlerMs, longest, wallMs: performance.now() - t0 }); }
    const d = performance.now() - s; handlerMs += d; };
  w.postMessage({n, mode});
});
</script>`;
for (const [name, type] of [["chromium", chromium], ["firefox", firefox], ["webkit", webkit]]) {
  const b = await type.launch(); const p = await b.newPage(); await p.setContent(html);
  for (const mode of ["each", "batched"]) for (const n of [10000, 100000]) {
    const r = await p.evaluate(([n, mode]) => window.measure(n, mode), [n, mode]);
    console.log(name, mode, n, JSON.stringify(Object.fromEntries(Object.entries(r).map(([k,v]) => [k, Math.round(v)]))));
  }
  await b.close();
}
