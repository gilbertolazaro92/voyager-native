import {
  shareLoot,
  readReceipt,
  dryFlight,
  boardTime,
} from "./boarding_ledger.js";
import { bookRecord } from "./cabinet.js";
/** Diario local del AC-01. La tirada y su liquidación pertenecen al trayecto, no al render ni al destino. */
import { makeRng, clamp } from "./util.js";
import { alcaudonRecord } from "./alcaudon_model.js";
import { enemyMetals } from "./metal_loot.js";
import { newSortie, changePhase, TRACK } from "./flight_model.js";
import { blockadePlan, nextPhase, markPhase, canLand, BLOCK_SALT } from "./blockade.js";

const count = (n) => (Number.isSafeInteger(n) && n >= 0 ? n : 0);
const natural = (b) => b?.kind === "planeta" || b?.kind === "luna";
const validPort = (s, id) =>
  typeof id === "string" &&
  Object.hasOwn(s.atlas.byId, id) &&
  s.atlas.byId[id].port;
export function readFlightLog(s, save) {
  const v = save?.flightLog?.v === 1 ? save.flightLog : null;
  // Antes de .4 no se registraba el orden de las visitas. Primero una visita comprobable; Sol como base de socorro.
  const old = [
    save?.entry?.from,
    s.starId,
    ...Object.keys(s.distant).reverse(),
  ].find(
    (id) =>
      validPort(s, id) &&
      (id === s.starId ? save?.progreso : s.distant[id])?.S0,
  );
  return {
    v: 1,
    serial: count(v?.serial),
    lastPort: validPort(s, v?.lastPort) ? v.lastPort : old || "G00",
    pending: count(v?.pending), // Chatarra pendiente desde 0.52.4; nunca se convierte en metal.
    pendingIron: count(v?.pendingIron),
    pendingCopper: count(v?.pendingCopper),
  };
}
export function eligibleLeg(s, to) {
  return (
    !!s.alcaudon?.installed &&
    natural(s.cuerpo) &&
    natural(to) &&
    to !== s.cuerpo &&
    to.id !== s.cuerpo.id &&
    s.sistema.porId[to.id] === to &&
    s.sistema.porId[s.cuerpo.id] === s.cuerpo
  );
}
// Un valor uniforme de 32 bits por número de trayecto y par ordenado. La misma ranura anterior no permite volver a tirar la misma ruta.
export function legNoise(seed, serial, from, to) {
  let k = (seed ^ Math.imul(serial, 0x85ebca6b)) >>> 0;
  for (const c of from + ">" + to)
    k = Math.imul(k ^ c.charCodeAt(0), 16777619) >>> 0;
  return makeRng(k ^ 0x91c34a6f)();
}
function frame(f) {
  if (!f || f.sim) return null;
  const {
    phase,
    age,
    clock,
    x,
    y,
    laserCD,
    rail,
    spin,
    flash,
    spawn,
    issued,
    down,
    lock,
    result,
  } = f;
  return {
    phase,
    age,
    clock,
    x,
    y,
    laserCD,
    rail,
    spin,
    flash,
    spawn,
    issued,
    down,
    ...(phase === "boarding" ? { board: readReceipt(f.board) } : {}),
    metalKills: f.metalKills,
    ...(f.siege ? { siege: { ...f.siege }, foe: f.foe, goal: f.goal } : {}),
    lock,
    result,
    foes: f.foes.map((e) => ({ ...e })),
    bolts: f.bolts.map((b) => ({ ...b })),
    sparks: f.sparks.map((p) => ({ ...p })),
  };
}
export function flightFields(s) {
  const v = s.viaje;
  return {
    flightLog: { ...s.flightLog },
    ...(v?.ticket ? { leg: { ...v.ticket, t: v.t, air: frame(s.air) } } : {}),
  };
}
// Base de órbita inmutable durante el combate. No se regenera terreno ni miniatura al disparar.
export function checkpoint(s) {
  const state = s.legBase || s.captureState();
  const rec = {
    ...state,
    wiki: bookRecord(s),
    ...flightFields(s),
    routeCheckpoint: 1,
    elapsed: s.time,
    hora: s.hora,
    alcaudon: alcaudonRecord(s.alcaudon),
    rigSeen: !!s.rigSeen,
    inventory: s.inventario.toJSON(),
    cargo: s.bodega.toJSON(),
  };
  if (!s.viaje?.ticket) delete rec.leg;
  return s.game.crew?.active ? s.game.crew.seal(true) : s.game.saves.crossing(rec);
}
export function issueTicket(s, dest) {
  if (!eligibleLeg(s, dest)) return true;
  const log = s.flightLog,
    serial = log.serial + 1;
  const signal = legNoise(s.sistema.seed, serial, s.cuerpo.id, dest.id),
    siege = siegeOf(s, dest);
  s.legBase = s.captureState();
  log.serial = serial;
  s.viaje.ticket = {
    v: 1,
    star: s.starId,
    from: s.cuerpo.id,
    to: dest.id,
    serial,
    // 1.6.2 · La fortaleza con defensas pendientes siempre presenta asalto; el azar de
    // contacto sigue mandando en los mundos normales.
    contact: signal < 0.25 || !!siege?.phase,
    formation: Math.floor(signal * 4096) % 3,
    // 1.6.2 · Fase del bloqueo que se libra en este trayecto, si el destino es fortaleza.
    // Se guarda la fase, no el enemigo ni la cuenta: se releen del cuerpo al reanudar.
    ...(siege?.phase ? { siege: { body: dest.id, key: siege.phase.key } } : {}),
    settled: "",
  };
  if (checkpoint(s)) return true;
  log.serial--;
  s.legBase = null;
  s.viaje = null;
  s.hud.toast(
    s.game.i18n.language === "en"
      ? "Not underway: local save unavailable"
      : "Sin salida: no se pudo guardar",
    "#ffba85",
    4,
  );
  return false;
}
/** Cuenta de enemigos del asalto: la fase del bloqueo o, si no es fortaleza, la de siempre. */
const goalOf = (f) => Math.max(1, Math.min(TRACK.goal * 4, f.goal || TRACK.goal));

