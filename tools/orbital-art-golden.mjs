// 278 Referencia de tests/orbitalart278_tests.cpp: ejecuta el dibujo ORIGINAL (voyager-xdc
// v1.8.4) con un Canvas que solo anota cada fillRect ya transformado, y resume la lista.
//   node tools/orbital-art-golden.mjs <carpeta del tag v1.8.4>
// No forma parte del juego ni del CI: el CI compara el port con los resumenes ya guardados.
import fs from "node:fs";
import os from "node:os";
import path from "node:path";
import { pathToFileURL } from "node:url";
const root = process.argv[2];
if (!root) throw new Error("uso: node tools/orbital-art-golden.mjs <carpeta voyager-xdc v1.8.4>");
const dir = fs.mkdtempSync(path.join(os.tmpdir(), "vy278-"));
fs.cpSync(path.join(root, "src"), path.join(dir, "src"), { recursive: true });
fs.writeFileSync(path.join(dir, "package.json"), '{"type":"module"}');
const game = path.join(dir, "src", "game");
fs.appendFileSync(path.join(game, "alcaudon_art.js"), "\nexport { wing, beak, socket, gun, rail, rocketBody };\n");
fs.appendFileSync(path.join(game, "interceptor_art.js"), "\nexport { alienPlate, iris };\n");

class Ctx {
  constructor() { this.m = [1, 0, 0, 1, 0, 0]; this.globalAlpha = 1; this.fillStyle = "#000000"; this.stack = []; this.log = []; }
  save() { this.stack.push([[...this.m], this.globalAlpha]); }
  restore() { [this.m, this.globalAlpha] = this.stack.pop(); }
  translate(x, y) { const m = this.m; m[4] += m[0] * x + m[2] * y; m[5] += m[1] * x + m[3] * y; }
  scale(x, y) { const m = this.m; m[0] *= x; m[1] *= x; m[2] *= y; m[3] *= y; }
  rotate(q) { const c = Math.cos(q), s = Math.sin(q), [a, b, d, e] = this.m; Object.assign(this.m, [a * c + d * s, b * c + e * s, d * c - a * s, e * c - b * s]); }
  setTransform(...m) { this.m = m; }
  clearRect() {} beginPath() {} rect() {} clip() {} drawImage() {}
  fillRect(x, y, w, h) {
    if (!(w > 0) || !(h > 0)) return;
    const m = this.m, at = (u, v) => [m[0] * u + m[2] * v + m[4], m[1] * u + m[3] * v + m[5]];
    const hex = this.fillStyle.length === 4 ? "#" + [...this.fillStyle.slice(1)].map((k) => k + k).join("") : this.fillStyle;
    this.log.push([...at(x, y), ...at(x + w, y), ...at(x + w, y + h), ...at(x, y + h), parseInt(hex.slice(1), 16), this.globalAlpha]);
  }
}
globalThis.document = { createElement: () => { const c = new Ctx(); return { width: 0, height: 0, getContext: () => c }; } };
globalThis.Image = class {};
const load = (n) => import(pathToFileURL(path.join(game, n)).href);
const ship = await load("alcaudon_art.js"), foe = await load("interceptor_art.js"), fx = await load("orbital_fx.js");
// Centesimas de pixel: absorbe el ultimo digito de sen/cos entre plataformas.
const digest = (log) => {
  let h = 2166136261;
  const eat = (n) => { for (let i = 0; i < 4; i++) { h = Math.imul(h ^ (n & 255), 16777619) >>> 0; n >>= 8; } };
  for (const r of log) r.forEach((v, i) => eat(i === 8 ? v : Math.floor(v * 100 + 0.5 + 1e-6) | 0));
  return h;
};
const out = [], run = (name, paint) => { const c = new Ctx(); paint(c); out.push(`{"${name}", ${c.log.length}, ${digest(c.log)}u}`); };
run("ala lejana", (c) => ship.wing(c, true));
run("ala cercana", (c) => ship.wing(c, false));
run("morro", ship.beak);
run("encastre", ship.socket);
for (let i = 0; i < 8; i++) run("tambor " + i, (c) => ship.gun(c, i));
run("carril", ship.rail);
run("buscador", ship.rocketBody);
run("caparazon", foe.alienPlate);
[[0, 0, 0], [0.4, 0.3, 0], [1.1, 0.6, 0], [2.3, 1, 1]].forEach(([t, q, hit], i) => run("iris " + i, (c) => foe.iris(c, t, q, hit)));
for (let i = 0; i < 6; i++) run("buscador en vuelo " + i, (c) => ship.drawMissile(c, 40 + i * 3, 50, 0.195, i * 0.7 - 1.4, 1, i * 0.21));
["l", "e"].forEach((k) => { for (let i = 0; i < 4; i++) run("disparo " + k + i, (c) => fx.bolt(c, { k, x: 60.4, y: 40.6, vx: 86 * Math.cos(i), vy: 86 * Math.sin(i) }, 0, null)); });
for (let i = 0; i < 5; i++) run("impacto " + i, (c) => fx.littleHit(c, 30, 30, i * 0.22));
for (let i = 0; i < 9; i++) run("reactor " + i, (c) => fx.reactor(c, 100, 80, 0.03 + i * 0.1, i % 2 ? 1 : 0.6, i));
for (let i = 0; i < 5; i++) run("puntas " + i, (c) => foe.drawAlien(c, 200, 90, i % 2 ? 0.51 : 0.186, { time: i, charge: i * 0.24, hit: i > 3, mark: i }));
const p = [0, 0.2, 0.5, 0.7, 0.9, 1].map((q) => ship.afiladaPose(q, q * 9, q, 2)).map((q) => `{${q.wing}, ${q.top}, ${q.rail}, ${q.slide}, ${q.loaded}}`);
console.log("static const Golden GOLDEN[] = {\n " + out.join(",\n ") + "};\nstatic const PoseGolden POSES[] = {\n " + p.join(",\n ") + "};");
fs.rmSync(dir, { recursive: true });
