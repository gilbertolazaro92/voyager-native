/** 1.6.3 · Combate y cofres DENTRO de la estación fortaleza.
 *
 * El recorrido a pie (`yard_visit.js`) no cambia de forma: se sigue caminando en corte
 * lateral, de puerta en puerta. Lo que añade este módulo es la guarnición de cada sala
 * de servicio y sus cofres, con las tres reglas que pidió el autor:
 *
 *  - **Sin apuntar**: el vigía se planta en su sala y dispara al traje cuando lo tiene a
 *    tiro. Se responde con el gatillo del traje, en el modo FUEGO de siempre, con el
 *    mismo daño y el mismo sobrecalentamiento del cargador (1.6.0).
 *  - **Lo derrotado no se repite**: la sala limpia se apunta en la ficha del cuerpo.
 *  - **Botín propio**: munición del Alcaudón y una pieza rara por cofre (`fortBox`).
 *
 * Todo el estado del combate es derivable del registro guardado; lo efímero (el pulso en
 * vuelo, el fogonazo) vive aquí y nunca entra en la partida.
 */
import { clamp } from "./util.js";
import { strikeSuit } from "./field_combat.js";
import { fortGuards, fortChests, openedBoxes, cleanedRooms, markInside } from "./fort_inside.js";

/** Alcance del vigía y su cadencia. Mismas cifras que el centinela de ruinas. */
export const RANGE = 78 * 1.1;
export const HIT = 16;
const WIND = 0.62,
  REST = 0.78,
  PULSE = 420,
  REACH = 96;

/**
 * Guarnición viva de la sala, o `null` si la sala no tiene guarnición o ya está limpia.
 *
 * El plano sólo dice cuántos vigías hay y cuánta vida tienen. La vida que se lleva
 * gastada vive en la visita (`y.fortHp`), porque dañar a un vigía no toca la ficha
 * guardada: sólo cerrar la sala se apunta, y eso es lo que no se repite.
 */
export function guardHere(y) {
  if (!y?.def?.fortress || y.stage !== "walk") return null;
  const spec = fortGuards(y.def, y.body).guards[y.node];
  if (!spec) return null;
  const st = (y.fortHp ||= {}),
    hp = Number.isFinite(st[y.node]) ? st[y.node] : spec.hp;
  return hp > 0 ? { room: y.node, max: spec.max, n: spec.n, hp, hurt(v) { st[y.node] = v; } } : null;
}

/** Estado efímero del vigía (nunca se guarda). */
function zed(y) {
  return y.fortGuard?.room === y.node
    ? y.fortGuard
    : (y.fortGuard = { room: y.node, t: 0, mode: "scan", left: 0, facing: -1, glow: 0, stung: 0, pulse: null, mark: 0 });
}

/** Lo que hay al alcance del traje, en coordenadas de la sala. */
export function fortNear(y) {
  if (!y?.def?.fortress || y.stage !== "walk") return null;
  const x = y.eva.x,
    g = guardHere(y),
    chests = fortChests(y.def, y.body) || [],
    opened = openedBoxes(y.progresoRecord, y.body?.id, chests.length);
  if (g) {
    const spec = y.cell?.anchors?.find((a) => a.kind === "fixture-01"),
      slot = guardSlot(y);
    if (Math.abs(slot - x) <= 46) return { to: "guard", x: slot };
  }
  for (const c of chests) {
    if (c.room !== y.node || opened.includes(c.ix)) continue;
    if (Math.abs(c.x - x) <= 26) return { to: "box", x: c.x, box: c.ix };
  }
  return null;
}

/** Puesto del vigía dentro de la sala: desplazado del anclaje para no tapar el mostrador. */
export function guardSlot(y) {
  const n = y.cell,
    a = (n?.anchors || []).find((q) => q.kind === "fixture-01") || { x: Math.round(n.width / 2) };
  const room = y.node;
  // La armería y el taller de naves muestran mostrador ancho: el vigía se separa 74 px
  // hacia el lado con más suelo libre.
  const side = a.x > n.width / 2 ? -1 : 1;
  return clamp(Math.round(a.x + side * 74), 26, n.width - 26);
}

/** Nombres de lo que se ve por pantalla. */
function toast(s, key, col = "#ffd9a8", life = 2.1) {
  s.hud?.toast?.(s.game.i18n.t(key), col, life);
}

/**
 * Un paso de la guarnición. Devuelve `true` si el estado de la fortaleza cambió este
 * fotograma (sala limpia o traje en el suelo), para que quien llama sepa que hay algo
 * que guardar.
 */