/** 1.6.2 · Asedio en curso sobre un cuerpo fortaleza, o `null` si la órbita es normal. */
export function siegeOf(s, body = s.viaje?.destino) {
  const plan = blockadePlan(s.sistema, body);
  if (!plan) return null;
  const phase = nextPhase(s.progreso, plan);
  return { plan, phase, body };
}

export function makeContact(s) {
  const f = newSortie();
  f.sim = false;
  f.stock = s.alcaudon;
  f.formation = s.viaje.ticket.formation;
  // El asalto se nombra con lo que toca de verdad: fase del bloqueo, no un «contacto» cualquiera.
  const siege = siegeOf(s);
  if (siege?.phase) {
    f.siege = { body: siege.plan.body, key: siege.phase.key, foe: siege.phase.foe };
    f.foe = siege.phase.foe;
    f.goal = siege.phase.count;
  }
  changePhase(f, "alert");
  s.air = f;
  return f;
}
const bounded = (n, lo, hi, def = lo) =>
  Number.isFinite(n) ? clamp(n, lo, hi) : def;
const numKeys = (obj, keys) =>
  !!obj && keys.every((k) => Number.isFinite(obj[k]));
function readFrame(s, rec) {
  const f = makeContact(s);
  if (
    !rec ||
    !["alert", "morph", "fly", "hold", "result", "boarding"].includes(rec.phase)
  )
    return;
  f.phase = rec.phase === "fly" ? "hold" : rec.phase; // Cargar no deja al piloto bajo fuego antes de reanudar.
  if (f.phase === "boarding") f.board = readReceipt(rec.board);
  f.age = bounded(rec.age, 0, 1e8);
  f.clock = bounded(rec.clock, 0, 1e8);
  f.x = bounded(rec.x, 31, 158, 81);
  f.y = bounded(rec.y, 39, 182, 108);
  for (const [k, hi] of [
    ["laserCD", 0.18],
    ["rail", TRACK.reload],
    ["spin", 6.284],
    ["flash", 0.32],
    ["spawn", 2],
  ])
    f[k] = bounded(rec[k], 0, hi);
  // El asedio se lee antes de contar: la cuenta del asalto no es la del contacto suelto.
  if (rec.siege && typeof rec.siege.body === "string" && ["ships", "sats", "guns"].includes(rec.siege.key)) {
    const live = siegeOf(s);
    f.siege = { body: rec.siege.body, key: rec.siege.key, foe: live?.phase?.foe || "nave" };
    f.foe = f.siege.foe;
    f.goal = live?.phase?.count || f.goal;
  }
  f.issued = Math.min(goalOf(f), count(rec.issued));
  f.down = Math.min(f.issued, count(rec.down));
  f.metalKills = Math.min(f.down, count(rec.metalKills)); // Bajas anteriores a 0.52.5 ya resueltas.
  f.foes = (Array.isArray(rec.foes) ? rec.foes : [])
    .slice(0, goalOf(f))
    .filter(
      (e) =>
        numKeys(e, ["id", "x", "y", "home", "age", "shot", "life", "flash"]) &&
        Number.isInteger(e.id) &&
        e.id >= 0 &&
        e.id < f.issued &&
        e.life > 0 &&
        e.life <= 4,
    )
    .map((e) => ({ ...e }));
  f.bolts = (Array.isArray(rec.bolts) ? rec.bolts : [])
    .slice(0, 64)
    .filter(
      (b) =>
        ["l", "m", "e"].includes(b?.k) && numKeys(b, ["x", "y", "vx", "vy"]),
    )
    .map((b) => ({ ...b }));
  f.sparks = (Array.isArray(rec.sparks) ? rec.sparks : [])
    .slice(0, 8)
    .filter((p) => numKeys(p, ["x", "y", "t"]))
    .map((p) => ({ ...p }));
  f.lock = Number.isInteger(rec.lock) ? rec.lock : null;
  f.result = s.alcaudon.hull <= 0 ? "lost" : f.down >= goalOf(f) ? "won" : "";
  if (f.phase === "result" && !f.result) f.phase = "hold";
  if (f.result && f.phase !== "alert") f.phase = "result";
  f.blocked = true;
  f.focus = 0;
  f.rects = [];
}
export function restoreLeg(s, save) {
  const r = save?.leg,
    dst = s.sistema.porId[r?.to];
  if (
    r?.v !== 1 ||
    r.star !== s.starId ||
    r.from !== s.cuerpo.id ||
    r.serial !== s.flightLog.serial ||
    !eligibleLeg(s, dst) ||
    !s.ship.aboard ||
    typeof r.contact !== "boolean"
  )
    return false;
  const ticket = {
    v: 1,
    star: r.star,
    from: r.from,
    to: r.to,
    serial: r.serial,
    contact: r.contact,
    formation: Math.min(2, count(r.formation)),
    ...(r.siege && typeof r.siege.body === "string" && ["ships", "sats", "guns"].includes(r.siege.key)
      ? { siege: { body: r.siege.body, key: r.siege.key } }
      : {}),
    settled:
      r.contact && ["won", "retired", "lost", "boarded"].includes(r.settled)
        ? r.settled
        : "",
  };
  s.legBase = s.captureState();
  s.viaje = {
    destino: dst,
    t: bounded(r.t, 0, 1.7),
    dur: 1.7,
    nombre: dst.name,
    tint: dst.tint,
    ticket,
  };
  if (ticket.contact && !ticket.settled && r.air) readFrame(s, r.air);
  return true;
}
const SALVAGE = [
  ["scrap", "pending"],
  ["iron", "pendingIron"],
  ["copper", "pendingCopper"],
];
export function heldSalvage(log) {
  return log ? log.pending + log.pendingIron + log.pendingCopper : 0;
}
export function unloadSalvage(s) {
  const log = s.flightLog;
  if (!heldSalvage(log)) return;
  for (const [id, key] of SALVAGE) {
    if (!log[key]) continue;
    log[key] -= s.inventario.add(id, log[key], true);
    if (log[key]) log[key] -= s.bodega.add(id, log[key], true);
  }
}
// Premio e itinerario resuelto entran en la MISMA escritura. Si falla, seguimos en el panel sin haber entregado nada.
export function settleLeg(s, outcome) {
  const v = s.viaje,
    f = s.air,
    k = v?.ticket;
  if (!k?.contact || k.settled || !f || f.sim) return false;
  if (
    outcome === "boarded"
      ? f.phase !== "boarding" || !f.board || f.age < boardTime(s)
      : outcome === "retired"
        ? !["hold", "alert"].includes(f.phase) ||
          (!f.stock.laser && !f.stock.missiles && f.stock.hull > 0)
        : !["won", "lost"].includes(outcome) ||
          f.phase !== "result" ||
          f.result !== outcome
  )
    return false;
  const inv = s.inventario.toJSON(),
    hold = s.bodega.toJSON(),
    previousLog = { ...s.flightLog },
    regBefore = s.progreso,
    before = v.t;
  if (outcome === "won") {
    s.flightLog.pending += 3;
    const parts = enemyMetals(f.metalKills);
    s.flightLog.pendingIron += parts.iron;
    s.flightLog.pendingCopper += parts.copper;
    unloadSalvage(s);
  }
  k.settled = outcome;
  // 1.6.2 · Fase cerrada: se apunta por cuerpo y no se repite. El registro viaja en el progreso,
  // así que la ficha, el sello y el próximo asalto leen lo mismo que se acaba de guardar.
  if (f.siege && outcome === "won")
    s.progreso = markPhase(s.progreso, blockadePlan(s.sistema, s.sistema.porId[f.siege.body]), f.siege.key);
  v.t = Math.max(0.57, v.t);
  s.air = null;
  if (checkpoint(s)) return true;
  s.air = f;
  k.settled = "";
  s.progreso = regBefore;
  v.t = before;
  s.inventario.load(inv);
  s.bodega.load(hold);
  Object.assign(s.flightLog, previousLog);
  f.saveError = true;
  return false;
}
/** La escritura incluye recibo y ambas pilas. Si falla, se revierten juntas y el reintento no sortea nada. */
export function beginBoarding(s) {
  const f = s.air,
    k = s.viaje?.ticket;
  if (
    !f ||
    f.sim ||
    !k?.contact ||
    k.settled ||
    !["alert", "fly", "hold"].includes(f.phase) ||
    f.stock.hull <= 0 ||
    f.down >= TRACK.goal ||
    !dryFlight(f) ||
    f.board
  )
    return false;
  const inv = s.inventario,
    hold = s.bodega,
    old = [inv.toJSON(), hold.toJSON()],
    a = shareLoot(inv),
    b = shareLoot(hold),
    phase = f.phase,
    age = f.age;
  inv.load(a.next);
  hold.load(b.next);
  f.board = { pack: a.take, hold: b.take };
  changePhase(f, "boarding");
  if (checkpoint(s)) {
    f.saveError = f.boardRetry = false;
    if(boardTime(s)>1)s.game.audio.play('boardApproach',.66,.46);else s.game.audio.play('boardClamp',.49);
    return true;
  }
  inv.load(old[0]);
  hold.load(old[1]);
  delete f.board;
  f.phase = phase;
  f.age = age;
  f.saveError = f.boardRetry = true;
  f.rects = [];
  return false;
}
export function warpLabel(s) {
  const v = s.viaje,
    k = v?.ticket;
  if (!k) return v;
  if (k.settled === "retired" || k.settled === "boarded")
    return {
      ...v,
      destino: s.cuerpo,
      nombre: s.cuerpo.name,
      tint: s.cuerpo.tint,
    };
  if (k.settled === "lost") {
    const port = v.towView || (v.towView = s.towYard());
    return {
      ...v,
      destino: port,
      nombre: port.name + " / D0",
      tint: port.tint,
    };
  }
  return v;
}
