import {boardingView} from './boarding_art.js';
/** Vista orbital y perfil lateral jugable. El casco, la cabina y la deriva son los de NaveAlondra; no una imagen cinematográfica. */
import { drawText, makeCanvas } from "./assets.js";
import { block as R, plate, shorten } from "./panel_ink.js";
import { L } from "./land_ink.js";
import { rigCamera, rigSlate, fighterArt } from "./flight_rig.js";
import { contactPanel } from "./contact_art.js";
import { drawAlien, ESCORT_SCALE } from "./interceptor_art.js";
import { bolt, littleHit, reactor } from "./orbital_fx.js";
import { observeFlight } from "./flight_visual.js";
import { TRACK } from "./flight_model.js";
const night = "#101c2b",
  ink = "#172c37",
  steel = "#516d77",
  pale = "#ede4cc",
  mint = "#9edccf",
  ice = "#c9f7ed",
  orange = "#eda56d";
let sky;
function backdrop(c, t) {
  if (!sky) {
    sky = makeCanvas(400, 210);
    const b = sky.getContext("2d");
    R(b, 0, 0, 400, 210, night);
    for (let i = 0; i < 14; i++) R(b, 0, 30 + i * 13, 400, 14, `rgb(${16 + i},${29 + i},${43 + i})`);
    // Amanecer sobre el limbo de un gigante: bandas recortadas por el círculo y paralaje en las estrellas delanteras.
    for (let y = 44; y < 210; y++) {
      const dy = y - 306,
        r = 250,
        off = Math.sqrt(Math.max(0, r * r - dy * dy));
      if (dy < -r) continue;
      const x = Math.round(377 - off),
        wid = Math.round(off * 2);
      R(b, x, y, wid, 1, y % 17 < 3 ? "#394654" : "#334351");
      R(b, x, y, Math.min(wid, 3), 1, "#6a7778");
      if (wid > 8) R(b, x + 3, y, 4, 1, "#485863");
      if (wid > 19) {
        const k = Math.sin(y * 0.09) + Math.cos(y * 0.04);
        R(b, x + 10, y, Math.max(0, Math.min(wid - 20, 10 + k * 7)), 1, "#3f505b");
      }
    }
    for (let i = 0; i < 160; i++) {
      const x = (i * 137 + 17 * i * i) % 397,
        y = (i * 83 + 13 * i * i) % 201;
      if ((x - 377) ** 2 + (y - 306) ** 2 < 250 ** 2) continue;
      R(b, x, y, i % 9 === 0 ? 2 : 1, 1, i % 6 === 0 ? "#aab8b8" : "#5b7180");
    }
  }
  c.drawImage(sky, 0, 0);
  for (let i = 0; i < 26; i++) {
    const x = (((i * 71 - t * (8 + (i % 4) * 7)) % 410) + 410) % 410;
    R(c, x, (23 + i * 67) % 197, 1 + (i % 3), 1, i % 3 ? "#586d79" : "#98b4b3");
  }
}
function drone(c, e, lock, live) {
  const x = Math.round(e.x),
    y = Math.round(e.y);
  drawAlien(c, x, y, ESCORT_SCALE, {
    time: e.age,
    charge: Math.max(0, 1 - e.shot / 0.55),
    hit: e.flash,
    mark: live ? e.id : null,
  });
  if (e.flash > 0) littleHit(c, x - 6, y, 1 - e.flash / 0.16);
  if (!lock) return;
  c.save();
  c.translate(x, y);
  for (const sign of [-1, 1]) {
    R(c, -16, sign * 10, 4, 1, mint);
    R(c, 12, sign * 10, 4, 1, mint);
    R(c, -16, sign * 10 - (sign > 0 ? 2 : 0), 1, 3, mint);
    R(c, 15, sign * 10 - (sign > 0 ? 2 : 0), 1, 3, mint);
  }
  c.restore();
}
function info(c, w, h, s, f, a) {
  const en = s.game.i18n.language === "en",
    t = (es, eng) => (en ? eng : es);
  const fix = (txt, x, y, col = pale) => drawText(c, txt, x, y, col);
  R(c, 0, 0, w, 18, ink);
  fix(f.sim ? "SIM / 03" : "AC / 01", 6, 6, mint);
  const compact = w < 330;
  let bx = compact ? 61 : 84;
  for (const [name, val, max, col] of [
    [en ? "H" : "C", a.hull, 100, orange],
    [en ? "S" : "E", a.shield, 50, mint],
  ]) {
    fix(name, bx, 6);
    R(c, bx + 7, 6, compact ? 21 : 30, 5, steel);
    R(c, bx + 7, 6, ((compact ? 21 : 30) * val) / max, 5, col);
    bx += compact ? 33 : 43;
  }
  drawText(c, "A " + a.laser + "  B " + a.missiles, w - 6, 6, pale, 1, "right");
  if (f.phase === "fly") {
    const text = f.down + " / " + TRACK.goal + "  " + (f.sim ? t("Ecos", "Echoes") : t("Contactos", "Contacts"));
    drawText(c, text, w - 5, h - 11, ice, 1, "right");
    if (a.laser === 0 && a.missiles === 0)
      drawText(c, t("Sin munición: pausa", "Empty: pause"), w / 2, 23, orange, 1, "center");
  }
}
function panel(c, w, h, s, f, v) {
  const en = s.game.i18n.language === "en",
    t = (a, b) => (en ? b : a);
  const brief = f.phase === "brief",
    paused = f.phase === "hold",
    W = Math.min(300, w - 12),
    H = Math.min(106, h - 32),
    x = (w - W) >> 1,
    y = (h - H + 8) >> 1;
  const title = brief
    ? t("Simulador de vuelo", "Flight simulator")
    : paused
      ? t("Vuelo en pausa", "Flight paused")
      : f.result === "won"
        ? t("Sector despejado", "Sector clear")
        : t("Fin de la práctica", "End of exercise");
  plate(c, { x, y, w: W, h: H }, ink, steel);
  R(c, x + 3, y + 3, W - 6, 17, "#2b454b");
  drawText(c, "M-02   /   " + t("Entrenamiento", "Training"), x + 9, y + 8, mint);
  drawText(c, shorten(title, W - 18), x + 9, y + 28, pale, W > 250 ? 2 : 1);
  let a = brief
    ? t("Stick o flechas: mover", "Stick or arrows: move")
    : t("Depósitos reales intactos", "Ship reserves unchanged");
  let b = brief
    ? t("A / Esp: láser   B / X: misil", "A / Space: laser   B / X: missile")
    : t("Sin coste ni recompensa.", "No cost or reward.");
  const last = f.phase === "result" && f.result === "won" && v.reactors[v.reactors.length - 1];
  const scope = last && W >= 235 && H >= 92 ? 48 : 0;
  drawText(c, shorten(a, W - 18 - scope), x + 9, y + 49, ice);
  drawText(c, shorten(b, W - 18 - scope), x + 9, y + 61, pale);
  if (scope) {
    c.save();
    c.beginPath();
    c.rect(x + W - 54, y + 42, 46, 28);
    c.clip();
    reactor(c, x + W - 31, y + 55, v.time - last.start, 0.65, last.seed);
    c.restore();
  }
  const opts =
    brief || paused
      ? [
          [brief ? "start" : "resume", brief ? t("Volar", "Fly") : t("Seguir", "Resume")],
          ["exit", t("Salir", "Leave")],
        ]
      : [["exit", t("Volver al muelle", "Back to dock")]];
  const bw = Math.floor((W - 14) / opts.length);
  f.rects = opts.map(([key, label], i) => {
    const r = { key, x: x + 6 + i * (bw + 2), y: y + H - 25, w: bw, h: 19 };
    plate(c, r, f.focus === i ? "#38534e" : night, f.focus === i ? mint : steel);
    drawText(c, label, r.x + bw / 2, r.y + 6, pale, 1, "center");
    return r;
  });
}
export function flightView(c, w, h, s) {
  const f = s.air,
    a = f.stock;
  if (f.saveError) {
    R(c, 0, 0, w, h, night);
    contactPanel(c, w, h, s, f);
    return;
  }
  if(f.phase==='boarding'){boardingView(c,w,h,s,f,fighterArt);return;}
  c.save();
  c.scale(w / 400, h / 210);
  c.imageSmoothingEnabled = false;
  backdrop(c, f.clock + (f.phase === "morph" ? f.age : 0));
  if (f.phase === "morph") {
    const cam = rigCamera(f);
    fighterArt(c, cam.x, cam.y, cam.k, f, a, cam.p, s.ship?.livery);
    c.restore();
    rigSlate(c, w, h, s, f);
    return;
  }
  fighterArt(c, f.x, f.y, 1, f, a, f.phase === "alert" ? 0 : 1,s.ship?.livery);
  for (const e of f.foes) drone(c, e, a.missiles > 0 && e.id === f.lock, !f.sim);
  const v = observeFlight(f);
  for (const b of f.bolts) bolt(c, b, f.clock, v.trails.get(b));
  for (const z of v.reactors) reactor(c, z.x, z.y, v.time - z.start, 1, z.seed);
  if (!f.sim)
    for (const p of f.sparks)
      if (p.metal) drawText(c, "+1 Fe  +1 Cu", Math.min(358, p.x), p.y - 15 - p.t * 12, mint, 1, "center");
  if (f.flash > 0.14) {
    L(c, f.x - 22, f.y - 10, f.x - 26, f.y, mint);
    L(c, f.x - 26, f.y, f.x - 22, f.y + 9, ice);
  }
  c.restore();
  info(c, w, h, s, f, a);
  if (f.phase === "fly") {
    s.game.touch.render(c);
    if (!s.game.touch.enabled || s.game.controls.usingPad) drawText(c, "ESC / START", 6, h - 11, steel);
  } else if (f.sim) panel(c, w, h, s, f, v);
  else contactPanel(c, w, h, s, f, v);
}