export function stepFort(s, y, dt, held) {
  // Banco de pruebas: sala cerrada sin gastar el cargador (`game.fortAutoClear`).
  if (s?.game?.fortAutoClear === true && y?.def?.fortress && guardHere(y)) {
    const g = guardHere(y);
    g.hp = 0;
    g.hurt(0);
    s.progreso = markInside(s.progreso, y.body.id, { room: y.node });
    y.progresoRecord = s.progreso[y.body.id];
    return true;
  }
  if (!y?.def?.fortress) return false;
  const g = guardHere(y);
  if (!g || y.stage !== "walk") {
    if (y.fortGuard) y.fortGuard.pulse = null;
    return false;
  }
  const z = zed(y),
    u = s.sia,
    x = y.eva.x,
    slot = guardSlot(y),
    dx = x - slot,
    dist = Math.abs(dx);
  z.t += dt;
  z.glow = Math.max(0, z.glow - dt);
  z.stung = Math.max(0, z.stung - dt);
  z.facing = Math.sign(dx) || z.facing;
  let changed = false;

  // ---- el traje dispara: mismo gatillo, mismo cargador, mismo daño
  if (u?.step && held && u.mode === "fuego") {
    // Sin apuntar: si el vigía está al alcance, el tiro va a él y el traje se gira.
    const hit = dist > 0 && dist <= REACH;
    if (hit) y.eva.facing = z.facing;
    // Mismo flanco que en la superficie: la herramienta no dispara hasta soltar y volver.
    const shot = u.waitRelease ? true : u.step(dt, true);
    u.waitRelease = false;
    if (shot) {
      s.game.audio.tone(318, 0.046, "triangle", 0.14, "world");
      if (hit) {
        g.hp = Math.max(0, g.hp - 3);
        g.hurt(g.hp);
        z.glow = 0.13;
        if (!g.hp) {
          changed = true;
          z.pulse = null;
          s.game.audio.play("robotBurst", 0.82);
          toast(s, "fortRoomClear", "#a5f6d9", 2.6);
          s.progreso = markInside(s.progreso, y.body.id, { room: y.node });
          y.progresoRecord = s.progreso[y.body.id];
        } else s.game.audio.play("wall", 0.62);
      }
    }
  }

  // ---- el vigía contesta: aviso, pulso, descarga en la marca
  if (z.mode === "rest" && (z.left = Math.max(0, z.left - dt)) <= 0) z.mode = "scan";
  const clear = dist > 30 && dist <= RANGE;
  if (!clear) {
    z.pulse = null;
    z.left = 0;
    z.mode = "scan";
    return changed;
  }
  if (z.mode === "scan") {
    z.mode = "wind";
    z.left = WIND;
    z.mark = x;
    s.game.audio.tone(483, 0.095, "triangle", 0.12, "world");
  } else if (z.mode === "wind" && (z.left -= dt) <= 0) {
    z.pulse = { fromX: slot + Math.sign(dx) * 12, x: slot + Math.sign(dx) * 12, t: 0, span: Math.max(0.1, dist / PULSE) };
    z.mode = "rest";
    z.left = REST;
    s.game.audio.tone(281, 0.082, "triangle", 0.16, "world");
  }
  if (z.pulse) {
    z.pulse.t += dt;
    if (z.pulse.t >= z.pulse.span) {
      const span = z.pulse.span;
      z.pulse = null;
      z.stung = 0.19;
      if (Math.abs(x - z.mark) <= 22) {
        strikeSuit(s, HIT);
        changed = true;
      }
      void span;
    }
  }
  return changed;
}

/** Botín de un cofre abierto, ya en la lista del panel. */
export function openFortBox(s, ix) {
  const y = s.yard,
    chests = y?.def?.fortress ? fortChests(y.def, y.body) || [] : [],
    c = chests.find((q) => q.ix === ix);
  if (!c || !y.walk || y.node !== c.room) return false;
  const ammo = c.ammo === "laser" ? { id: "laser", n: c.n, ac: true } : { id: "missiles", n: c.n, ac: true };
  s.fortBoxLive = { key: c.key, ix: c.ix, room: c.room, left: [ammo, { id: c.rare, n: c.m, ac: false }], done: false };
  s.supplyModal = { kind: "chest", key: c.key, side: "box", fort: true, index: 0, rects: [], receipt: null };
  s.game.audio.play("panel");
  s.game.touch.setActive(false);
  return true;
}

/** ¿La fortaleza entera está limpia? Con guarnición, todas las salas de guardia. */
export function allClear(y) {
  const need = Object.keys(fortGuards(y.def, y.body).guards),
    done = cleanedRooms(y.progresoRecord, y.body?.id, y.def);
  return need.length > 0 && need.every((id) => done.includes(id));
}
